CC = gcc
CFLAGS = -Wall -Wextra -std=c11
SRCS = main.c
OBJS = $(SRCS:.c=.o)
TARGET = ej

all: $(TARGET)

$(TARGET): $(OBJS)
	$(CC) $(CFLAGS) $(OBJS) -o $(TARGET)

%.o: %.c
	$(CC) $(CFLAGS) -c $< -o $@

clean:
	rm -f $(OBJS) $(TARGET)

clean_o:
	rm -f $(OBJS)