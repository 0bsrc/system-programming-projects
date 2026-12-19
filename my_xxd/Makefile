CC     = gcc
CFLAGS = -Wall -Wextra -std=c11 -g

# -Wall, -Wextra -> for warnings
# -std=c11 -> tells gcc to follow the 2011 standard C rules
# -g -> saves lines numbers of source code and variables names

my_xxd: main.c
	$(CC) $(CFLAGS) main.c -o my_xxd 

clean:
	rm -f my_xxd

