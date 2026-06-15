// src/main.c
#include "../include/bee.h"
#include "../include/lexer.h"
#include "../include/parser.h"

int main(int argc, char *argv[]) {
    if (argc < 2) {
        printf("Usage: %s <filename.bee>\n", argv[0]);
        return 1;
    }

    char *input_filename = argv[1];
    
    FILE *source_file = fopen(input_filename, "r");
    if (!source_file) {
        printf("Error: Could not open source file %s\n", input_filename);
        return 1;
    }

    char *temp_c_file = "temp_output.c";
    FILE *output_file = fopen(temp_c_file, "w");
    if (!output_file) {
        printf("Error: Could not create temporary file\n");
        fclose(source_file);
        return 1;
    }

    printf("--- BEE LANG COMPILATION STARTED 🐝 ---\n");

    parse_program(source_file, output_file);

    fclose(source_file);
    fclose(output_file);

    char compile_command[256];
    sprintf(compile_command, "gcc %s -o helloHive.exe", temp_c_file);
    
    // Komutu Windows sistemine gönderiyoruz
    int result = system(compile_command);
    
    if (result == 0) {
        printf("Success! Your standalone binary 'helloHive.exe' is ready! >u<\n");
        remove(temp_c_file); 
    } else {
        printf("Error: GCC compilation failed. Make sure GCC is installed on your Windows PATH.\n");
    }
    
    return 0;
}