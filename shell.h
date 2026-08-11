#ifndef SHELL_H
#define SHELL_H

#include<stdio.h>
#include<string.h>
#include<stdlib.h>
#include<unistd.h>
#include<sys/types.h>
#include<sys/wait.h>
#include<readline/readline.h>
#include<readline/history.h>

#define MAXCOM 1000
#define MAXLIST 100

#define clear() printf("\033[H\033[J")

void init_shell();
int takeInput(char* str);
void printDir();
void parseSpace(char* str, char** parsed);
int parsePipe(char* str, char** parsed);
int processString(char* str, char** parsed, char** parsePipe);


void execArgs(char** parsed);
void execArgspiped(char** parsed, char** parsedpipe);

int ownCmdHandler(char** parsed);
void openHelp(void);

#endif
