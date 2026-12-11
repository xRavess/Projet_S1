CC = gcc
CFLAGS = -Wall -Wextra -std=c11 -g
TARGET = crashTech
SRC = main.c avl.c crash_data.c year_data.c age_data.c
OBJ = $(SRC:.c=.o)

all: $(TARGET)

$(TARGET): $(OBJ)
 $(CC) $(CFLAGS) -o $@ $^

%.o: %.c
 $(CC) $(CFLAGS) -c $< -o $@

avl.o: avl.c avl.h
crash_data.o: crash_data.c crash_data.h avl.h
year_data.o: year_data.c year_data.h
age_data.o: age_data.c age_data.h
main.o: main.c crash_data.h year_data.h age_data.h

clean:
 rm -f $(OBJ) $(TARGET)

.PHONY: all clean

