CC = gcc
CFLAGS = -Wall -Wextra -std=c99 -I include
TARGET = image_converter

SRCS = src/main.c src/image.c src/print_image.c
OBJS = $(SRCS:.c=.o)

.PHONY: all run clean

all: $(TARGET)

$(TARGET): $(OBJS)
	$(CC) $(CFLAGS) $(OBJS) -o $(TARGET) -lm

%.o: %.c
	$(CC) $(CFLAGS) -c $< -o $@

run: $(TARGET)
	./$(TARGET) $(IMG) $(W) $(H) $(R)

clean:
	rm -f $(OBJS) $(TARGET)