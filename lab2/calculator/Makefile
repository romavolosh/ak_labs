CXX = g++
CXXFLAGS = -Wall -Wextra -fPIC

.PHONY: all clean

all: calculator

calculator.o: calculator.cpp calculator.h
	$(CXX) $(CXXFLAGS) -c calculator.cpp -o calculator.o

libcalculator.a: calculator.o
	ar rcs libcalculator.a calculator.o

main.o: main.cpp calculator.h
	$(CXX) $(CXXFLAGS) -c main.cpp -o main.o

calculator: main.o libcalculator.a
	$(CXX) main.o -L. -lcalculator -o calculator

clean:
	rm -f calculator main.o calculator.o libcalculator.a
