// src/parser.c
#include "../include/bee.h"
#include "../include/lexer.h"

void parse_program(FILE *source_file, FILE *output_file) {
    /* ==========================================================
       CRITICAL ZONE: STANDART KÜTÜPHANELER
       Aga burası kritik! C'nin temel giriş/çıkış, boolean ve 
       system("pause") komutunun çalışması için gereken standart
       kütüphaneleri (.h) hedef koda otomatik olarak enjekte ediyoruz.
       Böylece o sinir bozucu sarı GCC uyarısı tamamen yok oluyor.
       ========================================================== */
    fprintf(output_file, "#include <stdio.h>\n");
    fprintf(output_file, "#include <stdbool.h>\n");
    fprintf(output_file, "#include <stdlib.h>\n\n");

    Token token;

    // Dosyanın sonuna (EOF) gelene kadar her bir arı kelimesini tek tek inceliyoruz
    do {
        token = get_next_token(source_file);

        switch (token.type) {
            case TOKEN_MAIN:
                // buzzzz görünce C'deki main fonksiyonunu açıyoruz
                fprintf(output_file, "int main() {\n");
                break;
                
            case TOKEN_RETURN:
                /* ==========================================================
                   CRITICAL ZONE: GİZLİ PAUSE VE KAPANIŞ
                   Aga burası çok kritik! Konsolun pat diye kapanmasını 
                   engellemek için return 0'dan hemen önce Windows'un gizli 
                   pause komutunu (system("pause")) C koduna enjekte ediyoruz.
                   ========================================================== */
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
                // baaz operatörü doğrudan '=' işaretine denk geliyor
                fprintf(output_file, " = ");
                break;
                

            /* ==========================================================
               CRITICAL ZONE: KOŞUL BLOKLARI VE PARANTEZ YÖNETİMİ
               Aga burası çok kritik! C'de if/else yapılarından sonra 
               parantez açıp kapamak gerekir. Biz arı dilinde 'bz' ve 'zb' 
               kullandığımız için bunları doğrudan '{' ve '}' sembollerine
               çeviriyoruz. Boşluklara dikkat etmezsek C kodu spagetti olur!
               ========================================================== */
            case TOKEN_IF:
                // bzz -> if anlamına gelir. Yanına bir boşluk atıyoruz ki 
                // arkasından gelecek olan parantezli koşul yapışık durmasın.
                fprintf(output_file, "    if ");
                break;

            case TOKEN_ELSE_IF:
                // bzzz -> else if anlamına gelir.
                fprintf(output_file, "    else if ");
                break;

            case TOKEN_ELSE:
                // zbbb -> else anlamına gelir.
                fprintf(output_file, "    else ");
                break;

            case TOKEN_BRACE_OPEN:
                // bz -> C dilindeki küme parantezi açılışı '{'
                // Başına ve sonuna boşluk/yeni satır koyarak kod düzenini koruyoruz.
                fprintf(output_file, " {\n");
                break;

            case TOKEN_BRACE_CLOSE:
                // zb -> C dilindeki küme parantezi kapanışı '}'
                fprintf(output_file, "    }\n");
                break;


            /* ==========================================================
               CRITICAL ZONE: DÖNGÜ BLOKLARI
               Aga burası da kritik! Arıların kovanda tekrar tekrar dönebilmesi
               için while (vozz) ve for (voz) yapılarını buraya çakıyoruz.
               ========================================================== */
            case TOKEN_WHILE:
                // vozz -> while anlamına gelir
                fprintf(output_file, "    while ");
                break;

            case TOKEN_FOR:
                // voz -> for anlamına gelir
                fprintf(output_file, "    for ");
                break;

            case TOKEN_BREAK:
                // zov -> break anlamına gelir (döngüden aniden kaçış)
                fprintf(output_file, "    break;\n");
                break;


            case TOKEN_IDENTIFIER:
                // Değişken isimlerini (honey vb.) olduğu gibi yazıyoruz
                fprintf(output_file, "%s", token.value);
                break;
                
            case TOKEN_NUMBER:
                // Sayıları (10, 20 vb.) olduğu gibi yazıyoruz
                fprintf(output_file, "%s", token.value);
                break;
                
            case TOKEN_SEMICOLON:
                // Her arı iğnesinde (;) C kodunda da satırı bitirip aşağı iniyoruz
                fprintf(output_file, ";\n");
                break;
                
            case TOKEN_PRINTF:
                fprintf(output_file, "    printf");
                break;
                
            case TOKEN_TEXT:
                // Metin ifadelerini çift tırnağa sarıp printf'in içine gömüyoruz
                // Örn: buzz "Naber" -> printf("Naber")
                fprintf(output_file, "(\"%s\")", token.value);
                break;

            case TOKEN_EOF:
                // Dosya bitti, kovanı terk edebiliriz
                break;

            default:
                // Henüz case eklemediğimiz bir şey gelirse patlamayalım diye
                // gelen kelimeyi ham haliyle araya sıkıştırıyoruz
                fprintf(output_file, " %s ", token.value);
                break;
        }

        // Bellek sızıntısı (Memory Leak) olmasın diye her token sonrası
        // heap üzerindeki string alanı temizliyoruz aga, C'nin gözü yaşlıdır.
        if (token.type != TOKEN_EOF) {
            free(token.value);
        }

    } while (token.type != TOKEN_EOF);

    free(token.value);
}