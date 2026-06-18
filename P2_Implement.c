#include "P2.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

/* * Retorna o ponteiro de texto estático contendo o nome legível 
 * de uma determinada categoria com base no índice numérico do enum.
 */
char *nomeCategoria(Categoria categoria)
{
    static char *nomes[] =
    {
        "CEREAIS E DERIVADOS",
        "VERDURAS HORTALICAS E DERIVADOS",
        "FRUTAS E DERIVADOS",
        "GORDURAS E OLEOS",
        "PESCADOS E FRUTOS DO MAR",
        "CARNES E DERIVADOS",
        "LEITE E DERIVADOS",
        "BEBIDAS",
        "OVOS E DERIVADOS",
        "PRODUTOS ACUCARADOS",
        "MISCELANEAS",
        "OUTROS INDUSTRIALIZADOS",
        "ALIMENTOS PREPARADOS",
        "LEGUMINOSAS E DERIVADOS",
        "NOZES E SEMENTES"
    };

    return nomes[categoria];
}

/* * Varre a lista encadeada principal de categorias procurando por um enum correspondente.
 * Retorna o endereço do nó encontrado ou NULL caso não exista. (Apenas 1 return).
 */
NoCategoria *buscarCategoria(NoCategoria *inicio, Categoria categoria)
{
    NoCategoria *aux = inicio;
    NoCategoria *resultado = NULL;

    // O laço roda enquanto houver nós e o resultado ainda não tiver sido localizado
    while(aux != NULL && resultado == NULL)
    {
        if(aux->categoria == categoria)
        {
            resultado = aux; // Captura a referência do nó encontrado
        }
        aux = aux->proximo;
    }

    return resultado; // Retorno unificado
}

/* * Realiza a inserção de uma nova categoria na lista de categorias de forma ordenada alfabeticamente.
 * Garante que duplicatas não sejam inseridas e evita saídas prematuras.
 */
void inserirCategoriaOrdenada(NoCategoria **inicio, Categoria categoria)
{
    // Ação executada apenas se a categoria ainda não constar na lista encadeada
    if(buscarCategoria(*inicio, categoria) == NULL)
    {
        NoCategoria *novo = malloc(sizeof(NoCategoria));

        // Inicializa apropriadamente todos os membros do novo nó alocado
        novo->categoria = categoria;
        novo->listaAlimentos = NULL;
        novo->arvoreEnergia = NULL;
        novo->arvoreProteina = NULL;
        novo->proximo = NULL;

        // Caso 1: A lista encadeada principal está completamente vazia
        if(*inicio == NULL)
        {
            *inicio = novo;
        }
        // Caso 2: O novo nó deve vir antes do atual primeiro elemento da lista
        else if(strcmp(nomeCategoria(categoria), nomeCategoria((*inicio)->categoria)) < 0)
        {
            novo->proximo = *inicio;
            *inicio = novo;
        }
        // Caso 3: Inserção no meio ou na cauda da lista encadeada
        else
        {
            NoCategoria *atual = *inicio;

            // Varre procurando o ponto exato onde a ordenação alfabética se mantém estável
            while(atual->proximo != NULL &&
                  strcmp(nomeCategoria(categoria), nomeCategoria(atual->proximo->categoria)) > 0)
            {
                atual = atual->proximo;
            }

            novo->proximo = atual->proximo;
            atual->proximo = novo;
        }
    }
}

/* * Insere um alimento na sublista da sua categoria respeitando estritamente a ordem alfabética da descrição.
 * Uma vez inserido com sucesso na lista encadeada, o nó é indexado nas duas árvores binárias associadas.
 */
void inserirAlimentoOrdenado(NoCategoria **categorias, Alimento alimento)
{
    NoCategoria *categoria = buscarCategoria(*categorias, alimento.categoria);

    // O procedimento só avança se a categoria mapeada de fato existir na estrutura
    if(categoria != NULL)
    {
        NoAlimento *novo = malloc(sizeof(NoAlimento));
        novo->dados = alimento;
        novo->proximo = NULL;

        // Caso 1: A sublista de alimentos associada a esta categoria específica está vazia
        if(categoria->listaAlimentos == NULL)
        {
            categoria->listaAlimentos = novo;
        }
        // Caso 2: O elemento alfabeticamente precede o atual primeiro colocado da sublista
        else if(strcmp(alimento.descricao, categoria->listaAlimentos->dados.descricao) < 0)
        {
            novo->proximo = categoria->listaAlimentos;
            categoria->listaAlimentos = novo;
        }
        // Caso 3: Localização de inserção intermediária ou final na sublista
        else
        {
            NoAlimento *atual = categoria->listaAlimentos;

            // Percorre a estrutura encadeada comparando as strings de descrição dos alimentos
            while(atual->proximo != NULL &&
                  strcmp(alimento.descricao, atual->proximo->dados.descricao) > 0)
            {
                atual = atual->proximo;
            }

            novo->proximo = atual->proximo;
            atual->proximo = novo;
        }

        // Executa a indexação do ponteiro do novo alimento nas árvores binárias de busca correspondentes
        inserirArvoreEnergia(&categoria->arvoreEnergia, novo);
        inserirArvoreProteina(&categoria->arvoreProteina, novo);
    }
}

/* * Efetua a carga de todos os alimentos contidos no arquivo binário 'dados.bin',
 * montando as categorias e sublistas dinamicamente na memória RAM.
 */
void carregarDados(NoCategoria **categorias)
{
    FILE *arquivo = fopen("dados.bin", "rb");

    if(arquivo == NULL)
    {
        printf("Erro ao abrir dados.bin\n");
    }
    else
    {
        Alimento alimento;

        // Lê bloco por bloco do tamanho da struct Alimento até atingir o fim do arquivo binário
        while(fread(&alimento, sizeof(Alimento), 1, arquivo) == 1)
        {
            inserirCategoriaOrdenada(categorias, alimento.categoria);
            inserirAlimentoOrdenado(categorias, alimento);
        }

        fclose(arquivo);
    }
}

/* * Imprime sequencialmente no console todas as categorias presentes na memória.
 */
void listarCategorias(NoCategoria *categorias)
{
    NoCategoria *aux = categorias;
    while(aux != NULL)
    {
        printf("%s\n", nomeCategoria(aux->categoria));
        aux = aux->proximo;
    }
}

/* * Insere recursivamente um ponteiro de nó de alimento dentro da árvore binária 
 * utilizando o valor de energia térmica (Kcal) como chave de indexação.
 */
void inserirArvoreEnergia(NoArvore **raiz, NoAlimento *alimento)
{
    if(*raiz == NULL)
    {
        *raiz = malloc(sizeof(NoArvore));
        (*raiz)->chave = alimento->dados.energia;
        (*raiz)->alimento = alimento;
        (*raiz)->esquerda = NULL;
        (*raiz)->direita = NULL;
    }
    else if(alimento->dados.energia < (*raiz)->chave)
    {
        inserirArvoreEnergia(&(*raiz)->esquerda, alimento);
    }
    else
    {
        inserirArvoreEnergia(&(*raiz)->direita, alimento);
    }
}

/* * Insere recursivamente um ponteiro de nó de alimento dentro da árvore binária 
 * utilizando o valor de proteínas (g) como chave de indexação.
 */
void inserirArvoreProteina(NoArvore **raiz, NoAlimento *alimento)
{
    if(*raiz == NULL)
    {
        *raiz = malloc(sizeof(NoArvore));
        (*raiz)->chave = alimento->dados.proteina;
        (*raiz)->alimento = alimento;
        (*raiz)->esquerda = NULL;
        (*raiz)->direita = NULL;
    }
    else if(alimento->dados.proteina < (*raiz)->chave)
    {
        inserirArvoreProteina(&(*raiz)->esquerda, alimento);
    }
    else
    {
        inserirArvoreProteina(&(*raiz)->direita, alimento);
    }
}

/* * Percorre de forma decrescente (In-Order adaptado: Direita -> Raiz -> Esquerda)
 * a árvore binária de energia, exibindo os maiores valores primeiro.
 */
void listarEnergiaDecrescente(NoArvore *raiz)
{
    if(raiz != NULL)
    {
        listarEnergiaDecrescente(raiz->direita);

        printf("%s - %.2f kcal\n", 
               raiz->alimento->dados.descricao, 
               raiz->chave);

        listarEnergiaDecrescente(raiz->esquerda);
    }
}

/* * Percorre de forma decrescente (In-Order adaptado: Direita -> Raiz -> Esquerda)
 * a árvore binária de proteínas, exibindo os maiores valores primeiro.
 */
void listarProteinaDecrescente(NoArvore *raiz)
{
    if(raiz != NULL)
    {
        listarProteinaDecrescente(raiz->direita);

        printf("%s - %.2f g\n", 
               raiz->alimento->dados.descricao, 
               raiz->chave);

        listarProteinaDecrescente(raiz->esquerda);
    }
}

/* * Interface simplificada via prompt para captura da opção de categoria desejada pelo usuário.
 */
Categoria escolherCategoria()
{
    int opcao;

    printf("\n===== CATEGORIAS =====\n");
    printf("0 - CEREAIS E DERIVADOS\n");
    printf("1 - VERDURAS HORTALICAS E DERIVADOS\n");
    printf("2 - FRUTAS E DERIVADOS\n");
    printf("3 - GORDURAS E OLEOS\n");
    printf("4 - PESCADOS E FRUTOS DO MAR\n");
    printf("5 - CARNES E DERIVADOS\n");
    printf("6 - LEITE E DERIVADOS\n");
    printf("7 - BEBIDAS\n");
    printf("8 - OVOS E DERIVADOS\n");
    printf("9 - PRODUTOS ACUCARADOS\n");
    printf("10 - MISCELANEAS\n");
    printf("11 - OUTROS INDUSTRIALIZADOS\n");
    printf("12 - ALIMENTOS PREPARADOS\n");
    printf("13 - LEGUMINOSAS E DERIVADOS\n");
    printf("14 - NOZES E SEMENTES\n");

    printf("\nEscolha: ");
    scanf("%d", &opcao);

    return (Categoria)opcao; // Único return da função
}

/* * Percorre linearmente a lista encadeada clássica imprimindo todos os alimentos
 * vinculados à categoria informada.
 */
void listarAlimentosCategoria(NoCategoria *categoria)
{
    if(categoria == NULL)
    {
        printf("Categoria nao encontrada.\n");
    }
    else
    {
        NoAlimento *atual = categoria->listaAlimentos;

        while(atual != NULL)
        {
            printf("%d - %s | %.2f kcal | %.2f g\n",
                   atual->dados.numero,
                   atual->dados.descricao,
                   atual->dados.energia,
                   atual->dados.proteina);

            atual = atual->proximo;
        }
    }
}

/* * Realiza a varredura seletiva e eficiente na árvore de energia com base em limites de corte (Min e Max).
 */
void buscarFaixaEnergia(NoArvore *raiz, float minimo, float maximo)
{
    if(raiz != NULL)
    {
        // Se a chave atual for maior que o mínimo, ramos esquerdos podem conter chaves válidas
        if(raiz->chave > minimo)
        {
            buscarFaixaEnergia(raiz->esquerda, minimo, maximo);
        }

        // Verifica se o nó atual enquadra-se estritamente dentro da faixa solicitada
        if(raiz->chave >= minimo && raiz->chave <= maximo)
        {
            printf("%s - %.2f kcal\n", 
                   raiz->alimento->dados.descricao, 
                   raiz->chave);
        }

        // Se a chave atual for menor que o máximo, ramos direitos podem conter chaves válidas
        if(raiz->chave < maximo)
        {
            buscarFaixaEnergia(raiz->direita, minimo, maximo);
        }
    }
}

/* * Realiza a varredura seletiva e eficiente na árvore de proteínas com base em limites de corte (Min e Max).
 */
void buscarFaixaProteina(NoArvore *raiz, float minimo, float maximo)
{
    if(raiz != NULL)
    {
        if(raiz->chave > minimo)
        {
            buscarFaixaProteina(raiz->esquerda, minimo, maximo);
        }

        if(raiz->chave >= minimo && raiz->chave <= maximo)
        {
            printf("%s - %.2f g\n", 
                   raiz->alimento->dados.descricao, 
                   raiz->chave);
        }

        if(raiz->chave < maximo)
        {
            buscarFaixaProteina(raiz->direita, minimo, maximo);
        }
    }
}

/* * Desaloca recursivamente toda a memória heap ocupada pelos nós de uma árvore binária de indexação.
 */
void liberarArvore(NoArvore *raiz)
{
    if(raiz != NULL)
    {
        liberarArvore(raiz->esquerda);
        liberarArvore(raiz->direita);
        free(raiz); // Libera o nó da árvore (sem afetar a lista encadeada principal)
    }
}

/* * Desaloca sequencialmente a memória de todos os nós de alimentos de uma lista encadeada simples.
 */
void liberarListaAlimentos(NoAlimento *lista) 
{
    NoAlimento *aux;
    while(lista != NULL) 
    {
        aux = lista;
        lista = lista->proximo;
        free(aux);
    }
}

/* * Remove completamente uma categoria da lista encadeada principal, eliminando também
 * em cascata sua lista encadeada de alimentos interna e ambas as árvores binárias de busca.
 */
void removerCategoria(NoCategoria **categorias, Categoria categoria)
{
    NoCategoria *atual = *categorias;
    NoCategoria *anterior = NULL;

    // Localiza o nó alvo na lista guardando o ponteiro para o elemento anterior
    while(atual != NULL && atual->categoria != categoria)
    {
        anterior = atual;
        atual = atual->proximo;
    }

    if(atual == NULL)
    {
        printf("Categoria nao encontrada.\n");
    }
    else
    {
        // Desvincula o nó selecionado da lista principal
        if(anterior == NULL)
        {
            *categorias = atual->proximo; // Remoção na cabeça
        }
        else
        {
            anterior->proximo = atual->proximo; // Remoção no meio ou fim
        }

        // Libera toda memória dinâmica alocada de forma segura nas subestruturas
        liberarArvore(atual->arvoreEnergia);
        liberarArvore(atual->arvoreProteina);
        liberarListaAlimentos(atual->listaAlimentos);

        free(atual); // Desaloca o nó da categoria em si

        printf("Categoria removida.\n");
    }
}

/* * Localiza um alimento pelo seu campo de descrição na lista encadeada e o apaga.
 * Conforme exigido no trabalho, as árvores binárias da categoria são limpas e reconstruídas do zero.
 */
void removerAlimento(NoCategoria *categoria, char descricao[])
{
    NoAlimento *atual = categoria->listaAlimentos;
    NoAlimento *anterior = NULL;

    // Varre a sublista encadeada de alimentos procurando correspondência exata de descrição
    while(atual != NULL && strcmp(atual->dados.descricao, descricao) != 0)
    {
        anterior = atual;
        atual = atual->proximo;
    }

    if(atual == NULL)
    {
        printf("Alimento nao encontrado.\n");
    }
    else
    {
        // Ajusta os ponteiros do encadeamento para remover o nó selecionado
        if(anterior == NULL)
        {
            categoria->listaAlimentos = atual->proximo;
        }
        else
        {
            anterior->proximo = atual->proximo;
        }

        free(atual); // Libera o nó desalocado da memória heap

        // Destrói as árvores binárias antigas indexadas com o elemento removido
        liberarArvore(categoria->arvoreEnergia);
        liberarArvore(categoria->arvoreProteina);

        // Reseta os ponteiros de controle das raízes
        categoria->arvoreEnergia = NULL;
        categoria->arvoreProteina = NULL;

        // Reconstrói as duas árvores de indexação varrendo os elementos restantes da sublista
        NoAlimento *aux = categoria->listaAlimentos;
        while(aux != NULL)
        {
            inserirArvoreEnergia(&categoria->arvoreEnergia, aux);
            inserirArvoreProteina(&categoria->arvoreProteina, aux);
            aux = aux->proximo;
        }

        printf("Alimento removido.\n");
    }
}

/* * Abre o arquivo binário em modo de escrita total, sobrescrevendo dados antigos, 
 * salvando as alterações feitas durante a execução caso haja remoções.
 */
void salvarBinario(NoCategoria *categorias)
{
    FILE *arquivo = fopen("dados.bin", "wb");

    if(arquivo == NULL)
    {
        printf("Erro ao salvar.\n");
    }
    else
    {
        NoCategoria *catAtual = categorias;

        // Varre a árvore/lista principal de categorias
        while(catAtual != NULL)
        {
            NoAlimento *alimento = catAtual->listaAlimentos;

            // Varre recursivamente os alimentos internos de cada categoria gravando seus blocos de bytes
            while(alimento != NULL)
            {
                fwrite(&alimento->dados, sizeof(Alimento), 1, arquivo);
                alimento = alimento->proximo;
            }

            catAtual = catAtual->proximo;
        }

        fclose(arquivo);
    }
}

/* * Limpa completamente toda a memória heap ocupada pelo programa no encerramento da aplicação.
 */
void liberarCategorias(NoCategoria *categorias)
{
    NoCategoria *aux;
    NoCategoria *atual = categorias;

    while(atual != NULL)
    {
        aux = atual;
        atual = atual->proximo;

        // Limpeza em profundidade de todas as subestruturas dinâmicas associadas
        liberarArvore(aux->arvoreEnergia);
        liberarArvore(aux->arvoreProteina);
        liberarListaAlimentos(aux->listaAlimentos);

        free(aux); // Libera o nó descritor da categoria
    }
}
