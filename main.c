#include <stdio.h>
#include <stdlib.h>
#include "P1.c"

int main() {
    FILE *arquivoCSV = fopen("alimentos.csv", "r");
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

    Alimento alimento; // Declaramos a nossa variável do tipo struct antes do laço
    char linha[256];

    while (fgets(linha, sizeof(linha), arquivoCSV) != NULL) {
        char categoriaTemp[50];
        
        // 1. Pegamos cada linha do CSV e formatamos ela em variaveis para preencher nossa struct
        sscanf(linha, "%d;%[^;];%f;%f;%[^\n]", &alimento.numero, alimento.descricao, &alimento.energia, &alimento.proteina, categoriaTemp);
        
        // 2. Pegamos a funcao que esta em P1.c para converter a string da categoria para enum
        alimento.categoria = converterStringParaCategoria(categoriaTemp);
        
        // 3. Gravamos a struct inteira no arquivo binário
        fwrite(&alimento, sizeof(Alimento), 1, arquivoBinario);
    }

    fclose(arquivoCSV);
    fclose(arquivoBinario);
    return 0;
}