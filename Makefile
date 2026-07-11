CXX = g++
CXXFLAGS = -std=c++17 -Wall

# Gather all source files
SRCS = src/main.cpp src/lexer.cpp src/parser.cpp src/btree.cpp src/engine.cpp
OBJS = $(SRCS:.cpp=.o)
EXEC = sql_engine

all: $(EXEC)

$(EXEC): $(OBJS)
	$(CXX) $(CXXFLAGS) -o $@ $^

clean:
	rm -f src/*.o $(EXEC)