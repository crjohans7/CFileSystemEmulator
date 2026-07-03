#include "commands.h"
#include "iNode.h"

#include <string.h>
#include <stdbool.h>
#include <stdlib.h>
#include <stdio.h>

bool isFull(void) {
    if(iNodeCount == MAX_INODES) {
        printf("File system is full, can't add another file\n");
        return true;
    }
    return false;
}

// assuming shared parent
bool nameTaken(const char* name, const uint32_t parent) {
    for(size_t i = 0; i < iNodeCount; i++) {
        if(parent == iNodeList[i].parentNode && strcmp(name, iNodeList[i].name) == 0) {
            printf("%s: File exists\n", name);
            return true;
        }
    }
    return false;
}

void displayCommands(void) {
    printf("Commands: pwd | ls | mkdir directory_name | cd directory_name | touch file_name | quit\n");
}

void printWorkingDirectory(void) {
    const char* absolutePath[MAX_INODES];
    size_t i = 0;
    uint32_t curr = currentINode;
    while(curr != 0) {
        absolutePath[i] = iNodeList[curr].name;
        i++;
        curr = iNodeList[curr].parentNode;
    }
    absolutePath[i] = iNodeList[curr].name;
    for(; i > 0; i--) {
        printf("/%s", absolutePath[i]);
    }
    printf("/%s\n", absolutePath[0]);
}

char* getCurrentDirectory(void) {
    return iNodeList[currentINode].name;
}

void listContent(void) {
    for(uint32_t i = currentINode + 1; i < iNodeCount; i++) {
        if(iNodeList[i].parentNode == currentINode) {
            printf("%s\n", iNodeList[i].name);
        }
    }
}

void changeDirectory(const char* name) {
    if(strcmp(name, ".") == 0) {
        return;
    }
    if(strcmp(name, "..") == 0) {
        currentINode = iNodeList[currentINode].parentNode;
        return;
    }
    for(uint32_t i = currentINode + 1; i < iNodeCount; i++) {
        if(iNodeList[i].parentNode == currentINode && strcmp(name, iNodeList[i].name) == 0) {
            if(iNodeList[i].type == 'f') {
                printf("cd: %s: Not a directory\n", name);
                return;
            }
            currentINode = i;
            return;
        }
    }
    printf("cd: %s: No such file or directory\n", name);
}

void create(const char* name, const char flag) {
    // necessary for names that are different that will be the same after truncation (max node name length)
    char buffer[MAX_NODE_NAME_LENGTH];
    strncpy(buffer, name, MAX_NODE_NAME_LENGTH - 1);
    buffer[MAX_NODE_NAME_LENGTH - 1] = '\0';
    if(isFull() || nameTaken(buffer, currentINode)) {
        return;
    }
    struct iNode new = {.node = iNodeCount, .parentNode = currentINode, .type = flag};
    strcpy(new.name, buffer);
    iNodeList[iNodeCount] = new;
    iNodeCount++;
    writeINodeFile(&new);
    appendtoParentINode(&new);
}

void quit(void) {
    saveINodeList("iNodeList");
    exit(EXIT_SUCCESS);
}
