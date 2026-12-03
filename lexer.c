#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include "lexer.h"

// Defined C language keywords
static const char* keywords[MAX_KEYWORDS] =
{
    "int", "float", "return", "if",
    "else", "while", "for", "do", "break",
    "continue", "char", "double", "void", "switch",
    "case", "default", "const", "static",
    "sizeof", "struct"
};

// Operator and special character lists
static const char* operators = "+-*/%=!<>|&";
static const char* specialCharacters = ",;{}()[]";

// File handle and validation tracking variables
static FILE *filePtr = NULL;
static int braceCount = 0;     // Tracks { } balance (Validation 6)
static int parenCount = 0;     // Tracks ( ) balance (Validation 7)
static int bracketOpen = 0;    // Tracks [ ] on the same line (Validation 8)

// Opens the input C source file
void initializeLexer(const char* filename)
{
    filePtr = fopen(filename, "r");
    if (!filePtr)
    {
        printf("Error: Could not open file %s\n", filename);
        exit(1);
    }
}

// Converts enum token type to string for Emertxe output format
const char* getTypeName(TokenType type)
{
    switch(type) 
    {
        case KEYWORD: return "Keyword";
        case OPERATOR: return "Operator";
        case SPECIAL_CHARACTER: return "Special_Character";
        case CONSTANT: return "Literal";
        case IDENTIFIER: return "Identifier";
        case LITERAL: return "Literal";
        default: return "Unknown";
    }
}

// Check if token matches a C keyword
int isKeyword(const char* str)
{
    for (int i = 0; i < MAX_KEYWORDS; i++)
    {
        if (keywords[i] && strcmp(str, keywords[i]) == 0) return 1;
    }
    return 0;
}

// Check if single character is an operator
int isOperator(const char* str)
{
    if (strlen(str) == 1 && strchr(operators, str[0])) return 1;
    return 0;
}

// Check if character is a delimiter/bracket
int isSpecialCharacter(char ch)
{
    return (strchr(specialCharacters, ch) != NULL);
}

// Check valid variable identifier naming rules
int isIdentifier(const char* str)
{
    if (!isalpha(str[0]) && str[0] != '_')
    return 0;
    for (int i = 1; str[i] != '\0'; i++)
    {
        if (!isalnum(str[i]) && str[i] != '_')
        return 0;
    }
    return 1;
}

// Validates numeric constants (Binary, Octal, Hexadecimal, Decimal)
int isConstant(const char* str)
{
    int len = strlen(str);
    if (len == 0) return 0;

    // Validation 2: Binary number validation (e.g., 0b1010)
    if (len > 2 && str[0] == '0' && (str[1] == 'b' || str[1] == 'B'))
    {
        for (int i = 2; i < len; i++)
        {
            if (str[i] != '0' && str[i] != '1')
            {
                printf("\nError: Invalid Binary Number: %s\n", str);
                return 0;
            }
        }
        return 1;
    }

    // Validation 4: Hexadecimal number validation (e.g., 0x1A3F)
    if (len > 2 && str[0] == '0' && (str[1] == 'x' || str[1] == 'X'))
    {
        for (int i = 2; i < len; i++)
        {
            if (!isxdigit(str[i]))
            {
                printf("\nError: Invalid Hexadecimal Number: %s\n", str);
                return 0;
            }
        }
        return 1;
    }

    // Validation 3: Octal number validation (e.g., 0755)
    if (len > 1 && str[0] == '0')
    {
        for (int i = 1; i < len; i++) {
            if (str[i] < '0' || str[i] > '7')
            {
                printf("\nError: Invalid Octal Number: %s\n", str);
                return 0;
            }
        }
        return 1;
    }

    // Validation 5: Decimal number check
    for (int i = 0; i < len; i++)
    {
        if (!isdigit(str[i])) return 0;
    }
    return 1;
}

// Categorizes the token type and handles invalid identifiers
void categorizeToken(Token* token)
{
    if (isKeyword(token->lexeme))
    {
        token->type = KEYWORD;
    }
    else if (isOperator(token->lexeme))
    {
        token->type = OPERATOR;
    }
    else if (strlen(token->lexeme) == 1 && isSpecialCharacter(token->lexeme[0]))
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
        // Validation 1: Variable should not start with a number (e.g., 2age)
        if (isdigit(token->lexeme[0]))
        {
            int hasAlpha = 0;
            for (int i = 0; token->lexeme[i] != '\0'; i++)
            {
                if (isalpha(token->lexeme[i])) hasAlpha = 1;
            }
            if (hasAlpha)
            {
                printf("\nError: Variable cannot start with a number: %s\n", token->lexeme);
            }
        }
        token->type = UNKNOWN;
    }
}

// Reads character-by-character from file to return next token
Token getNextToken()
{
    Token token = {"", UNKNOWN};
    int ch;

    while ((ch = fgetc(filePtr)) != EOF)
    {
        // Check newline for unclosed square brackets
        if (ch == '\n')
        {
            // Validation 8: Square brackets should open and close on same line
            if (bracketOpen)
            {
                printf("\nError: Square brackets '[' not closed on the same line\n");
                bracketOpen = 0;
            }
            continue;
        }

        // Skip whitespace
        if (isspace(ch)) continue;

        // Validation 6, 7, 8: Count opening and closing brackets/braces
        if (ch == '{') braceCount++;
        if (ch == '}') braceCount--;
        if (ch == '(') parenCount++;
        if (ch == ')') parenCount--;
        if (ch == '[') bracketOpen = 1;
        if (ch == ']') bracketOpen = 0;

        // Parse String Literals (e.g., "Hello World\n")
        if (ch == '"')
        {
            int idx = 0;
            token.lexeme[idx++] = ch;
            while ((ch = fgetc(filePtr)) != EOF && ch != '"')
            {
                if (ch == '\\')
                {
                    token.lexeme[idx++] = ch;
                    ch = fgetc(filePtr);
                }
                if (idx < MAX_TOKEN_SIZE - 2) token.lexeme[idx++] = ch;
            }
            if (ch == '"') token.lexeme[idx++] = '"';
            token.lexeme[idx] = '\0';
            token.type = LITERAL;
            return token;
        }

        // Parse single character operators/delimiters
        if (isSpecialCharacter(ch) || strchr(operators, ch))
        {
            token.lexeme[0] = ch;
            token.lexeme[1] = '\0';
            categorizeToken(&token);
            return token;
        }

        // Parse full word or number tokens
        int idx = 0;
        token.lexeme[idx++] = ch;
        while ((ch = fgetc(filePtr)) != EOF && !isspace(ch) && !isSpecialCharacter(ch) && !strchr(operators, ch) && ch != '"')
        {
            if (idx < MAX_TOKEN_SIZE - 1)
            {
                token.lexeme[idx++] = ch;
            }
        }
        token.lexeme[idx] = '\0';
        if (ch != EOF) ungetc(ch, filePtr);

        categorizeToken(&token);
        return token;
    }

    // Validation 6 & 7: Check unmatched closing braces/parentheses at EOF
    if (braceCount != 0) printf("\nError: Curly braces { } not properly closed\n");
    if (parenCount != 0) printf("\nError: Parentheses ( ) not properly closed\n");

    return token;
}