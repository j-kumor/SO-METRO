CXXFLAGS = -std=c++17 -Wall -Wextra

all: metro

metro: main.cpp common.cpp ipc.cpp common.hpp ipc.hpp
	$(CXX) $(CXXFLAGS) -o $@ main.cpp common.cpp ipc.cpp

clean:
	rm -f metro metro.log
