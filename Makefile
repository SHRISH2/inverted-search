# Compiler
CC = gcc

# Compiler flags
CFLAGS = -Wall -g

# Target executable name
TARGET = a.out

# Source files (matched exactly with your file explorer image)
SRCS = main.c \
       create_database.c \
       display_database.c \
       inverted_search.c \
       Save_database.c \
       search_database.c \
       updatae_database.c

# Object files (automatically replaces .c with .o)
OBJS = $(SRCS:.c=.o)

# Header file dependency
DEPS = header.h

# Default rule to build the target
all: $(TARGET)

# Rule to link object files into the final executable
$(TARGET): $(OBJS)
	$(CC) $(CFLAGS) $(OBJS) -o $(TARGET)

# Rule to compile individual source files into object files
%.o: %.c $(DEPS)
	$(CC) $(CFLAGS) -c $< -o $@

# Rule to clean up build files
clean:
	rm -f $(OBJS) $(TARGET)