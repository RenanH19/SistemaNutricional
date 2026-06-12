#ifndef P2_H
#define P2_H

#include "P1.h"

typedef struct No {
    Alimento dados; // Struct do alimento definido em P1.h
    struct No* proximo; // Ponteiro para o próximo nó da lista, ou seja, alimento
} No;

void lerOrganizarBinario(const char* nomeArquivo);
No* criarNo(Alimento alimentoLido);

#endif