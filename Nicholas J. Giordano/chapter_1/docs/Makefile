CXX ?= g++
CXXFLAGS ?= -std=c++17 -O2 -Wall -Wextra -pedantic

.PHONY: all plot plot_2 plot_3 plot_4 plot_5 plot_6 clean

all: problem_1 problem_2 problem_3 problem_4 problem_5 problem_6

problem_1: problem_1.cpp
	$(CXX) $(CXXFLAGS) -o $@ $<

plot: problem_1
	./problem_1
	gnuplot problem_1.gnuplot

problem_2: problem_2.cpp
	$(CXX) $(CXXFLAGS) -o $@ $<

plot_2: problem_2
	./problem_2
	gnuplot problem_2.gnuplot

problem_3: problem_3.cpp
	$(CXX) $(CXXFLAGS) -o $@ $<

plot_3: problem_3
	./problem_3
	gnuplot problem_3.gnuplot

problem_4: problem_4.cpp
	$(CXX) $(CXXFLAGS) -o $@ $<

plot_4: problem_4
	./problem_4
	gnuplot problem_4.gnuplot

problem_5: problem_5.cpp
	$(CXX) $(CXXFLAGS) -o $@ $<

plot_5: problem_5
	./problem_5
	gnuplot problem_5.gnuplot

problem_6: problem_6.cpp
	$(CXX) $(CXXFLAGS) -o $@ $<

plot_6: problem_6
	./problem_6
	gnuplot problem_6.gnuplot

clean:
	rm -f problem_1 problem_2 problem_3 problem_4 problem_5 problem_6 \
		problem_1_dt_*.dat problem_2_dt_*.dat \
		problem_3_dt_*.dat problem_4_ratio_*.dat problem_5_initial_*.dat \
		problem_6_b*_dt_*.dat \
		problem_1.gnuplot problem_2.gnuplot problem_3.gnuplot \
		problem_4.gnuplot problem_5.gnuplot problem_6.gnuplot \
		problem_1.png problem_2.png problem_3.png problem_4.png \
		problem_5.png problem_6.png
