CXX = g++
CXXFLAGS = -std=c++17 -Wall -O2
SRC = src/main.cpp src/Library.cpp src/Book.cpp src/User.cpp src/Transaction.cpp src/Date.cpp
TARGET = library_system

all: $(TARGET)

$(TARGET): $(SRC)
	$(CXX) $(CXXFLAGS) -o $(TARGET) $(SRC)

run: all
	./$(TARGET)

clean:
	rm -f $(TARGET)
	rm -rf data

.PHONY: all run clean
