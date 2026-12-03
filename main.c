#include <stdio.h>
#include "lexer.h"
int main(int argc , char *argv[])
{
    //check command line arguments count
    if (argc < 2)
    {
        printf("Usage: ./a.out test.txt\n");
        return 1;
    }
//Initialize lexe with input file name
    initializeLexer(argv[1]);
    printf("Open : %s : Success\n" , argv[1]);
    printf("Parsing : %s : Started\n\n" , argv[1]);

    Token token;
    //Loop through all token until end of file
    while(1)
    {
        token = getNextToken();
        if(token.lexeme[0] == '\0')
        break;
        //Output formatted token category and lexeme
        printf("%-12s : %s\n" , getTypeName(token.type), token.lexeme);
    }
    //Completion log
    printf("\nParsing : %s : Done\n" , argv[1]);
    return 0;
}