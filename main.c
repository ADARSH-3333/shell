#include "shell.h"

int main()
{
    char inputString[MAXCOM], *parsedArgs[MAXLIST];
    char* parsedArgsPiped[MAXLIST];
    int execFlag = 0;
    init_shell();

    while(1)
    {
        printDir();

        if(takeInput(inputString))
            continue;

        execFlag = processString(inputString, parsedArgs, parsedArgsPiped);

 
        if (execFlag==1)
            execArgs(parsedArgs);

        if (execFlag==2)
            execArgspiped(parsedArgs,parsedArgsPiped);
    }
    return 0;
}
