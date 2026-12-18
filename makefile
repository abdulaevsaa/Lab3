CC = gcc
CFLAGS = -Wall -std=c11

TARGET = lab3
SRCS = main.c deque.c sort.c file_io.c
OBJS = $(SRCS:.c=.o)

all: $(TARGET)

$(TARGET): $(OBJS)
	$(CC) $(CFLAGS) -o $(TARGET) $(OBJS)

%.o: %.c
	$(CC) $(CFLAGS) -c $< -o $@

clean:
	rm -f $(OBJS) $(TARGET) $(TARGET).exe data.txt

bench: bench.c deque.c sort.c
	$(CC) $(CFLAGS) -o bench bench.c deque.c sort.c