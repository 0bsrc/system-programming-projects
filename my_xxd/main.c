#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h> // for isprint() 
#include <errno.h>
#include <stdbool.h>

/*my_xxd - VERSION 2*/

/*DEFINING THE PROJECT GOALS
 *
 * This is VERSION 2 of the xxd clone.
 *
 * 
 * VERSION 2 FEATURES (version1 features already included) =========================================
 * 
 * Output formatting:
 *   [x] Hexadecimal dump
 *   [x] ASCII representation
 *   [x] Configurable bytes per line (-c)
 *   [x] Configurable byte grouping (-g)
 *   [x] Uppercase hexadecimal output (-u)
 *   [x] Decimal offsets (-d)
 * 
 * Input / output:
 *   [x] Read from stdin
 *   [x] Write to stdout
 *   [x] Read from an input file
 *   [x] Write to an output file
 *   [x] Binary file reading
 * 
 * Positioning and limits:
 *   [x] Skip bytes before reading (-s)
 *   [x] Limit the number of bytes dumped (-l)
 *   [x] Adjust displayed offsets (-o)
 * 
 * Command-line interface:
 *   [x] Short options
 *   [x] Long options (--help, --version)
 *   [x] Argument validation
 *   [x] Usage information
 *   [x] Help information
 *   [x] Version information
 * 
 * Error handling:
 *   [x] Invalid option handling
 *   [x] Missing option argument handling
 *   [x] Invalid numeric argument handling
 *   [x] Input file error handling
 *   [x] Output file error handling
 *   [x] Read error handling
 *   [x] Integer overflow protection
 * 
 * Implementation:
 *   [x] Modular source code
 *   [x] Fixed-size read buffer
 *   [x] No full-file loading into memory
 *   [x] Makefile
 *   [x] README documentation
 *   [x] Test coverage
 *
 * */

/* Global Variables */

#define VERSION "2.0.0"

#define PROGRAM_NAME "my_xxd"

typedef struct {

	File* input;
	File* output;

	size_t cols;           
	size_t group_size;    
	bool uppercase;       
	bool decimal_offset;   

	int64_t seek;        
	bool has_seek;      
	uint64_t len;      
	bool has_len;    

	uint64_t display_offset; 

} Output_formatting;

struct option long_options[] = {
    {"cols",      required_argument, NULL, 'c'},
    {"groupsize", required_argument, NULL, 'g'},
    {"uppercase", no_argument,       NULL, 'u'},
    {"decimal",   no_argument,       NULL, 'd'},
    {"seek",      required_argument, NULL, 's'},
    {"len",       required_argument, NULL, 'l'},
    {"offset",    required_argument, NULL, 'o'},
    {"help",      no_argument,       NULL, 'h'},
    {"version",   no_argument,       NULL, 'v'},
    {NULL,        0,                 NULL,  0 }
}
/* Prototyeps */

void error_handling(int);
void print_usage();
void print_help();
bool contain_argument(char*, char**);
void print_version();
void print_everytghin(Output_formatting);

Ouput_formatting display_default_formatting();

/* Main */

int main(int argc, char**argv){

	/* Help function */
	
	if(contain_argument("--help", argv) | contain_argument("-h", argv)) print_help();
	if(contain_argument("--version", argv) | contain_argument("-v", argv)) print_version();

	/*ERROR HANDLING*/

	// Verify If there are unknown options
	//verify_unknown_options();

	// Default formatting
	
	Output_formatting output_formatting = display_default_formatting();

	// Options
	int opt;
	// FIFTH option : int *longindex; should store the pointer to the index value of the found option
	while((opt = getopt_long(argc, argv, "c:g:uds:l:o:", long_options, NULL)) != -1){
		case 'c': 
			output_formatting.cols = atoi(optard); 
			break;
		case 'g': 
			output_formatting.groupsize = atoi(optard); 
			break;
		case 'u': 
			output_formatting.uppercase = true; 
			break;
		case 'd': 
			output_formatting.decimal_offset = true; 
			break;
		case 's': 
			output_formatting.seek = atoi(optard); 
			output_formatting.has_seek = true;
			break;
		case 'l': 
			output_formatting.len = atoi(optard); 
			output_formatting.has_len = true;
			break;
		case 'o': 
			output_formatting.display_offset = atoi(optard);
			break;
		case ':': 
			fprintf(stderr, "Error : Missing argument for option %s\n", argv[optind-1]);
			return 1;
			// Missing argument
		case '?': // Unknown option (same as default)
		default:
			fprintf(stderr, "Error: Unknow option %s\nTry '%s --help' for more information.\n", argv[optind - 1], argv[0]);
        		return 1;
	}

	// Max (optind + 2) number of arguments
	if(argc > optind+2){
		fprintf(stderr, "Error: Too many arguments\nTry '%s --help' for more information.\n", argv[0]);
		return 1;
	}

	output_formatting.input = ((argc == optind+1) || (argc == optind+2))? fopen(argv[optind], "r"): stdin;
	if(output_formatting.input == NULL) error_handling(errno);

	output_formatting.output = (argc == optind+2)? fopen(argv[opting+1], "w+"): stdout;
	if((output_formatting.output == NULL)) error_handling(errno);
	
	// Print everything
	
	print_everything(output_formatting);

	if(output_formatting.input != stdin) fclose(output_formatting.input);
	if(output_formatting.output != stdout) fclose(output_formatting.output);

	return EXIT_SUCCESS;
}

/*Functions Implementations*/

// Default formatting

// Verify Unknown Options

void verify_unknown_options(char** argv){

}

Output_formatting display_default_formatting(){

    return (Output_formatting){
        .cols = 16,
        .group_size = 2,
        .uppercase = false,
        .decimal_offset = false,
        .seek = 0,
        .has_seek = false,
        .len = 0,
        .has_len = false,
        .display_offset = 0,
        .input = stdin,
        .output = stdout
    };

}


// Print everything function

void print_everything(Output_formatting output_formatting){

}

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
	exit(1);
}

void print_usage(){
	fprintf(stderr,
        "Usage: %s [infile [outfile]]\n"
        "       %s -h\n",
        PROGRAM_NAME, PROGRAM_NAME);
	exit(1);
}

void print_help(){

    printf(
        "Usage: %s [options] [infile [outfile]]\n"
        "\n"
        "Display a hexadecimal dump of a file.\n"
        "\n"
        "Arguments:\n"
        "  infile              Input file (default: stdin)\n"
        "  outfile             Output file (default: stdout)\n"
        "\n"
	"Options:\n"
	"  -c, --cols COLS          Bytes per line (default: 16)\n"
	"  -g, --groupsize BYTES    Bytes per group (default: 2)\n"
	"  -u, --uppercase          Use uppercase hexadecimal letters\n"
	"  -d, --decimal            Display offsets in decimal\n"
	"  -s, --seek OFFSET        Skip OFFSET bytes before dumping\n"
	"  -l, --len LENGTH         Stop after LENGTH bytes\n"
	"  -o, --offset OFFSET      Add OFFSET to displayed file positions\n"
	"  -h, --help               Display this help message\n"
	"  -v, --version            Display version information\n"
	"\n"
        "Examples:\n"
        "  %s input.bin\n"
        "  %s -c 8 -g 1 input.bin\n"
        "  %s -s 16 -l 64 input.bin output.txt\n"
        "  %s -u -d input.bin\n",
        PROGRAM_NAME,
        PROGRAM_NAME,
        PROGRAM_NAME,
        PROGRAM_NAME,
        PROGRAM_NAME
    );

    exit(0);
}

void print_version(){
	printf("my_xxd %s", VERSION);

	exit(0);
}
