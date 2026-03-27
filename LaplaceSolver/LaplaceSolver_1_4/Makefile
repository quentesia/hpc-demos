CXX = g++
CXXFLAGS = -fopenmp -O3
MKLFLAGS = -I/usr/include/mkl -lmkl_intel_lp64 -lmkl_gnu_thread -lmkl_core -lgomp -lpthread -lm -ldl
SRC = $(wildcard *.cpp)

solver: $(SRC)
	$(CXX) $(CXXFLAGS) -o $@ $^ $(MKLFLAGS)

nomkl: $(SRC)
	$(CXX) $(CXXFLAGS) -DDO_NOT_USE_MKL -o solver_nomkl $^

all: solver nomkl

clean:
	rm -f solver solver_mkl solver_nomkl *.pgm

.PHONY: all clean nomkl
