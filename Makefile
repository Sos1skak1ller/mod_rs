CXX = g++
CXXFLAGS = -O2 -std=c++17
TARGET = program
SOURCE = 3.cpp

all: compile run

compile: $(TARGET)

$(TARGET): $(SOURCE)
	$(CXX) $(CXXFLAGS) -o $(TARGET) $(SOURCE)

run: $(TARGET)
	./$(TARGET)
	@cat output.txt

clean:
	rm -f $(TARGET)

clean-all: clean
	rm -f output.txt

show-input:
	@echo "Входные данные:"
	@cat input.txt

show-output:
	@echo "Результат:"
	@cat output.txt

.PHONY: all compile run clean clean-all show-input show-output
