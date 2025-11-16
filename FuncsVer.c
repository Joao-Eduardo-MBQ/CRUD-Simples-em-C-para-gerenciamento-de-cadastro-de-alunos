#include "FuncsVer.h"
#include <ctype.h>
#include <stdbool.h>
#include <string.h>

// Apenas letras
bool verificar_char(const char *str) {
    if (str[0] == '\0') return false; // string vazia

    for (int i = 0; str[i] != '\0'; i++) {
        if (!isalpha((unsigned char)str[i]) && str[i] != ' ') {
            return false;
        }
    }
    return true;
}

// Inteiro válido
bool verificar_int(const char *str) {
    if (str[0] == '\0') return false;

    for (int i = 0; str[i] != '\0'; i++) {
        if (!isdigit((unsigned char)str[i])) {
            return false;
        }
    }
    return true;
}

// Float válido (aceita um ponto ou vírgula)
bool verificar_float(const char *str) {
    int ponto = 0;

    if (str[0] == '\0') return false;

    for (int i = 0; str[i] != '\0'; i++) {
        if (str[i] == '.' || str[i] == ',') {
            ponto++;
            if (ponto > 1) return false; // mais de um ponto -> erro
        }
        else if (!isdigit((unsigned char)str[i])) {
            return false;
        }
    }

    return true;
}