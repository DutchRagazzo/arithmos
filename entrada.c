#include <stdio.h>
#include <math.h>
#include "entrada.h"

// Exibe as opcoes disponiveis no programa
void exibirMenu(void) {

    printf("\n================================\n");
    printf("           ARITHMOS\n");
    printf("================================\n");

    printf("%d. Transformacao de Euler\n", OP_EULER);
    printf("%d. Transformacao por numeros primos\n", OP_PRIMOS);
    printf("%d. Exibir historico\n", OP_HISTORICO);
    printf("%d. Salvar registros em arquivo (%s)\n", OP_SALVAR_ARQUIVO, ARQUIVO_DADOS);
    printf("%d. Carregar e exibir arquivo\n", OP_CARREGAR_ARQUIVO);
    printf("%d. Finalizar programa\n", OP_SAIR);

    printf("================================\n");
}

// Descarta o que sobrou na linha digitada.
// Sem isso, uma entrada invalida (ex.: letras) ficaria no buffer e o
// scanf falharia para sempre, repetindo o menu em laco infinito.
void limparBufferEntrada(void) {

    int c;

    while ((c = getchar()) != '\n' && c != EOF) {
        // apenas descarta os caracteres
    }
}

// Recebe a opcao escolhida pelo usuario
// Devolve OP_INVALIDA caso a entrada nao seja um numero
OpcaoMenu lerOpcao(void) {

    int opcao;
    int leitura;

    printf("Escolha uma opcao: ");

    leitura = scanf("%d", &opcao);

    // Fim da entrada (EOF): encerra o programa em vez de repetir o menu
    if (leitura == EOF) {
        return OP_SAIR;
    }

    limparBufferEntrada();

    if (leitura != 1) {
        return OP_INVALIDA;
    }

    return (OpcaoMenu) opcao;
}

// Recebe um numero real positivo
double lerNumero(void) {

    double numero;
    int leitura;

    printf("Digite um numero real positivo: ");

    leitura = scanf("%lf", &numero);
    limparBufferEntrada();

    if (leitura != 1) {
        return NAN;
    }

    return numero;
}

// Recebe um numero inteiro
int lerInteiro(void) {

    int numero;
    int leitura;

    printf("Digite um numero inteiro: ");

    leitura = scanf("%d", &numero);
    limparBufferEntrada();

    if (leitura != 1) {
        return -1;
    }

    return numero;
}
