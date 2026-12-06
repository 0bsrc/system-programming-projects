#include <stdio.h> // Header file containing standard input and output functions
#include <stdlib.h> // Header file containing other general purpose functions
#include <errno.h>
#include <string.h>

/*
 * stdio.h and stdlib.h are files containing declarations of functions, whose implementations actually already lives inside our systems
 * The actual implementation of the functions lives inside libraries
 * In Dynamically Linked systems shared libraries are loaded into RAM (in different positions for each execution) and are used by multiple programs, those libraries contains the implementations for those header files
 * */

/*GLOBAL VARIABLES*/

char options[] = {"--reverse", "-r", "--upper", "-u"}

/* FUNCTIONS DECLARATIONS */

char* error_handling(int);
int contain_arg(int,char**,char*);
void verify_unknown_options(char**);

/* MAIN FUNCTION */

int main(int argc, char** argv){

	/*
	 * `char **argv` and `char *argv[]` are treated as the same if used as function parameters.
	 * If not used as function parameters they are different because -> `char *argv[]` is an array of pointers, while `char **argv` is a pointer to a pointer to a char. (what?)
	 * */

	/* ERROR HANDLING **/ 
	// no arguments error
	if(argc==1) error_handling(errno);

	// unknown-options error
	verify_unknown_options();

	/* UPPER OPTION */
	upper_index=contain_arg(argv, "--upper", "-r");
	if(upper_index){
		int i = 1;
			}

	/* REVERSE OPTION */
	reverse_index=contain_arg(argv, "--reverse", "-r");
	if(reverse_index){
		int i = 1;
	
	}



	return 0;
}

/* FUNCTIONS IMPLEMENTATIONS */

char* error_handling(int errnumber){
	fprintf(stderr, "Error in '%s': %s (errno=%d)\n", __func__, strerror(errnumber), errnumber);
	// fprintf allows to specify which stream to send this.
	////
	exit(1);
}

int contain_arg(char** argv, char *argument){

	int i = 1;
	while(argv[i] != NULL){
		if(strcmp(argv[i], argument) == 0) return i;
		++i;
	}

	return 0;
}

void verify_unknown_options(char** argv){
	int i = 1;
	while(argv[i] != NULL){
		if(argv[i][0] == '-'){
			fprintf(stderr, "Error: Unknown option '%s' for command '%s'.", argv[i], argv[0]);
			exit(1);
		}
	}
}
