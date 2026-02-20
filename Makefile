CC     = gcc
CFLAGS = -Wall -Wextra -Werror -std=c11

SRC    = hashmap.c main.c
OBJ    = $(SRC:.c=.o)
TARGET = hashmap

all: $(TARGET)

$(TARGET): $(OBJ)
	$(CC) $(CFLAGS) -o $@ $^

%.o: %.c
	$(CC) $(CFLAGS) -c $< -o $@

clean:
	rm -f $(OBJ) $(TARGET)

.PHONY: all clean
