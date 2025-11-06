# compile 
CC = gcc
CFLAGS := -Wall -Wextra -g -pedantic -Ilib
VFLAGS := --leak-check=full

TARGET := app
SRCS := orient.c lib/analysis.c lib/geometry.c lib/mesh.c lib/utils.c
OBJS := $(SRCS:.c=.o)

# compile rule
$(TARGET): $(OBJS)
	$(CC) $(CFLAGS) -o $@ $^ -lm

# rule for output files
%.o : %.c
	$(CC) $(CFLAGS) -c $< -o $@

run : $(TARGET)
	./$(TARGET)

valgrind: $(TARGET)
	valgrind $(VFLAGS) ./$(TARGET)

clean: 
	rm -f $(OBJS) $(TARGET) lib/*.o
