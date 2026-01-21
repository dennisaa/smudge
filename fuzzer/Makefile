CXX=g++
CXXFLAGS=-Wall -std=c++11 -O2 #-DNDEBUG 
AS=nasm
LDFLAGS=-lcapstone -lkeystone
ARCH:=$(shell g++ -dumpmachine)

SRC:=$(wildcard *.cc)
OBJ:=$(patsubst %.cc, obj/%.o, $(SRC))
BIN=insfuzz

ESPRESSO_PATH:=$(shell pwd)/../lib/espresso/espresso-ab-1.0/
CXXFLAGS+=-DESPRESSO_PATH=\"$(ESPRESSO_PATH)\"

.PHONY: all clean

all: $(BIN) analyzer stack-analyzer

$(OBJ): | obj

obj:
	@mkdir -p $@

obj/%.o: %.cc
	$(CXX) $(CXXFLAGS) -c -o $@ $<

$(BIN): $(OBJ)
	$(CXX) $(CXXFLAGS) -o $(BIN) $(OBJ) $(LDFLAGS)

analyzer: analyzer-$(ARCH).s
ifeq ($(ARCH), x86_64-linux-gnu)
	nasm -felf64 analyzer-$(ARCH).s
else
	$(error Cannot build analyzer for $(ARCH))
endif
	mv analyzer-$(ARCH).o obj/
	ld obj/analyzer-$(ARCH).o -o analyzer -z noexecstack

stack-analyzer: stack-analyzer-$(ARCH).cpp
ifeq ($(ARCH), x86_64-linux-gnu)
	$(CXX) $(CXXFLAGS) -o stack-analyzer stack-analyzer-$(ARCH).cpp
else
	$(error Cannot build stack analyzer for $(ARCH))
endif

clean:
	rm -f $(OBJ)
	rm -Rf obj
	rm -f analyzer
	rm -f stack-analyzer
	rm -f $(BIN)

