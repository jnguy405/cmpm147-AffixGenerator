CXX = g++
CXXFLAGS = -std=c++11 -Wall
TARGET = armor_generator
OUTPUT_FILE = armor_examples.txt

all: $(TARGET) output

$(TARGET): main.o generator.o
	$(CXX) -o $(TARGET) main.o generator.o

main.o: main.cpp main.h generator.h
	$(CXX) $(CXXFLAGS) -c main.cpp

generator.o: generator.cpp generator.h main.h
	$(CXX) $(CXXFLAGS) -c generator.cpp

output: $(TARGET)
	./$(TARGET) > $(OUTPUT_FILE)
	@echo "Generated $(OUTPUT_FILE)"

clean:
	rm -f *.o $(TARGET) $(OUTPUT_FILE)

run: $(TARGET)
	./$(TARGET)

run-output: $(TARGET)
	./$(TARGET) | tee $(OUTPUT_FILE)
	@echo "Output saved to $(OUTPUT_FILE)"

.PHONY: all clean run run-output output