PIN_ROOT=$${HOME}/bin/pin/pin-3.17-98314-g0c048d619-gcc-linux
PARSER_ROOT=../../lib/parser

CC=gcc-7
CXX=g++-7

.PHONY: all clean tools tests

all: ir2dbi-pin tools tests

lib/taint.cc: ../../fuzzer/smudge.rules ir2dbi-pin
	cat ../../fuzzer/smudge.rules | ./ir2dbi-pin > lib/taint.cc

ir2dbi-pin: ir2dbi-pin.c $(PARSER_ROOT)/smudge.tab.c $(PARSER_ROOT)/smudge.yy.c $(PARSER_ROOT)/smudge_ir.h
	$(CC) -o ir2dbi-pin ir2dbi-pin.c $(PARSER_ROOT)/smudge.tab.c $(PARSER_ROOT)/smudge.yy.c -I$(PARSER_ROOT) -lfl

tools: lib/taint.cc lib/util.cc lib/smudge-pin.cc ../lib/shadow/shadow.cc
	export PIN_ROOT=$(PIN_ROOT) && cd tools && $(MAKE)

tests:
	cd tests && $(MAKE)

clean:
	rm -f ir2dbi-pin
	export PIN_ROOT=$(PIN_ROOT) && cd tools && $(MAKE) clean
	cd tests && $(MAKE) clean

