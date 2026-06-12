#include "P1.h"
#include <string.h>
#include <ctype.h>
#include <stdio.h>
#include <stdlib.h> // Necessário para a função atof()

Categoria converterStringParaCategoria(const char* texto) {
    char textoBase[100];
    Categoria resultado = OUTROS_INDUSTRIALIZADOS; 
    
    strcpy(textoBase, texto);
    
    for (int i = 0; textoBase[i] != '\0'; i++) {
        textoBase[i] = toupper(textoBase[i]);
    }

    if (strcmp(textoBase, "CEREAIS E DERIVADOS") == 0) resultado = CEREAIS_E_DERIVADOS;
    else if (strcmp(textoBase, "VERDURAS HORTALICAS E DERIVADOS") == 0) resultado = VERDURAS_HORTALICAS_E_DERIVADOS;
    else if (strcmp(textoBase, "FRUTAS E DERIVADOS") == 0) resultado = FRUTAS_E_DERIVADOS;
    else if (strcmp(textoBase, "GORDURAS E OLEOS") == 0) resultado = GORDURAS_E_OLEOS;
    else if (strcmp(textoBase, "PESCADOS E FRUTOS DO MAR") == 0) resultado = PESCADOS_E_FRUTOS_DO_MAR;
    else if (strcmp(textoBase, "CARNES E DERIVADOS") == 0) resultado = CARNES_E_DERIVADOS;
    else if (strcmp(textoBase, "LEITE E DERIVADOS") == 0) resultado = LEITE_E_DERIVADOS;
    else if (strcmp(textoBase, "BEBIDAS (ALCOOLICAS E NAO ALCOOLICAS)") == 0) resultado = BEBIDAS;
    else if (strcmp(textoBase, "OVOS E DERIVADOS") == 0) resultado = OVOS_E_DERIVADOS;
    else if (strcmp(textoBase, "PRODUTOS ACUCARADOS") == 0) resultado = PRODUTOS_ACUCARADOS;
    else if (strcmp(textoBase, "MISCELANEAS") == 0) resultado = MISCELANEAS;
    else if (strcmp(textoBase, "OUTROS ALIMENTOS INDUSTRIALIZADOS") == 0) resultado = OUTROS_INDUSTRIALIZADOS;
    else if (strcmp(textoBase, "ALIMENTOS PREPARADOS") == 0) resultado = ALIMENTOS_PREPARADOS;
    else if (strcmp(textoBase, "LEGUMINOSAS E DERIVADOS") == 0) resultado = LEGUMINOSAS_E_DERIVADOS;
    else if (strcmp(textoBase, "NOZES E SEMENTES") == 0) resultado = NOZES_E_SEMENTES;

    return resultado; 
}

void gravarDadosBinario(const char *dadosLeitura, const char *dadosSaida) {
    FILE *arquivoCSV = fopen(dadosLeitura, "r");
    FILE *arquivoBinario = NULL;
    Alimento alimento; 
    char linha[512];

    if (arquivoCSV == NULL) {
        printf("Erro ao abrir o CSV!\n");
    } else {
        arquivoBinario = fopen(dadosSaida, "wb");
        
        if (arquivoBinario == NULL) {
            printf("Erro ao criar o arquivo binário!\n");
            fclose(arquivoCSV); 
        } else {
            // Ignora o cabeçalho
            fgets(linha, sizeof(linha), arquivoCSV);
            
            while (fgets(linha, sizeof(linha), arquivoCSV) != NULL) {
                char categoriaTemp[100];
                char stringEnergia[50];
                char stringProteina[50];
                
                // 1. Limpeza pesada: remove aspas (") e retornos de carro (\r) do Windows
                int j = 0;
                for (int i = 0; linha[i] != '\0'; i++) {
                    if (linha[i] != '"' && linha[i] != '\r') {
                        linha[j++] = linha[i];
                    }
                }
                linha[j] = '\0';
                
                // 2. Lê tudo como texto (usando %[^;]) para não quebrar a leitura
                int lidos = sscanf(linha, "%d;%[^;];%[^;];%[^;];%[^\n]", 
                                   &alimento.numero, 
                                   alimento.descricao, 
                                   stringEnergia, 
                                   stringProteina, 
                                   categoriaTemp);
                
                // Só processa se encontrou as 5 colunas
                if(lidos == 5) {
                    // 3. Troca vírgula por ponto nas strings de energia e proteína
                    for(int i = 0; stringEnergia[i] != '\0'; i++) {
                        if(stringEnergia[i] == ',') stringEnergia[i] = '.';
                    }
                    for(int i = 0; stringProteina[i] != '\0'; i++) {
                        if(stringProteina[i] == ',') stringProteina[i] = '.';
                    }
                    
                    // 4. Converte os textos corrigidos para float
                    // Valores como "NA" e "Tr" falham na conversão e viram 0.0 (seguro para o P2)
                    alimento.energia = atof(stringEnergia);
                    alimento.proteina = atof(stringProteina);
                    
                    alimento.categoria = converterStringParaCategoria(categoriaTemp);
                    
                    fwrite(&alimento, sizeof(Alimento), 1, arquivoBinario);
                }
            }

            fclose(arquivoCSV);
            fclose(arquivoBinario);
        }
    }
}