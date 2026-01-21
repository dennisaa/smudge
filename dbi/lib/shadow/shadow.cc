#include <stdlib.h>
#include <string.h>
#include <stdint.h>

#include <algorithm>
#include <vector>
#include <map>
#include <set>

#include "shadow.h"
#include "shadow_config.h"

#if !FORCE_LEGACY_CXX
/* Use standard C++ data structures if possible. */
#include <initializer_list>
#include <unordered_map>
#include <unordered_set>

#define fast_map_t std::unordered_map
#define fast_set_t std::unordered_set
#elif ALLOW_BOOST_FALLBACK
/* Otherwise, fall back to Boost if we can. */
#include <boost/unordered_map.hpp>
#include <boost/unordered_set.hpp>

#define fast_map_t boost::unordered_map
#define fast_set_t boost::unordered_set
#else
/* In the worst case, fall back to slower legacy data structures. */
#pragma message ("Using legacy C++ data structures due to -DFORCE_LEGACY_CXX=1. Expect diminished performance! Install libboost and use -DALLOW_BOOST_FALLBACK=1 if you can.")

#define fast_map_t std::map
#define fast_set_t std::set
#endif

#ifndef UNIT_TEST
#define UNIT_TEST 0
#endif

#define PROFILE UNIT_TEST

#ifndef SHADOW_CPU_NREGS
#error "SHADOW_CPU_NREGS undefined (missing smudge_config.h?)"
#endif

#ifndef SHADOW_MEM_BLOCK_SZ
#define SHADOW_MEM_BLOCK_SZ 8 /* NOTE: must not exceed bit length of cache_line_t.valid */
#endif

#ifndef SHADOW_MEM_HASH
#define SHADOW_MEM_HASH(addr) (addr & 0xfffffff8)
#endif

#ifndef SHADOW_MEM_CACHE_SZ
#define SHADOW_MEM_CACHE_SZ (32*1024*1024)
#endif

#ifndef SHADOW_MEM_CACHE_HASH
#define SHADOW_MEM_CACHE_HASH(addr) ((addr & 0xffffff8) >> 3)
#endif

#ifndef SHADOW_CPU_BLOCK_SZ
#define SHADOW_CPU_BLOCK_SZ 64
#endif

typedef struct {
  const color_set_t* color[SHADOW_MEM_BLOCK_SZ];
} shadow_mem_block_t;

typedef struct {
  addr_t             addr;
  shadow_mem_block_t shadow;
  uint32_t           valid;
} cache_line_t;

/*
 * Stash of all the color sets that are (or were) in use. The shadow memory
 * and shadow CPU store pointers into this stash. Keep a cache of merged color
 * set pairs to reduce the cost of merge operations.
 */
typedef struct {
  size_t operator()(const color_set_t &colors) const;
} color_set_hash_t;

#if !FORCE_LEGACY_CXX || ALLOW_BOOST_FALLBACK
fast_set_t<color_set_t, color_set_hash_t> color_set_stash;
#else
fast_set_t<color_set_t> color_set_stash;
#endif

/*
 * TODO: Unit tests show that map is more efficient than unordered_map for the 
 *       merge cache. However, for applications that use many colors, it may
 *       be beneficial for performance to use unordered_map instead.
 */
std::map< std::pair<const color_set_t*, const color_set_t*>, const color_set_t* > merge_cache;

/*
 * Shadow memory with a color_set_t* for each memory byte address. A transparent
 * cache tries to reduce map lookups to array accesses as much as possible.
 */
fast_map_t<addr_t, shadow_mem_block_t> shadow_mem;
cache_line_t *shadow_mem_cache;

/*
 * Shadow CPU with one entry per Pin register, storing a color_set_t* for 
 * (potentially) each bit of the register. Each register can be tainted at 
 * arbitrary granularity (register, byte, or bit), but it is up to the taint 
 * propagation functions to do so consistently; there is no explicit notion 
 * of a register taint mode here.
 */
const color_set_t ***shadow_cpu;

/*
 * Debug stats
 */
shadow_stats_t debug_stats = {0};


/******************************************************************************
 *                                    Debug                                   *
 ******************************************************************************/
const shadow_stats_t*
get_shadow_stats()
{
  return &debug_stats;
}

/******************************************************************************
 *                                  Color set                                 *
 ******************************************************************************/
size_t
color_set_hash_t::operator()(const color_set_t &colors) const
{
  size_t hash;

  hash = colors.size();
  for(auto c: colors) {
    hash ^= c + 0x9e3779b9 + (hash << 6) + (hash >> 2);
  }

  return hash;
}


color_set_t
get_color_set(color_t color)
{
#if !FORCE_LEGACY_CXX
  color_set_t c { color };
#else
  color_set_t c;
  c.insert(color);
#endif
  return c;
}


color_set_t*
add_color_to_color_set(color_set_t *c, color_t color)
{
  c->insert(color);
  return c;
}


bool
color_set_contains(const color_set_t *c, color_t color)
{
  if(!c) return false;

  return c->find(color) != c->end();
}


size_t
get_color_set_size(const color_set_t *c)
{
  if(!c) return 0;

  return c->size();
}


color_set_t
merge_color_sets(const color_set_t *c, const color_set_t *d)
{
  if(c && d) {
    color_set_t r(*c);
    r.insert(d->begin(), d->end());
    return r;
  } else if(c) {
    color_set_t r(*c);
    return r;
  } else if(d) {
    color_set_t r(*d);
    return r;
  } else {
    color_set_t r;
    return r;
  }
}


color_set_t
merge_color_sets(const std::vector<const color_set_t*> &args)
{
  color_set_t r;

  for(auto c: args) {
    if(c) r.insert(c->begin(), c->end());
  }

  return r;
}


color_set_t
merge_color_sets(const std::vector<const color_set_t*> &a, const std::vector<const color_set_t*> &b)
{
  std::vector<const color_set_t*> r;

  r.insert(r.end(), a.begin(), a.end());
  r.insert(r.end(), b.begin(), b.end());

  return merge_color_sets(r);
}


std::vector<color_set_t>
merge_color_set_pairs(const std::vector<const color_set_t*> &a, const std::vector<const color_set_t*> &b)
{
  unsigned i;
  std::vector<color_set_t> r;

  for(i = 0; i < a.size(); i++) {
    r.push_back(merge_color_sets(a[i], b[i]));
  }

  return r;
}


const color_set_t*
get_color_set_from_stash(color_t color)
{
  const color_set_t *ret;

  ret = NULL;
  if(color) {
    ret = &*color_set_stash.insert(get_color_set(color)).first;
    if(PROFILE) debug_stats.stash_accesses++;
  }

  return ret;
}


const color_set_t*
get_color_set_from_stash(const color_set_t *colors)
{
  const color_set_t *ret;

  ret = NULL;
  if(colors && !colors->empty()) {
    ret = &*color_set_stash.insert(*colors).first;
    if(PROFILE) debug_stats.stash_accesses++;
  }

  return ret;
}


const color_set_t*
get_merged_color_set_from_stash(const color_set_t *c, const color_set_t *d)
{
  const color_set_t *cached;

  cached = merge_cache[std::pair<const color_set_t*, const color_set_t*>(c, d)];
  if(cached) {
    if(PROFILE) debug_stats.merge_cache_hits++;
    return cached;
  } else {
    color_set_t r;
  
    r = merge_color_sets(c, d);
    if(PROFILE) debug_stats.merge_cache_misses++;
  
    if(r.empty()) return NULL;
    else {
      if(PROFILE) debug_stats.stash_accesses++;
      cached = &*color_set_stash.insert(r).first;
      merge_cache[std::pair<const color_set_t*, const color_set_t*>(c, d)] = cached;
      return cached;
    }
  }
}


const color_set_t*
get_merged_color_set_from_stash(const std::vector<const color_set_t*> &args)
{
  size_t i;
  const color_set_t *ret;

  /* Reduce vector merge to a series of two-set merges so that we can
   * take advantage of the merge cache */
  if(args.empty()) {
    return NULL;
  } else if(args.size() == 1) {
    return args[0];
  } else if(args.size() == 2) {
    return get_merged_color_set_from_stash(args[0], args[1]);
  } else {
    ret = get_merged_color_set_from_stash(args[0], args[1]);
    for(i = 2; i < args.size(); i++) {
      ret = get_merged_color_set_from_stash(ret, args[i]);
    }
    return ret;
  }
}


const color_set_t*
get_merged_color_set_from_stash(const std::vector<const color_set_t*> &a, const std::vector<const color_set_t*> &b)
{
  /* TODO: this function (and all stashed merge functions) is used frequently in the 
   * Pin DTA library, it can and should probably be optimized. */
  color_set_t r;
  const color_set_t *ret;

  r = merge_color_sets(a, b);
  ret = &*color_set_stash.insert(r).first;
  if(PROFILE) debug_stats.stash_accesses++;
  return ret;
}


std::vector<const color_set_t*>
get_merged_color_set_pairs_from_stash(const std::vector<const color_set_t*> &a, const std::vector<const color_set_t*> &b)
{
  unsigned i;
  std::vector<const color_set_t*> r;

  for(i = 0; i < a.size(); i++) {
    r.push_back(get_merged_color_set_from_stash(a[i], b[i]));
  }

  return r;
}


#if !FORCE_LEGACY_CXX
color_set_t
merge_color_sets(std::initializer_list<const color_set_t*> args)
{
  color_set_t r;

  for(auto c: args) {
    if(c) r.insert(c->begin(), c->end());
  }

  return r;
}


std::vector<color_set_t>
merge_color_set_tuples(std::initializer_list< std::vector<const color_set_t*> > args)
{
  unsigned i, j;
  std::vector<color_set_t> r;

  for(i = 0; i < args.begin()->size(); i++) {
    std::vector<const color_set_t*> tmp;
    for(j = 0; j < args.size(); j++) {
      tmp.push_back((args.begin()+j)->at(i));
    }
    r.push_back(merge_color_sets(tmp));
  }

  return r;
}


const color_set_t*
get_merged_color_set_from_stash(std::initializer_list<const color_set_t*> args)
{
  size_t i;
  const color_set_t *ret;

  /* Reduce list merge to a series of two-set merges so that we can
   * take advantage of the merge cache */
  if(args.size() == 0) {
    return NULL;
  } else if(args.size() == 1) {
    return *args.begin();
  } else if(args.size() == 2) {
    return get_merged_color_set_from_stash(*args.begin(), *std::next(args.begin()));
  } else {
    ret = get_merged_color_set_from_stash(*args.begin(), *std::next(args.begin()));
    for(auto it = std::next(std::next(args.begin())); it != args.end(); it++) {
      ret = get_merged_color_set_from_stash(ret, *it);
    }
    return ret;
  }
}


std::vector<const color_set_t*>
get_merged_color_set_tuples_from_stash(std::initializer_list< std::vector<const color_set_t*> > args)
{
  unsigned i, j;
  std::vector<const color_set_t*> r;

  for(i = 0; i < args.begin()->size(); i++) {
    std::vector<const color_set_t*> tmp;
    for(j = 0; j < args.size(); j++) {
      tmp.push_back((args.begin()+j)->at(i));
    }
    r.push_back(get_merged_color_set_from_stash(tmp));
  }

  return r;
}
#endif /* !FORCE_LEGACY_CXX */

/******************************************************************************
 *                                    Cache                                   *
 *                                                                            *
 *    All cache functions expect aligned addresses (use SHADOW_MEM_HASH).     *
 *        Use of unaligned addresses may result in undefined behavior.        *
 ******************************************************************************/
static int
cache_init()
{
  shadow_mem_cache = (cache_line_t*)malloc(sizeof(*shadow_mem_cache)*SHADOW_MEM_CACHE_SZ);
  if(!shadow_mem_cache) {
    return -1;
  }
  memset(shadow_mem_cache, 0, sizeof(*shadow_mem_cache)*SHADOW_MEM_CACHE_SZ);

  return 0;
}


static void
cache_fini()
{
  free(shadow_mem_cache);
}


static inline cache_line_t*
cache_insert(addr_t addr)
{
  /*
   * Add entry to cache. Flush entries to shadow memory only upon eviction.
   */

  unsigned i;
  addr_t cache_idx, shadow_idx;
  cache_line_t *evicted;

  cache_idx  = SHADOW_MEM_CACHE_HASH(addr);
  shadow_idx = SHADOW_MEM_HASH(addr);

  evicted = &shadow_mem_cache[cache_idx];
  if(evicted->addr && (evicted->addr != shadow_idx)) {
    if(PROFILE) debug_stats.shadow_cache_misses++;
    for(i = 0; i < SHADOW_MEM_BLOCK_SZ; i++) {
      if(evicted->valid & (1 << i)) {
        shadow_mem[evicted->addr].color[i] = evicted->shadow.color[i];
      }
    }
    evicted->valid = 0;
  } else {
    if(PROFILE) debug_stats.shadow_cache_hits++;
  }

  shadow_mem_cache[cache_idx].addr = shadow_idx;

  return &shadow_mem_cache[cache_idx];
}


static inline void
cache_set_color(cache_line_t *line, unsigned idx, const color_set_t *color)
{
  line->shadow.color[idx] = color;
  line->valid |= (1 << idx);
}


static inline cache_line_t*
cache_get(addr_t addr, unsigned size = SHADOW_MEM_BLOCK_SZ)
{
  unsigned i;
  addr_t shadow_idx;
  cache_line_t *line;

  line       = cache_insert(addr);
  shadow_idx = SHADOW_MEM_HASH(addr);

  for(i = 0; i < size; i++) {
    if(!(line->valid & (1 << i))) {
      /* Fetch it from shadow memory because we're not sure we have the
       * most recent color here. */
      cache_set_color(line, i, shadow_mem[shadow_idx].color[i]);
    }
  }

  return line;
}


static inline void
cache_invalidate(addr_t addr)
{
  addr_t idx;

  idx = SHADOW_MEM_CACHE_HASH(addr);
  if(shadow_mem_cache[idx].addr == SHADOW_MEM_HASH(addr)) {
    shadow_mem_cache[idx].addr  = 0;
    shadow_mem_cache[idx].valid = 0;
  }
}


static inline void
cache_invalidate_and_remove(addr_t addr)
{
  cache_invalidate(addr);
  shadow_mem.erase(shadow_mem.find(SHADOW_MEM_HASH(addr)));
}

/******************************************************************************
 *                                Shadow memory                               *
 ******************************************************************************/
int
shadow_mem_init()
{
  if(cache_init() < 0) {
    return -1;
  }

  shadow_mem.clear();

#if !FORCE_LEGACY_CXX
  shadow_mem.reserve(100000);
  color_set_stash.reserve(1000);
#endif

  return 0;
}


void
shadow_mem_fini()
{
  cache_fini();
  shadow_mem.clear();
}


template<typename F, typename G>
static inline void foreach_block_and_offset(addr_t addr, unsigned size, 
                                            F block_func, G offset_func)
{
  addr_t i, base_addr;
  unsigned block, off;
  cache_line_t *cache_line;

  base_addr = SHADOW_MEM_HASH(addr);

  i = addr;
  while(i < addr+size) {
    off   = i - base_addr;
    block = off/SHADOW_MEM_BLOCK_SZ;

    cache_line = block_func(base_addr, block);

    for(off = off%SHADOW_MEM_BLOCK_SZ; 
        off < SHADOW_MEM_BLOCK_SZ && i < addr+size; 
        off++) {
      offset_func(cache_line, off, i-addr);
      i++;
    }
  }
}


template<typename F, typename G>
static inline void foreach_block_and_offset(addr_t dst, addr_t src, unsigned size, 
                                            F block_func, G offset_func)
{
  addr_t i, j, dst_base, src_base;
  unsigned dst_block, src_block, dst_off, src_off;
  cache_line_t *dst_line, *src_line;

  dst_base = SHADOW_MEM_HASH(dst);
  src_base = SHADOW_MEM_HASH(src);

  i = dst;
  j = src;
  while(i < dst+size) {
    dst_off   = i - dst_base;
    src_off   = j - src_base;
    dst_block = dst_off/SHADOW_MEM_BLOCK_SZ;
    src_block = src_off/SHADOW_MEM_BLOCK_SZ;

    block_func(dst_base, src_base, dst_block, src_block, &dst_line, &src_line);

    for(dst_off = dst_off%SHADOW_MEM_BLOCK_SZ, src_off = src_off%SHADOW_MEM_BLOCK_SZ; 
        dst_off < SHADOW_MEM_BLOCK_SZ && src_off < SHADOW_MEM_BLOCK_SZ && i < dst+size; 
        dst_off++, src_off++) {
      offset_func(dst_line, src_line, dst_off, src_off, i-dst);
      i++;
      j++;
    }
  }
}


void
__shadow_mem_set_color(addr_t addr, unsigned size, color_t color)
{
  shadow_mem_set_color(addr, size, color);
}


void
shadow_mem_set_color(addr_t addr, unsigned size, color_t color)
{
  const color_set_t *color_set;

  color_set = get_color_set_from_stash(color);
  __shadow_mem_set_color(addr, size, color_set);
}


void
__shadow_mem_set_color(addr_t addr, unsigned size, const color_set_t *colors)
{
  foreach_block_and_offset(addr, size, 
    [](addr_t base_addr, unsigned block) {
      return cache_insert(base_addr + block*SHADOW_MEM_BLOCK_SZ);
    },
    [colors](cache_line_t *line, unsigned off, unsigned i) {
      cache_set_color(line, off, colors);
    }
  );
}


void
shadow_mem_set_color(addr_t addr, unsigned size, const color_set_t *colors)
{
  const color_set_t *color_set;

  color_set = get_color_set_from_stash(colors);
  __shadow_mem_set_color(addr, size, color_set);
}


void
__shadow_mem_set_color(addr_t addr, unsigned size, const std::vector<color_set_t> &colors)
{
  shadow_mem_set_color(addr, size, colors);
}


void
shadow_mem_set_color(addr_t addr, unsigned size, const std::vector<color_set_t> &colors)
{
  foreach_block_and_offset(addr, size,
    [](addr_t base_addr, unsigned block) {
      return cache_insert(base_addr + block*SHADOW_MEM_BLOCK_SZ);
    },
    [&colors](cache_line_t *line, unsigned off, unsigned i) {
      const color_set_t *color_set = get_color_set_from_stash(&colors[i]);
      cache_set_color(line, off, color_set);
    }
  );
}


void
__shadow_mem_set_color(addr_t addr, unsigned size, const std::vector<const color_set_t*> &colors)
{
  foreach_block_and_offset(addr, size,
    [](addr_t base_addr, unsigned block) {
      return cache_insert(base_addr + block*SHADOW_MEM_BLOCK_SZ);
    },
    [&colors](cache_line_t *line, unsigned off, unsigned i) {
      cache_set_color(line, off, colors[i]);
    }
  );
}


void
shadow_mem_set_color(addr_t addr, unsigned size, const std::vector<const color_set_t*> &colors)
{
  foreach_block_and_offset(addr, size,
    [](addr_t base_addr, unsigned block) {
      return cache_insert(base_addr + block*SHADOW_MEM_BLOCK_SZ);
    },
    [&colors](cache_line_t *line, unsigned off, unsigned i) {
      const color_set_t *color_set = get_color_set_from_stash(colors[i]);
      cache_set_color(line, off, color_set);
    }
  );
}


const color_set_t*
shadow_mem_get_color(addr_t addr)
{
  unsigned off;
  cache_line_t *cache_line;

  off         = addr - SHADOW_MEM_HASH(addr);
  cache_line = cache_get(addr, off+1);

  return cache_line->shadow.color[off];
}


std::vector<const color_set_t*>
shadow_mem_get_color(addr_t addr, unsigned size)
{
  std::vector<const color_set_t*> r;

  foreach_block_and_offset(addr, size,
    [](addr_t base_addr, unsigned block) {
      return cache_get(base_addr + block*SHADOW_MEM_BLOCK_SZ);
    },
    [&r](cache_line_t *line, unsigned off, unsigned i) {
      r.push_back(line->shadow.color[off]);
    }
  );

  return r;
}


void
shadow_mem_clear(addr_t addr, unsigned size)
{
  __shadow_mem_set_color(addr, size, (color_set_t*)NULL);
}


void
shadow_mem_remove(addr_t addr, unsigned size)
{
  addr_t a;

  for(a = SHADOW_MEM_HASH(addr); a < addr+size; a += SHADOW_MEM_BLOCK_SZ) {
    cache_invalidate_and_remove(a);
  }
}


void
shadow_mem_copy_color(addr_t dst, addr_t src, unsigned size)
{
  foreach_block_and_offset(dst, src, size,
    [](addr_t dst_base, addr_t src_base, 
         unsigned dst_block, unsigned src_block, 
         cache_line_t **dst_line, cache_line_t **src_line) {

      (*dst_line) = cache_insert(dst_base + dst_block*SHADOW_MEM_BLOCK_SZ);
      (*src_line) = cache_get   (src_base + src_block*SHADOW_MEM_BLOCK_SZ);
    },
    [](cache_line_t *dst_line, cache_line_t *src_line, 
         unsigned dst_off, unsigned src_off, unsigned i) {

      cache_set_color(dst_line, dst_off, src_line->shadow.color[src_off]);
    }
  );
}


void
shadow_mem_merge_color(addr_t dst, addr_t src, unsigned size)
{
  foreach_block_and_offset(dst, src, size,
    [](addr_t dst_base, addr_t src_base, 
         unsigned dst_block, unsigned src_block, 
         cache_line_t **dst_line, cache_line_t **src_line) {

      (*dst_line) = cache_get(dst_base + dst_block*SHADOW_MEM_BLOCK_SZ);
      (*src_line) = cache_get(src_base + src_block*SHADOW_MEM_BLOCK_SZ);
    },
    [](cache_line_t *dst_line, cache_line_t *src_line, 
         unsigned dst_off, unsigned src_off, unsigned i) {

      const color_set_t *c = src_line->shadow.color[src_off];
      const color_set_t *d = dst_line->shadow.color[dst_off];

      if(c == d)  return; /* dst already has the correct colors     */
      else if(!c) return; /* src has no colors, so dst is unchanged */
      else if(!d) {
        cache_set_color(dst_line, dst_off, c);
      } else {
        c = get_merged_color_set_from_stash(c, d);
        cache_set_color(dst_line, dst_off, c);
      }
    }
  );
}


void
shadow_mem_merge_color(addr_t dst, unsigned size, const color_set_t *colors)
{
  foreach_block_and_offset(dst, size,
    [](addr_t dst_base, unsigned dst_block) {
      return cache_get(dst_base + dst_block*SHADOW_MEM_BLOCK_SZ);
    },
    [colors](cache_line_t *dst_line, unsigned dst_off, unsigned i) {
      const color_set_t *c = colors;
      const color_set_t *d = dst_line->shadow.color[dst_off];

      if(c == d)  return; /* dst already has the correct colors     */
      else if(!c) return; /* src has no colors, so dst is unchanged */
      else if(!d) {
        cache_set_color(dst_line, dst_off, c);
      } else {
        c = get_merged_color_set_from_stash(c, d);
        cache_set_color(dst_line, dst_off, c);
      }
    }
  );
}


void
shadow_mem_merge_color(addr_t dst, unsigned size, const std::vector<const color_set_t*> &colors)
{
  foreach_block_and_offset(dst, size,
    [](addr_t dst_base, unsigned dst_block) {
      return cache_get(dst_base + dst_block*SHADOW_MEM_BLOCK_SZ);
    },
    [&colors](cache_line_t *dst_line, unsigned dst_off, unsigned i) {
      const color_set_t *c = colors[i];
      const color_set_t *d = dst_line->shadow.color[dst_off];

      if(c == d)  return; /* dst already has the correct colors     */
      else if(!c) return; /* src has no colors, so dst is unchanged */
      else if(!d) {
        cache_set_color(dst_line, dst_off, c);
      } else {
        c = get_merged_color_set_from_stash(c, d);
        cache_set_color(dst_line, dst_off, c);
      }
    }
  );
}

/******************************************************************************
 *                                 Shadow CPU                                 *
 ******************************************************************************/
int
shadow_cpu_init()
{
  unsigned i;

  shadow_cpu = (const color_set_t***)malloc(sizeof(*shadow_cpu)*SHADOW_CPU_NREGS);
  if(!shadow_cpu) {
    return -1;
  }
  memset(shadow_cpu, 0, sizeof(*shadow_cpu)*SHADOW_CPU_NREGS);

  for(i = 0; i < SHADOW_CPU_NREGS; i++) {
    shadow_cpu[i] = (const color_set_t**)malloc(sizeof(*shadow_cpu[0])*SHADOW_CPU_BLOCK_SZ);
    if(!shadow_cpu[i]) {
      shadow_cpu_fini();
      return -1;
    }
    memset(shadow_cpu[i], 0, sizeof(*shadow_cpu[0])*SHADOW_CPU_BLOCK_SZ);
  }

  return 0;
}


void
shadow_cpu_fini()
{
  unsigned i;

  for(i = 0; i < SHADOW_CPU_NREGS; i++) {
    free(shadow_cpu[i]);
  }

  free(shadow_cpu);
}


void
__shadow_cpu_set_color(reg_t reg, unsigned off, unsigned size, color_t color)
{
  shadow_cpu_set_color(reg, off, size, color);
}


void
shadow_cpu_set_color(reg_t reg, unsigned off, unsigned size, color_t color)
{
  const color_set_t *color_set;

  color_set = get_color_set_from_stash(color);
  __shadow_cpu_set_color(reg, off, size, color_set);
}


void
__shadow_cpu_set_color(reg_t reg, unsigned off, unsigned size, const color_set_t *colors)
{
  unsigned i;

  for(i = 0; i < size; i++) {
    shadow_cpu[reg][off+i] = colors;
  }
}


void
shadow_cpu_set_color(reg_t reg, unsigned off, unsigned size, const color_set_t *colors)
{
  const color_set_t *color_set;

  color_set = get_color_set_from_stash(colors);
  __shadow_cpu_set_color(reg, off, size, color_set);
}


void
__shadow_cpu_set_color(reg_t reg, unsigned off, unsigned size, const std::vector<color_set_t> &colors)
{
  shadow_cpu_set_color(reg, off, size, colors);
}


void
shadow_cpu_set_color(reg_t reg, unsigned off, unsigned size, const std::vector<color_set_t> &colors)
{
  unsigned i;
  const color_set_t *color_set;

  for(i = 0; i < size; i++) {
    color_set = get_color_set_from_stash(&colors[i]);
    shadow_cpu[reg][off+i] = color_set;
  }
}


void
__shadow_cpu_set_color(reg_t reg, unsigned off, unsigned size, const std::vector<const color_set_t*> &colors)
{
  unsigned i;

  for(i = 0; i < size; i++) {
    shadow_cpu[reg][off+i] = colors[i];
  }
}


void
shadow_cpu_set_color(reg_t reg, unsigned off, unsigned size, const std::vector<const color_set_t*> &colors)
{
  unsigned i;
  const color_set_t *color_set;

  for(i = 0; i < size; i++) {
    color_set = get_color_set_from_stash(colors[i]);
    shadow_cpu[reg][off+i] = color_set;
  }
}


const color_set_t*
shadow_cpu_get_color(reg_t reg, unsigned off)
{
  return shadow_cpu[reg][off];
}


std::vector<const color_set_t*>
shadow_cpu_get_color(reg_t reg, unsigned off, unsigned size)
{
  unsigned i;
  std::vector<const color_set_t*> r;

  for(i = 0; i < size; i++) {
    r.push_back(shadow_cpu[reg][off+i]);
  }

  return r;
}


void
shadow_cpu_clear(reg_t reg, unsigned size)
{
  __shadow_cpu_set_color(reg, 0, size, (color_set_t*)NULL);
}


void
shadow_cpu_remove(reg_t reg, unsigned off, unsigned size)
{
  unsigned i;

  for(i = 0; i < size; i++) {
    shadow_cpu[reg][off+i] = NULL;
  }
}


void
shadow_cpu_copy_color(reg_t dst, reg_t src, unsigned dst_off, unsigned src_off, unsigned size)
{
  unsigned i;

  for(i = 0; i < size; i++) {
    shadow_cpu[dst][dst_off+i] = shadow_cpu[src][src_off+i];
  }
}


void
shadow_cpu_merge_color(addr_t dst, addr_t src, unsigned dst_off, unsigned src_off, unsigned size)
{
  unsigned i;
  const color_set_t *c, *d;

  for(i = 0; i < size; i++) {
    c = shadow_cpu[src][src_off+i];
    d = shadow_cpu[dst][dst_off+i];

    if(c == d)  continue; /* dst already has the correct colors     */
    else if(!c) continue; /* src has no colors, so dst is unchanged */
    else if(!d) {
      shadow_cpu[dst][dst_off+i] = c;
    } else {
      c = get_merged_color_set_from_stash(c, d);
      shadow_cpu[dst][dst_off+i] = c;
    }
  }
}


void
shadow_cpu_merge_color(reg_t dst, unsigned dst_off, unsigned size, const color_set_t *colors)
{
  unsigned i;
  const color_set_t *c, *d;

  for(i = 0; i < size; i++) {
    c = colors;
    d = shadow_cpu[dst][dst_off+i];

    if(c == d)  continue; /* dst already has the correct colors     */
    else if(!c) continue; /* src has no colors, so dst is unchanged */
    else if(!d) {
      shadow_cpu[dst][dst_off+i] = c;
    } else {
      c = get_merged_color_set_from_stash(c, d);
      shadow_cpu[dst][dst_off+i] = c;
    }
  }
}


void
shadow_cpu_merge_color(reg_t dst, unsigned dst_off, unsigned size, const std::vector<const color_set_t*> &colors)
{
  unsigned i;
  const color_set_t *c, *d;

  for(i = 0; i < size; i++) {
    c = colors[i];
    d = shadow_cpu[dst][dst_off+i];

    if(c == d)  continue; /* dst already has the correct colors     */
    else if(!c) continue; /* src has no colors, so dst is unchanged */
    else if(!d) {
      shadow_cpu[dst][dst_off+i] = c;
    } else {
      c = get_merged_color_set_from_stash(c, d);
      shadow_cpu[dst][dst_off+i] = c;
    }
  }
}

