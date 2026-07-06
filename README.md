# File System Emulator
C file system emulator with some standard UNIX user-level commands (pwd, ls, mkdir, cd, touch). Persists with each run of the program - clear the "iNodeList" file and delete all node files to erase data.
## Run
C99 compatible compiler - I use the GNU Compiler Collection (GCC), so here's how I would run the program:
```
gcc main.c input.c commands.c iNode.c
./a.out fileSystem
```
