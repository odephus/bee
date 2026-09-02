// src/main.c
#include "../include/bee.h"
#include "../include/lexer.h"
#include "../include/parser.h"

int main(int argc, char *argv[]) {
    if (argc < 2) {
        printf("Usage: %s <filename.bee> [-o <output.exe>]\n", argv[0]);
        return 1;
    }

    char *input_filename = argv[1];
    char output_exe[256];

    // -o bayrağı ile özel isim girilmiş mi kontrol et
    if (argc >= 4 && strcmp(argv[2], "-o") == 0) {
        strcpy(output_exe, argv[3]);
    } else {
        // Girdi dosya adından .exe ismi üret (örn: ./examples/kevs.bee -> kevs.exe)
        char *base_name = strrchr(input_filename, '/');
        if (!base_name) base_name = strrchr(input_filename, '\\');
        base_name = (base_name) ? base_name + 1 : input_filename;

        strcpy(output_exe, base_name);
        char *dot = strrchr(output_exe, '.');
        if (dot) *dot = '\0';
        strcat(output_exe, ".exe");
    }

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

    char compile_command[512];
    sprintf(compile_command, "gcc %s -o %s", temp_c_file, output_exe);
    
    int result = system(compile_command);
    
    if (result == 0) {
        printf("Success! Standalone binary '%s' is ready! >u<\n", output_exe);
        remove(temp_c_file);
    } else {
        printf("Error: GCC compilation failed.\n");
    }
    
    return 0;
}