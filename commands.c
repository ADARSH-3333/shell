#include "shell.h"

void execArgs(char** parsed)
{
    pid_t pid = fork();

    if(pid==-1) {
        printf("\nFaild forking child. . .");
        return;
    }else if (pid==0) {
        if(execvp(parsed[0], parsed)<0){
            printf("\nCould not execute command. . . ");
        }
        exit(0);
    }else {
        wait(NULL);
        return;
    }
}

void execArgspiped(char** parsed, char** parsedpipe)
{
    int pipefd[2];
    pid_t p1,p2;

    if(pipe(pipefd)<0){
        printf("\nPipe could not initialized");
        return;
    }
    p1 = fork();
    if(p1<0){
        printf("\nCould not fork");
        return;
    }


    if(p1==0){
        close(pipefd[0]);
        dup2(pipefd[1], STDOUT_FILENO);
        close(pipefd[1]);

        if (execvp(parsed[0], parsed)<0){
            printf("\nCould not execute commad 1. . .");
            exit(0);
        }
    }else {
        
        p2=fork();

        if(p2<0){
            printf("\nCould not fork");
            return;
        }

        if(p2==0){
            close (pipefd[1]);
            dup2(pipefd[0], STDIN_FILENO);
            close(pipefd[0]);
        
            if(execvp(parsedpipe[0], parsedpipe)<0){
                printf("\nCould not execute commad 2. . .");
                exit(0);
            }
        }else{

            wait(NULL);
            wait(NULL);
        }
    }
}


int ownCmdHandler(char** parsed)
{
    int NoOfOwnCmds = 4, i, switchOwnArg = 0;
    char* ListOfOwnCmds[NoOfOwnCmds];
    char* username;

    ListOfOwnCmds[0] = "exit";
    ListOfOwnCmds[1] = "cd";
    ListOfOwnCmds[2] = "help";
    ListOfOwnCmds[3] = "hello";

    for (i=0; i<NoOfOwnCmds; i++) 
    {
        if (strcmp(parsed[0], ListOfOwnCmds[i])==0)
        {
            switchOwnArg = i+1;
            break;
        }
    }

    switch(switchOwnArg)
    {
        case 1:
            printf("\nGoodbye\n");
            exit(0);
        case 2:
            chdir(parsed[1]);
            return 1;
        case 3:
            openHelp();
            return 1;
        case 4:
            username= getenv("USER");
            printf("\nHello %s.\nMind that this is"
                "not a place to play around."
                "\nUse help to know more. . .\n",
                username);
            return 1;
        default:
            break;
    }
    return 0;
}


void openHelp()
{
    puts("\n***WELCOME TO MY SHELL HELP***"
        "\nCopyright @ ADARSH M"
        "\n-use the shell at your own risk. . . . "
        "\nList of cammands supported:"
        "\ncd"
        "\nls"
        "\nexit"
        "\nall other general commands available in UNIX shell"
        "\npipe handling"
        "improper space handling");
    return;
}


