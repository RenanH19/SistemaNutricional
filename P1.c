#include "P1.h"
#include <string.h>
#include <ctype.h>

Categoria converterStringParaCategoria(const char* texto) {
    char textoBase[100];
    
    // Fazemos uma cópia segura da string original
    strcpy(textoBase, texto);
    
    // Percorremos a string letra por letra
    for (int i = 0; textoBase[i] != '\0'; i++) {
        textoBase[i] = toupper(textoBase[i]);
    }

    // Agora comparamos a versão em maiúsculo
    if (strcmp(textoBase, "CEREAIS E DERIVADOS") == 0) return CEREAIS_E_DERIVADOS;
    if (strcmp(textoBase, "VERDURAS HORTALICAS E DERIVADOS") == 0) return VERDURAS_HORTALICAS_E_DERIVADOS;
    if (strcmp(textoBase, "FRUTAS E DERIVADOS") == 0) return FRUTAS_E_DERIVADOS;
    if (strcmp(textoBase, "GORDURAS E OLEOS") == 0) return GORDURAS_E_OLEOS;
    if (strcmp(textoBase, "PESCADOS E FRUTOS DO MAR") == 0) return PESCADOS_E_FRUTOS_DO_MAR;
    if (strcmp(textoBase, "CARNES E DERIVADOS") == 0) return CARNES_E_DERIVADOS;
    if (strcmp(textoBase, "LEITE E DERIVADOS") == 0) return LEITE_E_DERIVADOS;
    if (strcmp(textoBase, "BEBIDAS (ALCOOLICAS E NAO ALCOOLICAS)") == 0) return BEBIDAS;
    if (strcmp(textoBase, "OVOS E DERIVADOS") == 0) return OVOS_E_DERIVADOS;
    if (strcmp(textoBase, "PRODUTOS ACUCARADOS") == 0) return PRODUTOS_ACUCARADOS;
    if (strcmp(textoBase, "MISCELANEAS") == 0) return MISCELANEAS;
    if (strcmp(textoBase, "OUTROS ALIMENTOS INDUSTRIALIZADOS") == 0) return OUTROS_INDUSTRIALIZADOS;
    if (strcmp(textoBase, "ALIMENTOS PREPARADOS") == 0) return ALIMENTOS_PREPARADOS;
    if (strcmp(textoBase, "LEGUMINOSAS E DERIVADOS") == 0) return LEGUMINOSAS_E_DERIVADOS;
    if (strcmp(textoBase, "NOZES E SEMENTES") == 0) return NOZES_E_SEMENTES;

    return OUTROS_INDUSTRIALIZADOS;
}

void gravarDadosBinario(const char *dadosLeitura, const char *dadosSaida){
    FILE *arquivoCSV = fopen(dadosLeitura, "r");
    if (arquivoCSV == NULL) {
        printf("Erro ao abrir o CSV!\n");
        return;
    }

    FILE *arquivoBinario = fopen(dadosSaida, "wb");
    if (arquivoBinario == NULL) {
        printf("Erro ao criar o arquivo binário!\n");
        fclose(arquivoCSV); // Boa prática: fecha o que já estava aberto
        return;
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
    return;
}