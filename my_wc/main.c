#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdbool.h>
#include <ctype.h> // for isspace()

#include <fcntl.h> // For opening and configuring files (setting the rules)
#include <unistd.h> // Used for doing the actual work with those files
#include <errno.h>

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
 * May require :
	man 3 fopen     
	man 3 fgets     	
	man 3 fgetc
	man 3 fread     
 *
 *
 * DEBUGGING SKILLS
 * 1. gcc -Wall -Wextra -g -fsanitize=address,undefined -o my_wc main.c
 * 	a. -Wall -Wextra -> For warnings
 * 	b. -g -> Generates really useful debug metadata
 * 	c. -fsanitize=address,undefined -> sanitizers : Allows to catch some errors(like reading past the bounds of an array) the exact moment they occur.
 * 		- address -> catches memory errors
 * 		- undefined -> catches C rules violations (doing something not defined by the programming language)
 * 	
 *
 * 2. debugging using gdb. 
 * */

/**/

/*GLOBAL VARIABLES / STRUCTS*/

const char *options[] = {
    "-c", "--bytes",
    "-m", "--chars",
    "-l", "--lines",
    "-L", "--max-line-length",
    "-w", "--words",
    "--help",
    "--version",
    "--stdin",
    NULL
};

// Indices Struct

typedef struct{
	int *data;
	int length;
} Indices;

/* FUNCTION PROTOTYPES */


void verify_unknown_options(char**);
bool is_known_option(char*);
void usage();
void version();
bool contain_argument(char*,char**);
void error_handling(int);
void print_result(int,char**,int,FILE*);

/*MAIN FUNCTION*/

int main(int argc, char** argv){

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

	int i = 0, k = 0;
	while(argv[i] != NULL){
		if(!is_known_option(argv[i])){
			indices.data[k] = i;
			indices.length+=1;
			++k;	
		}
		++i;
	}


	// Error handling: No file-name/stream provided
	
	// ============
	
	/*DIFFERENT CASES*/

	// --help, --version

	if (contain_argument("--version", argv)) {
		version();
	}else if (contain_argument("--help", argv)){
		usage();
	}

	// FILES
	
	if((contain_argument("--stdin", argv)) | (indices.length == 1)){
		print_result(argc, argv, indices.length, stdin);	
	}else{

		for(int i = 1; i < indices.length; ++i){

			FILE* fd = NULL;

			// File reading & Error Handling
			
			char* filename = argv[indices.data[i]];
			fd = fopen(filename, "r");

			if(fd == NULL){
				error_handling(errno);
			}

			print_result(argc, argv, indices.length, fd);
			printf("%s\n", filename);


			fclose(fd);
		}
		
	}
	

	free(indices.data);

	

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
			fprintf(stderr, "Error in %s : invalid option -- '%s\nTry '%s --help' for more information.\n", argv[0], argv[i], argv[0]);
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

void error_handling(int err){
	fprintf(stderr, "Error : %s : (errno = %d)", strerror(err), err);
	exit(1);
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
		" --stdin 		 read data from standard input stream\n"	
		" -L, --max-line-length  print the maximum display width\n"
		" -w, --words            print the word counts\n"
		"	--help             display this help and exit\n"
		"	--version          output version information and exit\n"
	);

	exit(0);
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

	exit(0);
}
// PRINT RESULT

void print_result(int argc, char** argv, int length, FILE* stream){

	// SETUP
	
	size_t lines = 0;
	size_t bytes = 0;
	size_t chars = 0;
	size_t words = 0;
	size_t max_line_length = 0;

	char buffer[1024];

	// COUNTING LINES AND CHARACTERS
	
	size_t r;
	size_t bytes_after_newline = 0;
	bool in_word = false;
	while((r = fread(buffer, 1, sizeof(buffer), stream)) > 0){

		if(r < sizeof(buffer)){
			if(ferror(stream)){
				error_handling(errno);
			}

			// if r is smaller than sizeof(buffer) then two things could have happen:
			// 	- An error - ferror(stream)
			// 	- The stream just had less bytes than expected and encountered EOF (End Of File).
		}

		for(size_t i = 0; i < r; ++i){
			
			++bytes_after_newline;

			// Lines
			if(buffer[i] == '\n'){
				++lines;	
			}
			
			// Max line length

			if(buffer[i] == '\n'){
				max_line_length = ((bytes_after_newline-1) > max_line_length)? bytes_after_newline-1: max_line_length;
				bytes_after_newline = 0;
			}

			// Characters
			if((buffer[i] & 0xC0) != 0x80){
				++chars;
			}

			// Some characters can be multi-byte.
			// UTF-8 multi-characters are made of two main sections
				// Starting byte : 110xxxxx, 1110xxxx, or 11110xxx
				// Continuation bytes (0 to 3 of these for each character) : 10xxxxxx
			// By counting only non-continuation bytes you can count the correct numbers of characters.
			
			// Words
			if(isspace(buffer[i])){
				in_word = false;
			}else if(!in_word){
				in_word = true;
				++words;
			}
		}
		// Bytes
		bytes += r;
	}

	max_line_length = (bytes_after_newline > max_line_length)? bytes_after_newline: max_line_length;
	// LAST CHECK : Stream can end with EOF

	if(argc-length>0){
		if(contain_argument("--lines", argv) | contain_argument("-l", argv)){
			printf(" %zu ", lines);
		}
		if(contain_argument("--words", argv) | contain_argument("-w", argv)){
			printf("%zu ", words);
		}
		if(contain_argument("--chars", argv) | contain_argument("-m", argv)){
			printf("%zu ", chars);
		}
		if(contain_argument("--bytes", argv) | contain_argument("-c", argv)){
			printf("%zu ", bytes);
		}
		if(contain_argument("--max-line-length", argv) | contain_argument("-L", argv)){
			printf("%zu ", max_line_length);
		}

	}else{
		printf(" %zu %zu %zu ", lines,words,bytes);
	}

}
