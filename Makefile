CXXFLAGS = -std=c++17 -Wall -Wextra
LIB = common.cpp ipc.cpp
HDR = common.hpp ipc.hpp

all: metro kasa pasazer maszynista

metro: main.cpp $(LIB) $(HDR)
	$(CXX) $(CXXFLAGS) -o $@ main.cpp $(LIB)

kasa: kasa.cpp $(LIB) $(HDR)
	$(CXX) $(CXXFLAGS) -o $@ kasa.cpp $(LIB)

pasazer: pasazer.cpp $(LIB) $(HDR)
	$(CXX) $(CXXFLAGS) -o $@ pasazer.cpp $(LIB)

maszynista: maszynista.cpp $(LIB) $(HDR)
	$(CXX) $(CXXFLAGS) -o $@ maszynista.cpp $(LIB)

clean:
	rm -f metro kasa pasazer maszynista metro.log
