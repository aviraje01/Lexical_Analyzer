#include <stdio.h>
#include <string.h>
#include <ctype.h>
#include <stdlib.h>
#include "lexer.h"

static const char *keywords[MAX_KEYWORDS] = {
    "int", "float", "return", "if", "else", "while", "for", "do",
    "break", "continue", "char", "double", "void", "switch",
    "case", "default", "const", "static", "sizeof", "struct"};

static const char *operators[] = {
    "+", "-", "*", "/", "%", "=", "!", "<", ">", "|", "&",
    "==", "!=", "<=", ">=", "++", "--", "+=", "-=", "*=", "/=",
    "%=", "&&", "||", "<<", ">>"};

#define MAX_OPERATORS (sizeof(operators) / sizeof(operators[0]))

static const char *specialCharacters = ",;{}()[]";

FILE *fp;

void initializeLexer(const char *filename)
{
    fp = fopen(filename, "r");

    if (fp == NULL)
    {
        perror("Error");
    }
}

Token getNextToken()
{
    Token token;
    int ch;
    int i = 0;

    token.lexeme[0] = '\0';
    token.type = UNKNOWN;

    if (fp == NULL)
    {
        token.type = END_OF_FILE;
        return token;
    }

    ch = fgetc(fp);

    while (ch != EOF && isspace(ch))
    {
        ch = fgetc(fp);
    }

    if (ch == EOF)
    {
        fclose(fp);
        fp = NULL;
        token.type = END_OF_FILE;
        return token;
    }

    if (ch == '#')
    {
        while ((ch = fgetc(fp)) != EOF)
        {
            if (ch == '\n')
            {
                break;
            }
        }

        return getNextToken();
    }

    if (isalpha(ch) || ch == '_')
    {
        while (isalnum(ch) || ch == '_')
        {
            if (i < MAX_TOKEN_SIZE - 1)
            {
                token.lexeme[i++] = ch;
            }

            ch = fgetc(fp);
        }

        token.lexeme[i] = '\0';

        if (ch != EOF)
        {
            ungetc(ch, fp);
        }

        categorizeToken(&token);
        return token;
    }

    if (isdigit(ch))
    {
        while (isdigit(ch))
        {
            if (i < MAX_TOKEN_SIZE - 1)
            {
                token.lexeme[i++] = ch;
            }

            ch = fgetc(fp);
        }

        if (ch == '.')
        {
            if (i < MAX_TOKEN_SIZE - 1)
            {
                token.lexeme[i++] = ch;
            }

            ch = fgetc(fp);

            while (isdigit(ch))
            {
                if (i < MAX_TOKEN_SIZE - 1)
                {
                    token.lexeme[i++] = ch;
                }

                ch = fgetc(fp);
            }
        }

        token.lexeme[i] = '\0';

        if (ch != EOF)
        {
            ungetc(ch, fp);
        }

        categorizeToken(&token);
        return token;
    }

    if (ch == '"' || ch == '\'')
    {
        int quote = ch;
        int escaped = 0;

        token.lexeme[i++] = ch;

        while ((ch = fgetc(fp)) != EOF)
        {
            if (i < MAX_TOKEN_SIZE - 1)
            {
                token.lexeme[i++] = ch;
            }

            if (ch == quote && !escaped)
            {
                break;
            }

            if (ch == '\\' && !escaped)
            {
                escaped = 1;
            }
            else
            {
                escaped = 0;
            }
        }

        token.lexeme[i] = '\0';
        categorizeToken(&token);
        return token;
    }

    token.lexeme[i++] = ch;
    token.lexeme[i] = '\0';

    if (strchr("+-*/%=!<>&|", ch) != NULL)
    {
        int next = fgetc(fp);

        if (next != EOF)
        {
            token.lexeme[i] = next;
            token.lexeme[i + 1] = '\0';

            if (isOperator(token.lexeme))
            {
                i++;
            }
            else
            {
                ungetc(next, fp);
                token.lexeme[i] = '\0';
            }
        }
    }

    categorizeToken(&token);
    return token;
}

void categorizeToken(Token *token)
{
    if (isKeyword(token->lexeme))
    {
        token->type = KEYWORD;
    }
    else if (isOperator(token->lexeme))
    {
        token->type = OPERATOR;
    }
    else if (isSpecialCharacter(token->lexeme[0]))
    {
        token->type = SPECIAL_CHARACTER;
    }
    else if (isConstant(token->lexeme))
    {
        token->type = CONSTANT;
    }
    else if (isIdentifier(token->lexeme))
    {
        token->type = IDENTIFIER;
    }
    else
    {
        token->type = UNKNOWN;
    }
}

int isKeyword(const char *str)
{
    int i;

    for (i = 0; i < MAX_KEYWORDS; i++)
    {
        if (strcmp(str, keywords[i]) == 0)
        {
            return 1;
        }
    }

    return 0;
}

int isOperator(const char *str)
{
    int i;

    for (i = 0; i < MAX_OPERATORS; i++)
    {
        if (strcmp(str, operators[i]) == 0)
        {
            return 1;
        }
    }

    return 0;
}

int isSpecialCharacter(char ch)
{
    return ch != '\0' && strchr(specialCharacters, ch) != NULL;
}

int isConstant(const char *str)
{
    char *end;

    if (str[0] == '"' || str[0] == '\'')
    {
        int len = strlen(str);

        return len >= 2 && str[len - 1] == str[0];
    }

    if (str[0] == '\0')
    {
        return 0;
    }

    strtod(str, &end);

    return end != str && *end == '\0';
}

int isIdentifier(const char *str)
{
    int i;

    if (str[0] == '\0')
    {
        return 0;
    }

    if (!isalpha((unsigned char)str[0]) && str[0] != '_')
    {
        return 0;
    }

    for (i = 1; str[i] != '\0'; i++)
    {
        if (!isalnum((unsigned char)str[i]) && str[i] != '_')
        {
            return 0;
        }
    }

    return 1;
}