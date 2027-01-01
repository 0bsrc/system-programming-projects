CC     = gcc
CFLAGS = -Wall -Wextra -fsanitize=address,undefined -std=c11 -g

# -Wall, -Wextra -> for warnings
# -std=c11 -> tells gcc to follow the 2011 standard C rules
# -g -> saves lines numbers of source code and variables names

mycaesar: main.c
	$(CC) $(CFLAGS) main.c -o mycaesar 

clean:
	rm -f mycaesar

