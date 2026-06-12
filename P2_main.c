#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "P2.h"
/* * Função Principal do P2 contendo o menu interativo em loop controlado.
 */
int main()
{
    NoCategoria *categorias = NULL;

    // Inicializa a carga dos dados a partir do arquivo persistido localmente
    carregarDados(&categorias);

    int opcao = 0;

    // Laço estruturado de execução contínua até o usuário digitar a opção de saída
    while(opcao != 9)
    {
        printf("\n===== MENU =====\n");
        printf("1 - Categorias\n");
        printf("2 - Alimentos da categoria\n");
        printf("3 - Energia decrescente\n");
        printf("4 - Proteina decrescente\n");
        printf("5 - Energia entre valores\n");
        printf("6 - Proteina entre valores\n");
        printf("7 - Remover categoria\n");
        printf("8 - Remover alimento\n");
        printf("9 - Sair\n");

        printf("Opcao: ");
        scanf("%d", &opcao);

        switch(opcao)
        {
            case 1:
                printf("\n===== CATEGORIAS =====\n");
                listarCategorias(categorias);
                break;
            case 2:
                {
                    Categoria categoriaEscolhida = escolherCategoria();
                    NoCategoria *categoria = buscarCategoria(categorias, categoriaEscolhida);

                    printf("\n===== %s =====\n", nomeCategoria(categoriaEscolhida));
                    listarAlimentosCategoria(categoria);
                    break;
                }
            case 3:
                {
                    Categoria categoriaEscolhida = escolherCategoria();
                    NoCategoria *categoria = buscarCategoria(categorias, categoriaEscolhida);

                    if(categoria == NULL)
                    {
                        printf("Categoria nao encontrada.\n");
                    }
                    else
                    {
                        printf("\n===== ENERGIA DECRESCENTE - %s =====\n", nomeCategoria(categoriaEscolhida));
                        listarEnergiaDecrescente(categoria->arvoreEnergia);
                    }
                    break;
                }
            case 4:
                {
                    Categoria categoriaEscolhida = escolherCategoria();
                    NoCategoria *categoria = buscarCategoria(categorias, categoriaEscolhida);

                    if(categoria == NULL)
                    {
                        printf("Categoria nao encontrada.\n");
                    }
                    else
                    {
                        printf("\n===== PROTEINA DECRESCENTE - %s =====\n", nomeCategoria(categoriaEscolhida));
                        listarProteinaDecrescente(categoria->arvoreProteina);
                    }
                    break;
                }
            case 5:
                {
                    Categoria categoriaEscolhida = escolherCategoria();
                    NoCategoria *categoria = buscarCategoria(categorias, categoriaEscolhida);

                    if(categoria == NULL)
                    {
                        printf("Categoria nao encontrada.\n");
                    }
                    else
                    {
                        float minimo;
                        float maximo;

                        printf("Energia minima: ");
                        scanf("%f", &minimo);

                        printf("Energia maxima: ");
                        scanf("%f", &maximo);

                        printf("\n===== ALIMENTOS ENTRE %.2f E %.2f KCAL =====\n", minimo, maximo);
                        buscarFaixaEnergia(categoria->arvoreEnergia, minimo, maximo);
                    }
                    break;
                }
            case 6:
                {
                    Categoria categoriaEscolhida = escolherCategoria();
                    NoCategoria *categoria = buscarCategoria(categorias, categoriaEscolhida);

                    if(categoria == NULL)
                    {
                        printf("Categoria nao encontrada.\n");
                    }
                    else
                    {
                        float minimo;
                        float maximo;

                        printf("Proteina minima: ");
                        scanf("%f", &minimo);

                        printf("Proteina maxima: ");
                        scanf("%f", &maximo);

                        printf("\n===== ALIMENTOS ENTRE %.2f E %.2f g =====\n", minimo, maximo);
                        buscarFaixaProteina(categoria->arvoreProteina, minimo, maximo);
                    }
                    break;
                }
            case 7:
                {
                    Categoria categoriaEscolhida = escolherCategoria();
                    removerCategoria(&categorias, categoriaEscolhida);
                    break;
                }
            case 8:
                {
                    Categoria categoriaEscolhida = escolherCategoria();
                    NoCategoria *categoria = buscarCategoria(categorias, categoriaEscolhida);

                    if(categoria != NULL)
                    {
                        char descricao[100];
                        getchar(); // Limpa o caractere de nova linha (\n) pendente no buffer do teclado

                        printf("Descricao: ");
                        fgets(descricao, sizeof(descricao), stdin);
                        descricao[strcspn(descricao, "\n")] = '\0'; // Remove o \n capturado pelo fgets

                        removerAlimento(categoria, descricao);
                    }
                    break;
                }
            case 9:
                {
                    // Salva as alterações de volta no arquivo e limpa a memória antes de encerrar
                    salvarBinario(categorias);
                    liberarCategorias(categorias);
                    printf("Programa encerrado.\n");
                    break;
                }
        }
    }

    return 0; // Único ponto de encerramento regulamentar da função main
}