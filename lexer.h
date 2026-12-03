#ifndef LEXER_H
#define LEXER_H

#define MAX_KEYWORDS 20
#define MAX_TOKEN_SIZE 100
//Types of token recognized by the analyser
typedef enum
{
    KEYWORD,
    OPERATOR,
    SPECIAL_CHARACTER,
    CONSTANT,
    IDENTIFIER,
    LITERAL,
    UNKNOWN
} TokenType;
//Structure to hold token data(lexeme text and token type)
typedef struct
{
    char lexeme[MAX_TOKEN_SIZE];
    TokenType type;
}Token;
//Function declarations
void initializeLexer(const char* filename);
Token getNextToken();
void categorizeToken(Token*token);
int isKeyword(const char*str);
int isOperator(const char*str);
int isSpecialCharacter(char ch);
int isIdentifier(const char*str);
const char* getTypeName(TokenType type);
#endif