#include <stdio.h>
#include "lexer.h"

int main(int argc, char *argv[])
{
    if (argc < 2)
    {
        printf("\nUsage: ./a.out filename.c\n\n");
        return 1;
    }

    initializeLexer(argv[1]);

    Token token;
    char *typeName;

    printf("\n");
    printf("========================================\n");
    printf("             LEXICAL ANALYZER\n");
    printf("========================================\n");
    printf("   %-15s |      %-13s\n", "TOKEN TYPE", "LEXEME");
    printf("----------------------------------------\n");

    while ((token = getNextToken()).type != END_OF_FILE)
    {
        switch (token.type)
        {
        case KEYWORD:
            typeName = "Keyword";
            break;

        case IDENTIFIER:
            typeName = "Identifier";
            break;

        case OPERATOR:
        case SPECIAL_CHARACTER:
            typeName = "Operator";
            break;

        case CONSTANT:
            typeName = "Literal";
            break;

        default:
            typeName = "Unknown";
            break;
        }

        printf("   %-15s |      %-13s\n", typeName, token.lexeme);
    }
    printf("========================================\n\n");

    return 0;
}