CXX ?= g++
CXXFLAGS ?= -std=c++17 -O2 -Wall -Wextra -pedantic
GSL_CFLAGS := $(shell gsl-config --cflags)
GSL_LIBS := $(shell gsl-config --libs)

.PHONY: all plot plot_2 clean

all: problem_1 problem_2

problem_1: problem_1.cpp
	$(CXX) $(CXXFLAGS) $(GSL_CFLAGS) -o $@ $< $(GSL_LIBS)

plot: problem_1
	./problem_1
	gnuplot problem_1.gnuplot

problem_2: problem_2.cpp
	$(CXX) $(CXXFLAGS) $(GSL_CFLAGS) -o $@ $< $(GSL_LIBS)

plot_2: problem_2
	./problem_2
	gnuplot problem_2.gnuplot

clean:
	rm -f problem_1 problem_2 problem_1_dt_*.dat problem_2_dt_*.dat \
		problem_1.gnuplot problem_2.gnuplot problem_1.png problem_2.png
