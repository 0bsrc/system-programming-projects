# myxxd

This program is a xxd linux tool clone. It's meant to take data from stdin directly or from a file and then return it to stdout or to a file.

## Features Supported

- Output formatting:

    [x] Hexadecimal dump\
    [x] ASCII representation\
    [x] Configurable bytes per line (-c)\
    [x] Configurable byte grouping (-g)\
    [x] Uppercase hexadecimal output (-u)\
    [x] Decimal offsets (-d)
  
- Input & output:
    
    [x] Read from stdin\
    [x] Write to stdout\
    [x] Read from an input file\
    [x] Write to an output file\
    [x] Binary file reading

## Build
Requires `gcc` (or `clang`) and `make`:

```console
git clone https://github.com/0bsrc/system-programming-projects.git
cd myxxd
make
```
*Note: For testing you need to have `xxd` on your system, because the outputs from `myxxd` are compared with those from the original xxd*

# Usage

```console
./myxxd [OPTIONS] [infile [outfile]]
```
*Note: You can actually put the options in any position.*

**List Of Options**
| Short | Long | Argument | Description | Default |
| :--- | :--- | :--- | :--- | :--- |
| `-c` | `--cols` | `COLS` | Bytes per line | `16` |
| `-g` | `--groupsize` | `BYTES` | Bytes per group | `2` |
| `-u` | `--uppercase` | — | Use uppercase hexadecimal letters | lowercase |
| `-d` | `--decimal` | — | Display offsets in decimal | hexadecimal |
| `-s` | `--seek` | `OFFSET` | Skip `OFFSET` bytes before dumping | `0` |
| `-l` | `--len` | `LENGTH` | Stop after `LENGTH` bytes | EOF |
| `-o` | `--offset` | `OFFSET` | Add `OFFSET` to displayed file positions | `0` |
| `-h` | `--help` | — | Display this help message | — |
| `-v` | `--version` | — | Display version information | — |

## Testing

Inside `tests` folder you can find three files:
- `generate_tests.sh` -> generate test files
- `execute_tests.sh` -> test them
  `myxx` program outputs will be compared with `xxd` outputs. If everything is okay you will get a success message.
  There are different files for testing so the testing process might take long.
- `DELETE_tests.sh` -> to delete all of the tests files
