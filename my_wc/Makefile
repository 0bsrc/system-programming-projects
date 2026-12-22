CC     = gcc
CFLAGS = -Wall -Wextra -std=c11 -g

# -Wall, -Wextra -> for warnings
# -std=c11 -> tells gcc to follow the 2011 standard C rules
# -g -> saves lines numbers of source code and variables names - debugging metadata basically

my_wc: main.c
	$(CC) $(CFLAGS) main.c -o my_wc

clean:
	rm -f my_wc


