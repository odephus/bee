// src/parser.c
#include "../include/bee.h"
#include "../include/lexer.h"

void parse_program(FILE *source_file, FILE *output_file) {
    fprintf(output_file, "#include <stdio.h>\n");
    fprintf(output_file, "#include <stdbool.h>\n");
    fprintf(output_file, "#include <stdlib.h>\n\n");

    Token token;
    bool is_in_print_statement = false;

    do {
        token = get_next_token(source_file);

        switch (token.type) {
            case TOKEN_MAIN:
                fprintf(output_file, "int main() {\n");
                break;
                
            case TOKEN_RETURN:
                fprintf(output_file, "    system(\"pause\");\n");
                fprintf(output_file, "    return 0;\n}\n");
                break;
                
            case TOKEN_INT:
                fprintf(output_file, "    int ");
                break;
                
            case TOKEN_FLOAT:
                fprintf(output_file, "    float ");
                break;
                
            case TOKEN_STRING:
                fprintf(output_file, "    char* ");
                break;
                
            case TOKEN_BOOL:
                fprintf(output_file, "    bool ");
                break;
                
            case TOKEN_ASSIGN:
                fprintf(output_file, " = ");
                break;

            case TOKEN_IF:
                fprintf(output_file, "    if ");
                break;

            case TOKEN_ELSE_IF:
                fprintf(output_file, "    else if ");
                break;

            case TOKEN_ELSE:
                fprintf(output_file, "    else ");
                break;

            case TOKEN_BRACE_OPEN:
                fprintf(output_file, " {\n");
                break;

            case TOKEN_BRACE_CLOSE:
                fprintf(output_file, "    }\n");
                break;

            case TOKEN_WHILE:
                fprintf(output_file, "    while ");
                break;

            case TOKEN_FOR:
                fprintf(output_file, "    for ");
                break;

            case TOKEN_BREAK:
                fprintf(output_file, "    break;\n");
                break;

            case TOKEN_PRINTF:
                // Sadece yazdırma komutu başladığında bayrağı kaldırıyoruz
                is_in_print_statement = true;
                fprintf(output_file, "    printf(\"%%s\\n\", ");
                break;

            case TOKEN_IDENTIFIER:
            case TOKEN_NUMBER:
                fprintf(output_file, "%s", token.value);
                break;

            case TOKEN_TEXT:
                fprintf(output_file, "\"%s\"", token.value);
                break;
                
            case TOKEN_SEMICOLON:
                // Yazdırma komutundaysak parantezi kapat, normal satırdaysak sadece ; koy
                if (is_in_print_statement) {
                    fprintf(output_file, ");\n");
                    is_in_print_statement = false;
                } else {
                    fprintf(output_file, ";\n");
                }
                break;

            case TOKEN_EOF:
                break;

            default:
                fprintf(output_file, " %s ", token.value);
                break;
        }

        if (token.type != TOKEN_EOF) {
            free(token.value);
        }

    } while (token.type != TOKEN_EOF);

    free(token.value);
}