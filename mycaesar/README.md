# mycaesar

This program allows the user to apply the `caesar` encryption to data provided through a file or `stdin`.

## Features

* **Custom shift:** Encrypt text using any integer shift value via CLI arguments (including `13` for standard ROT13).
* **Built-in decryption:** Reverse any cipher using the `--decode` flag to apply the inverse shift (`26 - n`).
* **Case and symbol Preservation:** Wraps both uppercase and lowercase letters while maintaining numbers, spaces, and punctuation unchanged.
* **Flexible input:** Read directly from a file path or from standard input (`stdin`).

## Build
Requires `gcc` (or `clang`), `git`, `make`:

```console
git clone https://github.com/0bsrc/system-programming-projects.git
cd mycaesar
make
```

## Usage

```bash
mycaesar [OPTIONS] <shift> [file]
```
*This order is just suggested. You can put the options in any order that pleases you*

### Arguments

| Argument | Description |
| :--- | :--- |
| `<shift>` | Number of positions to shift letters (e.g., `13` for ROT13) |
| `[file]` | Path to the input file (reads from `stdin` if omitted or `-`) |

### Options

| Short | Long | Description |
| :--- | :--- | :--- |
| `-d` | `--decode` | Decrypt text by applying the inverse shift (`26 - shift`) |
| `-h` | `--help` | Display the help message and exit |
| `-v` | `--version` | Display the version message and exit |

## Testing
