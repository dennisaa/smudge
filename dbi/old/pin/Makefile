RUSTC=rustc

.PHONY: all clean
 
all: ir2dbi-pin

ir2dbi-pin: ir2dbi-pin.rs insn.rs emit_code.rs
	$(RUSTC) ir2dbi-pin.rs

clean:
	rm -f ir2dbi-pin

