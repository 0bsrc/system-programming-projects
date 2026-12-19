#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h> // for isprint() 
#include <errno.h>

/*my_xxd - VERSION 1*/

/*DEFINING THE PROJECT GOALS
 *
 * This is VERSION 1 of the xxd clone.
 *
 * Feature			Will learn:
 * Read a file -> 		fopen, fread, fclose
 * Hexadecimal output ->	Integer formatting, %02x
 * ASCII representation ->	Character handling, isprint()
 * FILE offsets		->  	size_t,  integer formatting
 * 16 bytes per line	->	Arrays, loops, buffer management
 * Command-line arguments ->	argc, argv
 * stdin support	-> 	FILE streams
 * 
 * */

/* Global Variables */

#define VERSION "1.0.0"

#define PROGRAM_NAME "my_xxd"

/* Prototyeps */

void error_handling(int);
void print_usage();
void print_help();
bool contain_argument(char*, char**);
void print_version();

/* Main */

int main(int argc, char**argv){

	/* Help function */
	
	if(contain_argument("--help", argv) | contain_argument("-h", argv)){
		print_help();
		exit(0);
	}else if(contain_argument("--version", argv) | contain_argument("-v", argv)){
		print_version();
		exit(0);
	}

	/*ERROR HANDLING*/

	// my_xxd reads data from standard input stream or from a single file.
	// If more than 1 file is provided -> the hexdump of the first file will be stored in the second file.

	// Too many arguments
	
	if(argc > 3){
		print_usage();
		exit(1);
	}

	// Defining Input and Output streams

	FILE* input = ((argc == 2) | (argc == 3))? fopen(argv[1], "r"): stdin;
	FILE* output = (argc == 3)? fopen(argv[2], "w"): stdout;

	if((input == NULL) | (output == NULL)){
		error_handling(errno);
		exit(1);
	}
	
	//
	
	size_t size = 16;
	char buffer[size];
	unsigned int offset = 0;
	size_t r;
	int grouping = 2;
	while((r = fread(buffer,1,size,input)) > 0){

		char stringa[r];
		
		// Print the offset in hexadecimal format
		printf("%08x: ", offset);
		// Print every byte as two hexadecimal values.
		for(size_t i = 0; i < r; ++i){
			printf(((i%grouping == 1)? "%02x ":"%02x"), buffer[i]);
			stringa[i] = (!isprint(buffer[i]))? '.': buffer[i];
		}

		printf("\t");
		fwrite(stringa,1, sizeof(stringa), output);

		offset += r;
	}

	if(input != stdin) fclose(input);
	if(output != stdout) fclose(output);

	return EXIT_SUCCESS;
}

/* Functions Implementations */

bool contain_argument(char* argument, char** argv){
	
	int i = 0;
	while(argv[i] != NULL){
		if(!(strcmp(argument, argv[i]))) {
			return true;
		}
		++i;
	}

	return false;
}

void error_handling(int err){
	fprintf(stderr, "%s : %s : (errno=%d)", PROGRAM_NAME, strerror(err), err);
}

void print_usage(){
	fprintf(stderr,
        "Usage: %s [infile [outfile]]\n"
        "       %s -h\n",
        PROGRAM_NAME, PROGRAM_NAME);
}

void print_help(){

	printf(
        "Usage: %s [infile [outfile]]\n"
        "\n"
        "Display a hexadecimal dump of a file.\n"
        "\n"
        "Arguments:\n"
        "  infile     Input file (default: stdin)\n"
        "  outfile    Output file (default: stdout)\n"
        "\n"
        "Options:\n"
        "  -h --help        Display this help message\n"
        "  -v --version        Display version information\n",
        PROGRAM_NAME
    );
}

void print_version(){
	printf("my_xxd %s", VERSION);
}
