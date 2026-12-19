CXX = g++
CXXFLAGS = -std=c++17 -Wall -Wextra -O2

TARGET = memlab
CORE_TARGET = memlab-core

SOURCE = main.cpp
CORE_SOURCE = core.cpp

all: $(TARGET) $(CORE_TARGET)

$(TARGET): $(SOURCE)
	$(CXX) $(CXXFLAGS) $(SOURCE) -o $(TARGET)

$(CORE_TARGET): $(CORE_SOURCE)
	$(CXX) $(CXXFLAGS) $(CORE_SOURCE) -o $(CORE_TARGET)

run: $(TARGET)
	./$(TARGET)

clean:
	rm -f $(TARGET) $(CORE_TARGET)

.PHONY: all run clean

.PHONY: all run clean
