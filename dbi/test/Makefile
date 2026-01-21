CC=gcc
CXX=g++
CXXFLAGS=-std=c++17 -O3 -flto

LIB_ROOT_PIN=../pin/lib
SHADOW_ROOT=../lib/shadow
PARSER_ROOT=../../lib/parser

.PHONY: all clean test

all: test

shadow-mem-test: shadow-mem-test.cc test.cc $(SHADOW_ROOT)/shadow.cc
	$(CXX) $(CXXFLAGS) -o shadow-mem-test shadow-mem-test.cc test.cc $(SHADOW_ROOT)/shadow.cc -I. -I$(SHADOW_ROOT) -DUNIT_TEST=1

shadow-mem-test-boost: shadow-mem-test.cc test.cc $(SHADOW_ROOT)/shadow.cc
	$(CXX) $(CXXFLAGS) -DFORCE_LEGACY_CXX=1 -DALLOW_BOOST_FALLBACK=1 -o shadow-mem-test-boost shadow-mem-test.cc test.cc $(SHADOW_ROOT)/shadow.cc -I. -I$(SHADOW_ROOT) -DUNIT_TEST=1

shadow-mem-test-legacy: shadow-mem-test.cc test.cc $(SHADOW_ROOT)/shadow.cc
	$(CXX) $(CXXFLAGS) -DFORCE_LEGACY_CXX=1 -DALLOW_BOOST_FALLBACK=0 -o shadow-mem-test-legacy shadow-mem-test.cc test.cc $(SHADOW_ROOT)/shadow.cc -I. -I$(SHADOW_ROOT) -DUNIT_TEST=1

taint-test-pin: taint-test-pin.cc test.cc $(SHADOW_ROOT)/shadow.cc $(LIB_ROOT_PIN)/taint.cc
	$(CXX) $(CXXFLAGS) -o taint-test-pin taint-test-pin.cc test.cc $(SHADOW_ROOT)/shadow.cc $(LIB_ROOT_PIN)/taint.cc -I. -I$(SHADOW_ROOT) -I$(LIB_ROOT_PIN) -DUNIT_TEST=1

ir2dbi-test: ir2dbi-test.c $(PARSER_ROOT)/smudge.tab.c $(PARSER_ROOT)/smudge.yy.c $(PARSER_ROOT)/smudge_ir.h
	$(CC) -o ir2dbi-test ir2dbi-test.c $(PARSER_ROOT)/smudge.tab.c $(PARSER_ROOT)/smudge.yy.c -I$(PARSER_ROOT) -lfl

test: ir2dbi-test shadow-mem-test shadow-mem-test-boost shadow-mem-test-legacy taint-test-pin
	@echo -n "Running parser tests... "
	@cat test.rules | ./ir2dbi-test >/dev/null || (echo "ir2dbi-test failed with status $$?"; exit 1)
	@echo "OK"
	@echo "Running shadow memory tests"
	@./shadow-mem-test
	@echo "Running shadow memory tests (libboost fallback)"
	@./shadow-mem-test-boost
	@echo "Running shadow memory tests (legacy C++ only)"
	@./shadow-mem-test-legacy
	@echo "Running taint propagation tests (Pin)"
	@./taint-test-pin
	@echo "******* All tests passed *******"

clean:
	rm -f taint-test-pin
	rm -f shadow-mem-test
	rm -f shadow-mem-test-boost
	rm -f shadow-mem-test-legacy
	rm -f ir2dbi-test

