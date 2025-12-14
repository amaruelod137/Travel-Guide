CXX = g++
CXXFLAGS = -ansi -pedantic -Wall -std=c++11 -g 	

all: TP2

TP2: main.cpp catalogue.cpp trajet.cpp trajetSimple.cpp trajetCompose.cpp
	$(CXX) $(CXXFLAGS) main.cpp catalogue.cpp trajet.cpp trajetSimple.cpp trajetCompose.cpp -o trajets

clean:
	rm -f trajets
