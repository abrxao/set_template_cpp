CXX=g++
CXXFLAGS=-O2 -Wall -Wextra --std=c++11 -g -I./include
SRCSPATH=./src
INCPATH=./include
EXECPATH=./bin
SOURCES=$(SRCSPATH)/set_test.cpp
EXEC=set

all: $(EXECPATH)/$(EXEC)

$(EXECPATH)/$(EXEC): $(SOURCES) $(INCPATH)/Set.h
	@mkdir -p $(EXECPATH)
	$(CXX) $(CXXFLAGS) $(SOURCES) -o $@

clean:
	rm -f *.o

allclean: clean
	rm -f $(EXECPATH)/$(EXEC)

.PHONY: all clean allclean