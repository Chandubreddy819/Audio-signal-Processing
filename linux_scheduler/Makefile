CXX = g++
CXXFLAGS = -std=c++17 -Wall -pthread
SRC = main.cpp Task.cpp Scheduler.cpp
OBJ = $(SRC:.cpp=.o)
TARGET = scheduler_demo

all: $(TARGET)

$(TARGET): $(OBJ)
	$(CXX) $(CXXFLAGS) -o $@ $^

%.o: %.cpp
	$(CXX) $(CXXFLAGS) -c $< -o $@

clean:
	rm -f $(OBJ) $(TARGET)

.PHONY: all clean
