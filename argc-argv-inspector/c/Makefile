CC     := gcc
CFLAGS := -Wall -Wextra -std=c11 -g

# -Wall, -Wextra -> for warnings
# -std=c11 -> tells gcc to follow the 2011 standard C rules
# -g -> saves lines numbers of source code and variables names

argc-argv-inspector: main.c
	$(CC) $(CFLAGS) main.c -o argc-argv-inspector

clean:
	rm -f argc-argv-inspector

# Difference between := and =
# := -> save/modify the value right now
# = -> maintain just the placeholder and only when it's used will replace
#
# A := hello
# B := $(A) world -> becomes `hello world` RIGHT NOW (With `=` the value would be modified only when B is actually used)
# A := bye
#

