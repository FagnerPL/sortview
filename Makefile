CC = gcc
CFLAGS = -Wall -Wextra -g
LIBS = -lncurses

TARGET = sortview

SRC = src/main.c src/visualizer.c src/algorithms.c

all: $(TARGET)

$(TARGET): $(SRC)
	$(CC) $(CFLAGS) -o $(TARGET) $(SRC) $(LIBS)

clean:
	rm -f $(TARGET)