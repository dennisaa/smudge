#ifndef SMUDGE_SHADOW_H
#define SMUDGE_SHADOW_H

/*
 * NOTE: This API is meant for internal usage by taint propagation functions. 
 * Careless usage can easily break things. Here are some things to keep in mind:
 *
 * (1) __shadow_mem_* and __shadow_cpu_* are optimized functions that bypass the 
 * color stash. They assume that the given colors are already valid pointers 
 * into the stash. If this is not the case, undefined behavior may occur.
 *
 * (2) Use the "unstashed" color set manipulation functions carefully. Many
 * internal functions assume use of the stash. Changing a color set after you've
 * added it to shadow memory is typically a recipe for disaster. The stashed
 * merge functions are optimized with an internal cache; the unstashed variants
 * are not.
 *
 * (3) Functions are lazily optimized based on the way they are used in the 
 * reference Pin DTA implementation. Seemingly equivalent functions may in fact
 * perform very differently.
 */

/* Some DBI engines, such as Pin, do not support C++11 and newer features.
 * Boost is used as a fallback option when possible. */
#ifndef FORCE_LEGACY_CXX
#define FORCE_LEGACY_CXX 0
#endif

#ifndef ALLOW_BOOST_FALLBACK
#define ALLOW_BOOST_FALLBACK 1
#endif

#include <stdint.h>

#if !FORCE_LEGACY_CXX
#include <initializer_list>
#endif

#include <vector>
#include <set>

typedef uint64_t addr_t;
typedef uint64_t reg_t;

typedef uint32_t          color_t;
typedef std::set<color_t> color_set_t;

typedef struct {
  unsigned long long shadow_cache_hits;
  unsigned long long shadow_cache_misses;
  unsigned long long merge_cache_hits;
  unsigned long long merge_cache_misses;
  unsigned long long stash_accesses;
} shadow_stats_t;

/* 
 * Debug
 */
const shadow_stats_t* get_shadow_stats();

/*
 * Color set
 */
color_set_t                     get_color_set                          (color_t color);
color_set_t*                    add_color_to_color_set                 (color_set_t *c, color_t color);
bool                            color_set_contains                     (const color_set_t *c, color_t color);
size_t                          get_color_set_size                     (const color_set_t *c);
color_set_t                     merge_color_sets                       (const color_set_t *c, const color_set_t *d);
color_set_t                     merge_color_sets                       (const std::vector<const color_set_t*> &args);
color_set_t                     merge_color_sets                       (const std::vector<const color_set_t*> &a, const std::vector<const color_set_t*> &b);
std::vector<color_set_t>        merge_color_set_pairs                  (const std::vector<const color_set_t*> &a, const std::vector<const color_set_t*> &b);
const color_set_t*              get_color_set_from_stash               (color_t color);
const color_set_t*              get_color_set_from_stash               (const color_set_t *colors);
const color_set_t*              get_merged_color_set_from_stash        (const color_set_t *c, const color_set_t *d);
const color_set_t*              get_merged_color_set_from_stash        (const std::vector<const color_set_t*> &args);
const color_set_t*              get_merged_color_set_from_stash        (const std::vector<const color_set_t*> &a, const std::vector<const color_set_t*> &b);
std::vector<const color_set_t*> get_merged_color_set_pairs_from_stash  (const std::vector<const color_set_t*> &a, const std::vector<const color_set_t*> &b);

#if !FORCE_LEGACY_CXX
color_set_t                     merge_color_sets                       (std::initializer_list<const color_set_t*> args);
std::vector<color_set_t>        merge_color_set_tuples                 (std::initializer_list< std::vector<const color_set_t*> > args);
const color_set_t*              get_merged_color_set_from_stash        (std::initializer_list<const color_set_t*> args);
std::vector<const color_set_t*> get_merged_color_set_tuples_from_stash (std::initializer_list< std::vector<const color_set_t*> > args);
#endif

/*
 * Shadow memory
 */
int                             shadow_mem_init        ();
void                            shadow_mem_fini        ();
void                            shadow_mem_set_color   (addr_t addr, unsigned size, color_t color);
void                            shadow_mem_set_color   (addr_t addr, unsigned size, const color_set_t *colors);
void                            shadow_mem_set_color   (addr_t addr, unsigned size, const std::vector<color_set_t> &colors);
void                            shadow_mem_set_color   (addr_t addr, unsigned size, const std::vector<const color_set_t*> &colors);
const color_set_t*              shadow_mem_get_color   (addr_t addr);
std::vector<const color_set_t*> shadow_mem_get_color   (addr_t addr, unsigned size);
void                            shadow_mem_clear       (addr_t addr, unsigned size);
void                            shadow_mem_remove      (addr_t addr, unsigned size);
void                            shadow_mem_copy_color  (addr_t dst, addr_t src, unsigned size);
void                            shadow_mem_merge_color (addr_t dst, addr_t src, unsigned size);
void                            shadow_mem_merge_color (addr_t dst, unsigned size, const color_set_t *colors);
void                            shadow_mem_merge_color (addr_t dst, unsigned size, const std::vector<const color_set_t*> &colors);
void                            __shadow_mem_set_color (addr_t addr, unsigned size, color_t color);
void                            __shadow_mem_set_color (addr_t addr, unsigned size, const color_set_t *colors);
void                            __shadow_mem_set_color (addr_t addr, unsigned size, const std::vector<color_set_t> &colors);
void                            __shadow_mem_set_color (addr_t addr, unsigned size, const std::vector<const color_set_t*> &colors);

/* 
 * Shadow CPU
 */
int                             shadow_cpu_init        ();
void                            shadow_cpu_fini        ();
void                            shadow_cpu_set_color   (reg_t reg, unsigned off, unsigned size, color_t color);
void                            shadow_cpu_set_color   (reg_t reg, unsigned off, unsigned size, const color_set_t *colors);
void                            shadow_cpu_set_color   (reg_t reg, unsigned off, unsigned size, const std::vector<color_set_t> &colors);
void                            shadow_cpu_set_color   (reg_t reg, unsigned off, unsigned size, const std::vector<const color_set_t*> colors);
const color_set_t*              shadow_cpu_get_color   (reg_t reg, unsigned off);
std::vector<const color_set_t*> shadow_cpu_get_color   (reg_t reg, unsigned off, unsigned size);
void                            shadow_cpu_clear       (reg_t reg, unsigned size);
void                            shadow_cpu_remove      (reg_t reg, unsigned off, unsigned size);
void                            shadow_cpu_copy_color  (reg_t dst, reg_t src, unsigned dst_off, unsigned src_off, unsigned size);
void                            shadow_cpu_merge_color (reg_t dst, reg_t src, unsigned dst_off, unsigned src_off, unsigned size);
void                            shadow_cpu_merge_color (reg_t dst, unsigned dst_off, unsigned size, const color_set_t *colors);
void                            shadow_cpu_merge_color (reg_t dst, unsigned dst_off, unsigned size, const std::vector<const color_set_t*> &colors);
void                            __shadow_cpu_set_color (reg_t reg, unsigned off, unsigned size, color_t color);
void                            __shadow_cpu_set_color (reg_t reg, unsigned off, unsigned size, const color_set_t *colors);
void                            __shadow_cpu_set_color (reg_t reg, unsigned off, unsigned size, const std::vector<color_set_t> &colors);
void                            __shadow_cpu_set_color (reg_t reg, unsigned off, unsigned size, const std::vector<const color_set_t*> &colors);

#endif /* SMUDGE_SHADOW_H */

