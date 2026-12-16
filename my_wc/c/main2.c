#include <stdio.h>
#include <string.h>

int main(){
	
	size_t i = strcspn("ciao", "a");

	printf("%zu", i);

	return 0;
}
