#ifndef BEE_H
#define BEE_H

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdbool.h>

// Token Types for Bee Lang Syntax
typedef enum {
    TOKEN_MAIN,         // buzzzz -> int main() {
    TOKEN_RETURN,       // buuzz  -> return 0; }
    TOKEN_PRINTF,       // buzz   -> printf
    TOKEN_SCANF,        // bezz   -> scanf
    TOKEN_INT,          // bazz   -> int
    TOKEN_FLOAT,        // bazzz  -> float
    TOKEN_STRING,       // bbazz  -> char*
    TOKEN_BOOL,         // bozz   -> bool
    TOKEN_ASSIGN,       // baaz   -> =
    TOKEN_IF,           // bzz    -> if
    TOKEN_ELSE_IF,      // bzzz   -> else if
    TOKEN_ELSE,         // zbbb   -> else
    TOKEN_WHILE,        // vozz   -> while
    TOKEN_FOR,          // voz    -> for
    TOKEN_BREAK,        // zov    -> break
    TOKEN_BRACE_OPEN,   // bz     -> {
    TOKEN_BRACE_CLOSE,  // zb     -> }
    TOKEN_SEMICOLON,    // ;
    TOKEN_IDENTIFIER,   // Variable / Function names (e.g., honey)
    TOKEN_NUMBER,       // Numbers (e.g., 42, 3.14)
    TOKEN_TEXT,         // String literals (e.g., "Honey amount: \n")
    TOKEN_EOF           // End of File
} TokenType;

typedef struct {
    TokenType type;
    char *value;
} Token;

#endif 