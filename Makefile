CXX      := g++
CXXFLAGS := -std=c++14 -O2 -Wall -Wextra -Wno-unused-variable
TARGET   := graph_app
SRCS     := main.cpp Graph.cpp Algorithms.cpp Benchmark.cpp

all: $(TARGET)

$(TARGET): $(SRCS)
	$(CXX) $(CXXFLAGS) $(SRCS) -o $(TARGET)

run: all
	./$(TARGET)

clean:
	del /f /q $(TARGET).exe 2>nul || rm -f $(TARGET)

.PHONY: all run clean
