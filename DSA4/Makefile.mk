CXX = g++
CC = gcc
CXXFLAGS = -Wall -Wextra -O2 -std=c++11
CFLAGS = -Wall -Wextra -O2 -std=c99
TARGET = compression_test
OBJECTS = main.o rle.o huffman.o

$(TARGET): $(OBJECTS)
	$(CXX) -o $@ $^

main.o: main.cpp rle.h huffman.h
	$(CXX) $(CXXFLAGS) -c main.cpp

rle.o: rle.c rle.h
	$(CC) $(CFLAGS) -c rle.c

huffman.o: huffman.c huffman.h
	$(CC) $(CFLAGS) -c huffman.c

clean:
	rm -f $(TARGET) $(OBJECTS) *.huff

test: $(TARGET)
	./$(TARGET)

.PHONY: clean test