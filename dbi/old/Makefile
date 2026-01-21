RUSTC=rustc
BACKENDS := $(wildcard */)
CLEAN_BACKENDS := $(addsuffix .clean, $(BACKENDS))

.PHONY: all clean $(BACKENDS) $(CLEAN_BACKENDS)

all: ir2dbi $(BACKENDS)

ir2dbi: ir2dbi.rs
	$(RUSTC) ir2dbi.rs

$(BACKENDS):
	$(MAKE) -C $@

$(CLEAN_BACKENDS):
	$(MAKE) -C $(basename $@) clean

clean: $(CLEAN_BACKENDS)
	rm -f ir2dbi

