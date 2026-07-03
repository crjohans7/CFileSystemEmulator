#include "input.h"
#include "commands.h"
#include "iNode.h"

#include <string.h>
#include <stdio.h>

void processInput(void) {
    loadINodeList("iNodeList");
    displayCommands();
    while(1) {
        char buffer[51];
        printf("User:%s user$ ", getCurrentDirectory());
        fgets(buffer, sizeof(buffer), stdin);
        char* command = strtok(buffer, " ");
        char* arg = strtok(NULL, " ");
        command[strcspn(command, "\n")] = '\0';
        if(arg) {
            arg[strcspn(arg, "\n")] = '\0';
        }
        switch(command[0]) {
            case 'c':
                if(strcmp(command, "cd") == 0) {
                    if(arg) {
                        changeDirectory(arg);
                    } else {
                        printf("usage: cd directory_name\n");
                    }
                } else {
                    printf("%s: command not found\n", command);
                }
                break;
            case 'l':
                if(strcmp(command, "ls") == 0) {
                    listContent();
                } else {
                    printf("%s: command not found\n", command);
                }
                break;
            case 'm':
                if(strcmp(command, "mkdir") == 0) {
                    if(arg) {
                        create(arg, 'd');
                    } else {
                        printf("usage: mkdir directory_name\n");
                    }
                } else {
                    printf("%s: command not found\n", command);
                }
                break;
            case 'p':
                if(strcmp(command, "pwd") == 0) {
                    printWorkingDirectory();
                } else {
                    printf("%s: command not found\n", command);
                }
                break;
            case 'q':
                if(strcmp(command, "quit") == 0) {
                    quit();
                } else {
                    printf("%s: command not found\n", command);
                }
                break;
            case 't':
                if(strcmp(command, "touch") == 0) {
                    if(arg) {
                        create(arg, 'f');
                    } else {
                        printf("usage: touch file_name\n");
                    }
                } else {
                    printf("%s: command not found\n", command);
                }
                break;
        }
    }
}
