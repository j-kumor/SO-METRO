CXXFLAGS = -std=c++17 -Wall -Wextra

all: metro

metro: main.cpp common.cpp common.hpp
	$(CXX) $(CXXFLAGS) -o $@ main.cpp common.cpp

clean:
	rm -f metro metro.log
