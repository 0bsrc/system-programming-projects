CC = gcc
CFLAGS = -Wall -Wextra -std=c17 -g
TARGET = argc-argv-inspector

# Automatically find all .c files and map them to .o files
SRCS = $(wildcard *.c)
OBJS = $(SRCS:.c=.o) # Searches inside SRCS for files terminating in .c and replace .c extension with .o extension.

# Default rule (runs when you just type 'make')
all: $(TARGET)

# Link object files into the final executable
$(TARGET): $(OBJS)
	$(CC) $(CFLAGS) -o $@ $^
	
	# $@ - current target (in this case $(TARGET))
	# $^ Every target dependencies

# Compile each .c file into an .o object file
%.o: %.c
	$(CC) $(CFLAGS) -c $< -o $@

	# $< - The first dependency (from left) of the target
	  # This expression select every .o file, for this reason $< is ok
	# -c -> Tells to compile without linking (this is done above)

# Remove build artifacts
clean:
	rm -f $(OBJS) $(TARGET)

# Declare non-file targets so make doesn't get confused if a file named 'clean' exists
.PHONY: all clean


