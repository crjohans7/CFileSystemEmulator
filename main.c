#include "input.h"

#include <unistd.h>
#include <stdio.h>

// a.out root

int main(int argc, char* argv[]) {
    if(argc != 2) {
        return 1;
    }
    if(chdir(argv[1]) != 0) {
        printf("%s: Couldn't change into directory, if it even exists\n", argv[1]);
        return 1;
    }
    processInput();
    return 0;
}
