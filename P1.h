#ifndef P1_H
#define P1_H

// 1. Definindo o Enum para as categorias
typedef enum {
    CEREAIS_E_DERIVADOS,
    VERDURAS_HORTALICAS_E_DERIVADOS,
    FRUTAS_E_DERIVADOS,
    GORDURAS_E_OLEOS,
    PESCADOS_E_FRUTOS_DO_MAR,
    CARNES_E_DERIVADOS,
    LEITE_E_DERIVADOS,
    BEBIDAS,
    OVOS_E_DERIVADOS,
    PRODUTOS_ACUCARADOS,
    MISCELANEAS,
    OUTROS_INDUSTRIALIZADOS,
    ALIMENTOS_PREPARADOS,
    LEGUMINOSAS_E_DERIVADOS,
    NOZES_E_SEMENTES
} Categoria;

// 2. Definindo a Struct para o Alimento
typedef struct {
    int numero;
    char descricao[100]; // Espaço para o nome do alimento
    float energia;
    float proteina;
    Categoria categoria; // Usando a enum/variavel que criamos
} Alimento;

Categoria converterStringParaCategoria(const char* texto);

void gravarDadosBinario(const char *dadosLeitura, const char *dadosSaida); //adicionar assinatura da função para gravar os dados no binário

#endif