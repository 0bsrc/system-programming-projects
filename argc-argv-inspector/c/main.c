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

/** INDICES STRUCT*/
typedef struct {
    int *data;
    int length;
} Indices;

/* FUNCTIONS PROTOTYPES */

void error_handling(int);
int contain_option(char**, char*,char*);
void verify_unknown_options(char**);
char* to_upper(char*);
void reverse(int*, int);
void print_result(char**,int,int,Indices);
int existingOption(char*);
/* MAIN FUNCTION */

int main(int argc, char** argv){

	/*
	 * `char **argv` and `char *argv[]` are treated as the same if used as function parameters.
	 * If not used as function parameters they are different because -> `char *argv[]` is an array of pointers, while `char **argv` is a pointer to a pointer to a char. (what?)
	 * */

	/* ERROR HANDLING **/ 
	// no arguments error
	if(argc==1){
		fprintf(stderr, "Error in '%s' : No Arguments Provided", __func__);
		exit(1);
	} 

	// unknown-options error
	verify_unknown_options(argv);

	/*Indices array*/
	Indices indices = {
		.data = malloc(argc * sizeof *indices.data),
		.length = 0,
	};

	if(indices.data == NULL){
		error_handling(errno);
	}

	int i = 0, k = 0;
	while(argv[i] != NULL){
		if(!existingOption(argv[i])){
			indices.data[k] = i;
			++k;
		}
		++i;
	}
	indices.length = k;

	/* UPPER OPTION */
	if(contain_option(argv, "--upper", "-u")){
		for(int k = 1; k < indices.length; ++k){
			argv[k] = to_upper(argv[indices.data[k]]);
		}
	}

	/* REVERSE OPTION */
	int reverseVal = contain_option(argv, "--reverse", "-r");

	print_result(argv,reverseVal, argc, indices);

	free(indices.data);

	return EXIT_SUCCESS;
}

/* FUNCTIONS IMPLEMENTATIONS */

void error_handling(int errnumber){
	fprintf(stderr, "Error in '%s': %s (errno=%d)\n", __func__, strerror(errnumber), errnumber);
	// fprintf allows to specify which stream to send this.
	////
	exit(1);
}

int contain_option(char** argv, char *full, char *short_arg){

	int i = 1;
	while(argv[i] != NULL){
		if(strcmp(argv[i], full) == 0 || strcmp(argv[i], short_arg) == 0) return 1;
		++i;
	}

	return 0;
}

int existingOption(char* option){
	
	for(size_t i = 0; i < sizeof(options) / sizeof(options[0]); ++i){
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

	size_t i = 0; 
	while(argument[i] != '\0'){
		if(argument[i] >= 'a' && argument[i] <= 'z'){
			argument[i] -= 32; 
		}
		++i;
	}		
	return argument;
}

void reverse(int *data, int length){

	int left = 1;
	int right = length - 1;
	
	while(left < right){

		int temp = data[left];
		data[left] = data[right];
		data[right] = temp;

		++left;
		--right;
	}
}

void print_result(char** argv, int reverseVal, int argc, Indices indices){

	if (reverseVal) reverse(indices.data, indices.length);  

	// Print banner
	printf("=== ARGC / ARGV INSPECTOR ===\n");
	// Print argc
	printf("argc = %d\n", argc);
		
	for(int i = 1; i < indices.length; ++i){

		// Print arguments
		printf("\n[INDEX %d]\n", indices.data[i]);
		printf("Value:       %s\n", argv[indices.data[i]]);
		printf("Byte Length: %zu\n", strlen(argv[indices.data[i]]));
		printf("Address:     %p\n\n", (void *)argv[indices.data[i]]);
	}

	// Print summary
	printf("=== SUMMARY ===\n");
	printf("Arguments excluding argv[0]:       %d\n", indices.length-1);
	printf("Total arguments including argv[0]: %d\n", indices.length);
}
