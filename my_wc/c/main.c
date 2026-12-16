#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdbool.h> 

/* Defining Project Goals: wc-clone 
 * Reimplement the original wc terminal tool.
 *
 * Features:
 * - Read one or more files (or from stdin directly if no file is provided)
 * - Count lines, words, and characters.
 * - Implement:
	 * -c -> characters
	 * -l -> lines 
	 * -w -> words
 *
 * Requires fgetc, fopen, fclose
 *
 *
 * */

/**/

/*GLOBAL VARIABLES / STRUCTS*/

const char *options[] = {
    "-c", "--bytes",
    "-m", "--chars",
    "-l", "--lines",
    "--files0-from", // takes a required argument (=F)
    "-L", "--max-line-length",
    "-w", "--words",
    "--help",
    "--version",
    NULL
};

// Indices Struct

typedef struct{
	int *data;
	int length;
}Indices;

/* FUNCTION PROTOTYPES */


void verify_unknown_options(char**);
bool is_known_option(char*);
void usage();
void version();
bool contain_argument(char*,char**);

/*MAIN FUNCTION*/

int main(int argc, char**argv){

	// Esempio di commando: wc [opzione] file/stdin
	
	/* ERROR HANDLING */
	
	// No Arguments Provided	
	if(argc == 1){
		// STDIN BY DEFAULT - lines, words, bytes	
	}

	// Verify if the user type un-recognized options
	verify_unknown_options(argv);

	// ============

	/* INDICES of all the arguments that ARE NOT options. struct needs to be defined here*/

	Indices indices = {
		.data = malloc(argc * sizeof *indices.data),
		.length = 0,
	};

	int i = 0;
	while(argv[i] != NULL){
		if(!is_known_option(argv[i])){
			indices.data[i] = i;
		}
		++i;
	}

	// Error handling: No file-name/stream provided
	
	// ============
	
	/*DIFFERENT CASES*/

	// --help, --version

	if (contain_argument("--version", argv)) {
		version();
		return 0;
	}else if (contain_argument("--help", argv)){
		usage();
		return 0;
	}

	// FILES
	
	// STDIN


	


	

	return 0;
}

/*FUNCTION IMPLEMENTATIONS*/

// USAGE FUNCTION


// IS KNOWN OPTION??

bool is_known_option(char* option){

	int i = 0;
	while(options[i] != NULL){
		if(!strcmp(option, options[i])){
			return true;
		}
		++i;
	}

	return false;
}

// VERIFY UNKNOWN OPTIONS
void verify_unknown_options(char** argv){

	int i = 0;
	while(argv[i] != NULL){
		if(argv[i][0] == '-' && !is_known_option(argv[i])){
			fprintf(stderr, "Error in %s : invalid option -- '%c\nTry '%s --help' for more information.\n", argv[0], argv[i], argv[0]);
			exit(1);
		}
		++i;
	}
}

bool contain_argument(char* argument, char** argv){

	int i = 0; 
	while(argv[i] != NULL){
		if(!strcmp(argv[i], argument)){
			return true;
		}	
		++i;
	}

	return false;
}

/*CASES*/

// help (usage function)
void usage(){

	printf(
		"Usage: wc [OPTION]... [FILE]...\n"
		"Print newline, word, and byte counts for each FILE, and a total line if\n"
		"more than one FILE is specified.\n"
		"With no FILE, or when FILE is -, read standard input.\n"
		" -c, --bytes            print the byte counts\n"
		" -m, --chars            print the character counts\n"
		" -l, --lines            print the newline counts\n"
		"	--files0-from=F    read input from the files specified by\n"
		"			   NUL-terminated names in file F\n"
		" -L, --max-line-length  print the maximum display width\n"
		" -w, --words            print the word counts\n"
		"	--help             display this help and exit\n"
		"	--version          output version information and exit\n"
	);	
}
// version
void version(){

	printf(
	   "my_wc 1.0.0\n"
           "Copyright (C) 2026 0bsrc\n"
	   "This is free software: you are free to change and redistribute it.\n"
           "There is NO WARRANTY, to the extent permitted by law.\n"
           "\n"
           "Written by 0bsrc\n"
	);
}
