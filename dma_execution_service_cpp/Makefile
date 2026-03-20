CXX = c++
CXXFLAGS = -std=c++17 -Wall -Wextra -pedantic -O2
OBJS = order.o risk_control.o execution_service.o

all: example

example: $(OBJS) example.cpp
	$(CXX) $(CXXFLAGS) example.cpp $(OBJS) -o example

%.o: %.cpp %.h
	$(CXX) $(CXXFLAGS) -c $< -o $@

clean:
	rm -f $(OBJS) example

.PHONY: all clean
