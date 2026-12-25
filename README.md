# ELF PRACTICE

A hands-on C++ systems programming lab building up to ELF packer in linux. Each project aims at isolating a single concept required to build the ELF packer.

## Projects

### 1. `01-mini-elf-reader/` Mini ELF Reader

- Reads and validates the Elf header (Elf64_Ehdr) and the Section header (Elf64_Shdr)
- the output gives us section information similar to command `readelf -S`

**Build & Run (Linux / WSL2):**
```bash
cd 01-mini-elf-reader
g++ mini_elf_reader.cpp -o mini_elf_reader
./mini_elf_reader ../hellowarudo
```

### 2. `02-string-patcher` ELF Binary Patcher

- Locates `.rodata` in a compiled ELF binary
- Finds the given string in the `.rodata` section and encrypts the string using `0x55` before printing

**Build & Run (Linux / WSL2):**
```bash
cd 02-string-patcher
g++ string_patcher.cpp -o string_patcher
./string_patcher ../hellowarudo hellowarudo_patched
./hellowarudo_patched
```

### 3. `03-mmap-exec` Runtime Decryption and Execution

- Decrypts and executes the raw machine code on linux
- `mmap (PROT_READ | PROT_WRITE)` is used to assign writing permissions to program
- Program then requests a memory page from kernel in order to store the decrypted raw bytes of the code 
- `mprotect (PROT_READ | PROT_EXECUTE)` is used revert writing perms and then give execution perms to finally display the output of the code

**Build & Run (Linux / WSL2):**
```bash
cd 03-mmap-exec
g++ -c -O2 add.cpp -o add.o
objdump -d add.o
g++ mmap_exec.cpp -o mmap_exec
./mmap_exec
```
