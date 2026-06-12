#include "P2.h"
#include <stdio.h>
#include <stdlib.h>

void lerEOrganizarBinario(const char* nomeArquivo) {
    FILE *arquivoBin = fopen(nomeArquivo, "rb");
    if (arquivoBin == NULL) {
        printf("Erro ao abrir o arquivo binário para leitura!\n");
        return;
    } //le o arquivo binario que gravamos em P1.c

    // Inicializamos o vetor com 15 posições apontando para vazio, 15, pois há 15 categorias para organizar
    No* tabelaAlimentos[15] = {NULL};
    Alimento alimentoLido;

    // Lemos o arquivo binário bloco por bloco
    while (fread(&alimentoLido, sizeof(Alimento), 1, arquivoBin) == 1) {
        // printf("Lido: %s | Cat lida: %d\n", alimentoLido.descricao, alimentoLido.categoria); apenas para teste, para verificar se os alimentos estão sendo lidos corretamente e se a categoria está sendo convertida corretamente
        int cat = alimentoLido.categoria; //guarda a categoria do alimento lido
        No* novoNo = criarNo(alimentoLido); //cria um nó para possibilitar criar a lista encadeada, passando a struct do alimento lido para o nó

        if (novoNo == NULL) continue; // Segurança extra caso o malloc falhe

        // Lógica de inserção na lista
        if (tabelaAlimentos[cat] == NULL) {
            tabelaAlimentos[cat] = novoNo; //Se a posicao da categoria estiver vazia, o novo nó vira o primeiro da lista encadeada
        } else {
            No* atual = tabelaAlimentos[cat];

            // se nao, caminhamos ate achar um no que aponte para NULL, ou seja, há vaga
            while (atual->proximo != NULL) {
                atual = atual->proximo; 
            }

            // Chegamos no proximo que esta vazio, jogamos o novo no que acabamos de ler para essa posicao
            atual->proximo = novoNo;
        }
    }

    fclose(arquivoBin); // Fechamos o arquivo após a leitura

    //teste para impressao 
    printf("\n--- ALIMENTOS DA CATEGORIA 0 - Cereais e derivados ---\n");
    No* atualImp = tabelaAlimentos[0]; // Apontamos para o início da categoria 0, ou seja, primeiro alimento de cereais e derivados armazenado
    
    if (atualImp == NULL) {
        printf("Nenhum alimento encontrado nesta categoria.\n");
    } else {
        // Caminhamos imprimindo até acabar a lista
        while (atualImp != NULL) {
            printf("- %s (Energia: %.2f, Proteina: %.2f)\n", 
                   atualImp->dados.descricao, 
                   atualImp->dados.energia, 
                   atualImp->dados.proteina);
                   
            atualImp = atualImp->proximo; // Pula para o próximo vagão
        }
    }

    //isso possibilita pegar o arquivo armazenado em disco, no caso, no arquivo binario e joga-lo para memoria, usando o malloc que aloca a quantidade necessaria de memoria para cada no criado e encadeando-as.
}

No* criarNo(Alimento alimentoLido) {
    No* novoNo = (No*)malloc(sizeof(No)); // 1. Alocamos memória para o novo nó
    if (novoNo == NULL) {
        printf("Erro ao alocar memória!\n");
        return NULL;
    }
    novoNo->dados = alimentoLido;
    novoNo->proximo = NULL;
    return novoNo;
}