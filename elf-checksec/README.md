# elf-checksec

**What it does**:

## Features / Checks Supported
* **RELRO** (Partial vs. Full via `PT_GNU_RELRO` and `DT_BIND_NOW`)
* **Stack Canary** (`__stack_chk_fail` symbol lookup)
* **NX (No-Execute)** (`PT_GNU_STACK` segment permissions)
* **PIE** (`ET_DYN` header type + dynamic segment checks)

## Build & Usage

### Example Output
```text
File: /bin/ls
  RELRO:        Full RELRO
  Stack Canary: Canary found
  NX:           NX enabled
  PIE:          PIE enabled
```

## How It Works
**Briefly explain your implementation approach:**

## References & Resources
* [The 101 of ELF files on Linux: Understanding and Analysis](https://linux-audit.com/elf-binaries-on-linux-understanding-and-analysis/) - For getting the big picture
* [Stanford CS107e: ELF file format](https://cs107e.github.io/assignments/assign4/elf)
* [JHU CSF Assignment 4: Analyzing ELF files](https://jhucsf.github.io/fall2021/assign/assign04.html)
* [Identify security properties on Linux using checksec](https://opensource.com/article/21/6/linux-checksec)
* `man 5 elf` - [online-copy-here](https://man7.org/linux/man-pages/man5/elf.5.html)
* [glibc elf.h](https://sourceware.org/git/?p=glibc.git;a=blob;f=elf/elf.h)
  OR: see `/usr/include/elf.h` directly
