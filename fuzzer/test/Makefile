CXX=g++
CXXFLAGS=-Wall -std=c++11 -O2 #-DNDEBUG 

.PHONY: all clean test

all: test

test_superreg:
	$(CXX) $(CXXFLAGS) -o test_superreg test_superreg.cc ../arch.cc ../log.cc ../iface_ptrace.cc $(LDFLAGS)

test: test_superreg
	cat basic | ./test_superreg

clean:
	rm -f *.o
	rm -f test_superreg

