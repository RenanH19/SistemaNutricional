#include <stdio.h>
#include <stdlib.h>
#include "P1.c"
#include "P2.c"

int main() {
    gravarDadosBinario("alimentos.csv", "dados.bin");
    lerEOrganizarBinario("dados.bin");

    return 0;
}