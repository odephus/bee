#include "../include/bee.h"

TokenType keyword_to_token_type(const char *str) {
    if (strcmp(str, "buzzz") == 0) return TOKEN_MAIN;
    if (strcmp(str, "buuzz") == 0) return TOKEN_RETURN;
    if (strcmp(str, "buzz") == 0)  return TOKEN_PRINTF;
    if (strcmp(str, "bezz") == 0)  return TOKEN_SCANF;
    if (strcmp(str, "bazz") == 0)  return TOKEN_INT;
    if (strcmp(str, "bazzz") == 0) return TOKEN_FLOAT;
    if (strcmp(str, "bbazz") == 0) return TOKEN_STRING;
    if (strcmp(str, "bozz") == 0)  return TOKEN_BOOL;
    if (strcmp(str, "baaz") == 0)  return TOKEN_ASSIGN;
    if (strcmp(str, "bzz") == 0)   return TOKEN_IF;
    if (strcmp(str, "bzzz") == 0)  return TOKEN_ELSE_IF;
    if (strcmp(str, "zbbb") == 0)  return TOKEN_ELSE;
    if (strcmp(str, "vozz") == 0)  return TOKEN_WHILE;
    if (strcmp(str, "voz") == 0)   return TOKEN_FOR;
    if (strcmp(str, "zov") == 0)   return TOKEN_BREAK;
    if (strcmp(str, "bz") == 0)    return TOKEN_BRACE_OPEN;
    if (strcmp(str, "zb") == 0)    return TOKEN_BRACE_CLOSE;
    
    return TOKEN_IDENTIFIER;
}

Token get_next_token(FILE *file) {
    Token token;
    token.value = (char *)malloc(256 * sizeof(char));
    int index = 0;
    char ch;

    while ((ch = fgetc(file)) != EOF) {
        if (ch == ' ' || ch == '\t' || ch == '\n' || ch == '\r') {
            if (index > 0) break;
            continue;
        }

        // 2. Arı İğnesi (Semicolon) Yakalama
        if (ch == ';') {
            if (index == 0) {
                token.type = TOKEN_SEMICOLON;
                token.value[0] = ';';
                token.value[1] = '\0';
                return token;
            } else {
                ungetc(ch, file);
                break;
            }
        }

        /* ==========================================================
           CRITICAL ZONE: STRING METİN YAKALAMA (BOŞLUK KRİZİ ÇÖZÜMÜ)
           Aga burası en kritik yer! Eğer çift tırnak görürsek, fonksiyon 
           aşağıdaki diğer kodlara hiç bulaşmadan, kapanış tırnağına kadar 
           olan tüm boşluklu metni tek parça halinde okur, TOKEN_TEXT olarak 
           paketler ve ANINDA return eder. Böylece spagetti parantezlerden kurtuluruz.
           ========================================================== */
        if (ch == '"') {
            if (index > 0) {
                ungetc(ch, file);
                break;
            }
            
            while ((ch = fgetc(file)) != '"' && ch != EOF) {
                token.value[index++] = ch;
            }
            token.value[index] = '\0';
            token.type = TOKEN_TEXT;
            return token; // AGA DİREKT KAÇTIK! Aşağıdaki kodlar bu token'ı bozamaz artık.
        }

        token.value[index++] = ch;
    }

    if (ch == EOF && index == 0) {
        token.type = TOKEN_EOF;
        strcpy(token.value, "EOF");
        return token;
    }

    token.value[index] = '\0';
    
    if (token.value[0] >= '0' && token.value[0] <= '9') {
        token.type = TOKEN_NUMBER;
    } else {
        token.type = keyword_to_token_type(token.value);
    }

    return token;
}