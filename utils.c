#include "shell.h"


void init_shell()
{
    clear();
    printf("\n\n\n\n****************************************");
    printf("\n\n\n\t****MY SHELL****");
    printf("\n\n\n\n****************************************");
    char* username = getenv("USER");
    printf("\n\n\nUSER is: @%s", username);
    printf("\n");
    sleep(1);
    clear();
}

int takeInput(char* str)
{
    
    char* buf;

    buf = readline("\n>>>");
    if (strlen(buf) !=0) {
        add_history(buf);
        strcpy(str,buf);
        return 0;
    }else {
        return 1;
    }
}

void printDir()
{
    char cwd[1024];
    getcwd(cwd, sizeof(cwd));
    printf("\nDir:%s", cwd);
}

int parsePipe(char* str,char** strpiped)
{
    int i;
    for (i=0; i<2; i++)
    {
        strpiped[i]= strsep(&str, "|");
        if (strpiped[i]==NULL)
            break;
    }

    if(strpiped[1] == NULL)
        return 0;
    else
    {
        return 1;
    }
}


void parseSpace(char* str,char** parsed)
{
    int i;

    for(i=0; i< MAXLIST; i++)
    {
        parsed[i] = strsep(&str, " ");

        if (parsed[i]==0)
            break;
        if (strlen(parsed[i])==0)
            i--;
    }
}


int processString(char* str,char** parsed,char** parsedPipe)
{
    char* strpiped[2];
    int piped = 0;

    piped = parsePipe(str, strpiped);

    if(piped)
    {
        parseSpace(strpiped[0], parsed);
        parseSpace(strpiped[1], parsedPipe);
    }else
    {
        parseSpace(str,parsed);
    }

    if (ownCmdHandler(parsed))
        return 0;
    else 
        return 1 + piped;
}
