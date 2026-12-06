# argc-argv-inspector 

A program that prints all program arguments, with their index and byte length (size).

## Features
- `--reverse` or `-r` - This option print the args in reverse order (No other array needed)
- `--upper` or `-u` - This option print the args in UPPER case. 
- Both options can be used simultaneously

## Build & Usage

```bash
make
./argc-argv-inspector hello world 123 "hello world"
```

### Example Output
```text
=== ARGC / ARGV INSPECTOR ===

argc: 5

[INDEX 0]
Value:       ./argv-inspector
Byte length: 16
Address:     0x7fffffffexxx

[INDEX 1]
Value:       hello
Byte length: 5
Address:     0x7fffffffexxx

[INDEX 2]
Value:       world
Byte length: 5
Address:     0x7fffffffexxx

[INDEX 3]
Value:       123
Byte length: 3
Address:     0x7fffffffexxx

[INDEX 4]
Value:       hello world
Byte length: 11
Address:     0x7fffffffexxx

[INDEX 5]
Value:       NULL (argv[argc])

=== SUMMARY ===
Arguments excluding argv[0]: 4
Total arguments including argv[0]: 5
```

## How It Works

## References & Resources
* [Beej's Guides To C Programming](https://beej.us/guide/bgc/html/split/)
