CC = gcc

CFLAGS = -Wall -Wextra -Wpedantic -g -O0

TARGET = telemetry

all:
	$(CC) $(CFLAGS) src/main.c -o $(TARGET)

clean:
	rm -f $(TARGET)