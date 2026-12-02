CC      = gcc
CFLAGS  = -Wall -Wextra -g
TARGET  = urgency_cases
SRC     = $(wildcard src/*.c)
HDR     = $(wildcard src/*.h)

.PHONY: build run test clean

build: $(TARGET)

$(TARGET): $(SRC) $(HDR)
	$(CC) $(CFLAGS) $(SRC) -o $(TARGET)

run: build
	./$(TARGET) examples/sample.in

test: build
	./tests/run_tests.sh ./$(TARGET)

clean:
	rm -f $(TARGET)
