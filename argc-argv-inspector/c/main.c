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

const char *options[] = {"--reverse", "-r", "--upper", "-u"};

/* FUNCTIONS PROTOTYPES */

void error_handling(int);
int contain_option(char**, char*,char*);
void verify_unknown_options(char**);
char* to_upper(char*);
void reverse(int,char**);
void print_result(char**,int, int);
int existingOption(char*);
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
	verify_unknown_options(argv);

	/* UPPER OPTION */
	if(contain_option(argv, "--upper", "-u")){
		int i = 1;
		while(argv[i] != NULL){ 

			if(!existingOption(argv[i])){
				argv[i] = to_upper(argv[i]); 
			}else if(strcmp(argv[i], "--upper") == 0 || strcmp(argv[i], "-u") == 0){
				argv[i] = "--invalidated";
			}
			++i;	
		}
	}

	/* REVERSE OPTION */
	int reverseVal = 0;
	if(contain_option(argv, "--reverse", "-r")){
		int i = 1;
		reverseVal = 1;	
		while(argv[i] != NULL){
			if(strcmp(argv[i], "--reverse") == 0 || strcmp(argv[i], "-r") == 0){
				argv[i] = "--invalidated";
			}
			++i;
		}	
	}

	print_result(argv,reverseVal, argc);

	return 0;
}

/* FUNCTIONS IMPLEMENTATIONS */

void error_handling(int errnumber){
	fprintf(stderr, "Error in '%s': %s (errno=%d)\n", __func__, strerror(errnumber), errnumber);
	// fprintf allows to specify which stream to send this.
	////
	exit(1);
}

int contain_option(char** argv, char *argument_full, char *argument_short){

	int i = 1;
	while(argv[i] != NULL){
		if(strcmp(argv[i], argument_full) == 0 || strcmp(argv[i], argument_short) == 0) return 1;
		++i;
	}

	return 0;
}

int existingOption(char* option){
	
	for(unsigned long i = 0; i < sizeof(options) / sizeof(options[0]); ++i){
		if(strcmp(option, options[i]) == 0) return 1;
	}

	return 0;
}

void verify_unknown_options(char** argv){
	int i = 1;
	while(argv[i] != NULL){
		if(argv[i][0] == '-' && !existingOption(argv[i])){
			fprintf(stderr, "Error: Unknown option '%s' for command '%s'.", argv[i], argv[0]);
			exit(1);
		}
		++i;
	}
}

char* to_upper(char* argument){

	for(size_t i = 0; i < strlen(argument); ++i){
		if(argument[i] >= 'a' && argument[i] <= 'z'){
			argument[i] -= 32; 
		}
	}		
	return argument;
}

void reverse(int argc, char** argv){
	
	int i = argc-1;

	// Print banner
	printf("=== ARGC / ARGV INSPECTOR ===\n");
	// Print argc
	printf("argc = %d\n", argc);

	// Print arguments
	int args_counter = 0;
	while(i>=0){
		if(strcmp(argv[i], "--invalidated")){
			printf("\n[INDEX %d]\n", i);
			printf("Value:       %s\n", argv[i]);
			printf("Byte Length: %lu\n", strlen(argv[i]));
			printf("Address:     %p\n\n", (void *)argv[i]);

			args_counter+=1;
		}
		--i;
	}

	// Print summary
	printf("=== SUMMARY ===\n");
	printf("Arguments excluding argv[0]:       %d\n", args_counter-1);
	printf("Total arguments including argv[0]: %d\n", args_counter);

}

void print_result(char** argv, int reverseVal, int argc){
	if(reverseVal == 1){
		reverse(argc, argv);
	}else{
		
		int i = 0;

		// Print banner
		printf("=== ARGC / ARGV INSPECTOR ===\n");
		// Print argc
		printf("argc = %d\n", argc);
	
		// Print arguments
		int args_counter = 0;
		while(argv[i] != NULL){
			if(strcmp(argv[i], "--invalidated")){
				printf("\n[INDEX %d]\n", i);
				printf("Value:       %s\n", argv[i]);
				printf("Byte Length: %lu\n", strlen(argv[i]));
				printf("Address:     %p\n\n", (void *)argv[i]);

				args_counter+=1;
			}
			++i;
		}

		// Print summary
		printf("=== SUMMARY ===\n");
		printf("Arguments excluding argv[0]:       %d\n", args_counter-1);
		printf("Total arguments including argv[0]: %d\n", args_counter);

	}
}
