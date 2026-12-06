# argc-argv-inspector 

A program that prints all program arguments, with their index and byte length (size).

## Features
- `--reverse` or `-r` - This option allows to print them in reverse order (No other array needed)
- `--upper` or `-u` - This option allows to print the args in UPPER case. 
- Both options can be used simultaneously

## Build & Usage

```bash
make
./argv-inspector hello world 123 "hello world"
```

### Example Output
```text
=== ARGC / ARGV INSPECTOR ===

argc: 5

argv[0]: ./argv-inspector
argv[1]: hello
argv[2]: world
argv[3]: 123
argv[4]: hello world

=== ARGUMENT SUMMARY ===

Program name: ./argv-inspector
Arguments received: 4
Total arguments (including argv[0]): 5
```

## How It Works

## References & Resources
* [Beej's Guides To C Programming](https://beej.us/guide/bgc/html/split/)
