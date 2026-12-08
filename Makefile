CXX = g++
CXXFLAGS = -std=c++17 -Wall

lab6: main.cpp algorithms.cpp output.cpp
	$(CXX) $(CXXFLAGS) main.cpp algorithms.cpp output.cpp -o lab6

clean:
	rm -f lab6
