CC = gcc
CFLAGS = -Wall -std=c11

TARGET = lab3
BENCH = bench
SRCS = main.c deque.c sort.c file_io.c
OBJS = $(SRCS:.c=.o)

all: $(TARGET) $(BENCH)

$(TARGET): $(OBJS)
	$(CC) $(CFLAGS) -o $(TARGET) $(OBJS)

%.o: %.c
	$(CC) $(CFLAGS) -c $< -o $@

$(BENCH): bench.c deque.c sort.c
	$(CC) $(CFLAGS) -o $(BENCH) bench.c deque.c sort.c

clean:
	rm -f $(OBJS) $(TARGET) $(TARGET).exe $(BENCH) $(BENCH).exe data.txt