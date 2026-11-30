CC = gcc
CFLAGS = -std=c11 -Wall -Wextra
TARGET = disk_scheduling
SOURCE = disk_scheduling.c

all:
	$(CC) $(CFLAGS) -o $(TARGET) $(SOURCE)

clean:
	rm -f $(TARGET)
