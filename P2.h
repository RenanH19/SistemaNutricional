#ifndef P2_H
#define P2_H
#include "P1.h"

typedef struct NoAlimento {
    Alimento dados;
    struct NoAlimento *proximo;
} NoAlimento;

typedef struct NoArvore {
    float chave;
    NoAlimento *alimento;
    struct NoArvore *esquerda;
    struct NoArvore *direita;
} NoArvore;

typedef struct NoCategoria {
    Categoria categoria;
    NoAlimento *listaAlimentos;
    NoArvore *arvoreEnergia;
    NoArvore *arvoreProteina;
    struct NoCategoria *proximo;
} NoCategoria;

NoCategoria *buscarCategoria(NoCategoria *inicio, Categoria categoria);

void inserirCategoriaOrdenada(NoCategoria **inicio, Categoria categoria);

void inserirAlimentoOrdenado(NoCategoria **categorias, Alimento alimento);

void carregarDados(NoCategoria **categorias);

void listarCategorias(NoCategoria *categorias);

char *nomeCategoria(Categoria categoria);

void inserirArvoreEnergia(NoArvore **raiz, NoAlimento *alimento);

void inserirArvoreProteina(NoArvore **raiz, NoAlimento *alimento);

void listarEnergiaDecrescente(NoArvore *raiz);

void listarProteinaDecrescente(NoArvore *raiz);
    
void buscarFaixaEnergia(NoArvore *raiz, float minimo, float maximo);

void buscarFaixaProteina(NoArvore *raiz, float minimo, float maximo);

void removerCategoria(NoCategoria **categorias, Categoria categoria);

void removerAlimento(NoCategoria *categoria, char descricao[]);

void salvarBinario(NoCategoria *categorias);

void liberarArvore(NoArvore *raiz);

void liberarListaAlimentos(NoAlimento *lista);

void liberarCategorias(NoCategoria *categorias);

void listarAlimentosCategoria(NoCategoria *categoria);

Categoria escolherCategoria();

#endif