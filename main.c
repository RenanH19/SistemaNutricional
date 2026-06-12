#include <stdio.h>
#include <stdlib.h>
#include "P1.h"

int main() {
    FILE *arquivoCSV = fopen("dados.csv", "r");
    if (arquivoCSV == NULL) {
        printf("Erro ao abrir o CSV!\n");
        return 1;
    }

    FILE *arquivoBinario = fopen("dados.bin", "wb");
    if (arquivoBinario == NULL) {
        printf("Erro ao criar o arquivo binário!\n");
        fclose(arquivoCSV); // Boa prática: fecha o que já estava aberto
        return 1;
    }

    // Lógica de leitura e gravação virá aqui

    fclose(arquivoCSV);
    fclose(arquivoBinario);
    return 0;
}