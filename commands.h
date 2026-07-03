#ifndef COMMANDS_H
#define COMMANDS_H

void displayCommands(void);
void printWorkingDirectory(void);
char* getCurrentDirectory(void);
void listContent(void);
void changeDirectory(const char* name);
void create(const char* name, const char flag);
void quit(void);

#endif
