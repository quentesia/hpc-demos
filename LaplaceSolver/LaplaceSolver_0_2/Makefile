CXX = g++
CXXFLAGS = -O3 -fopenmp

solver: *.cpp
	$(CXX) $(CXXFLAGS) -o solver *.cpp

check: solver
	./solver write
	@diff -rq original_pgm/ . 2>/dev/null | grep "\.pgm" | grep "differ" && echo "MISMATCH DETECTED" || echo "ALL FILES MATCH"
	rm -f *.pgm

clean:
	rm -f solver *.pgm

.PHONY: check clean
