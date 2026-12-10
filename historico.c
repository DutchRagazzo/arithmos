#include <stdio.h>
#include <string.h>
#include "historico.h"

// Converte o tipo (enum) no nome exibido na tela e gravado no arquivo
const char *nomeTransformacao(TipoTransformacao tipo) {

    switch (tipo) {
        case TRANSF_EULER:  return "Euler";
        case TRANSF_PRIMOS: return "Primos";
        default:            return "Desconhecida";
    }
}

// Faz o caminho inverso: nome lido do arquivo -> tipo (enum)
// Retorna 1 se o nome e conhecido e 0 caso contrario
int converterTipo(const char nome[], TipoTransformacao *tipo) {

    if (strcmp(nome, "Euler") == 0) {
        *tipo = TRANSF_EULER;
        return 1;
    }

    if (strcmp(nome, "Primos") == 0) {
        *tipo = TRANSF_PRIMOS;
        return 1;
    }

    return 0;
}

// Registra o resultado no vetor e atualiza o contador da main
void registrarResultado(Registro registros[], int *quantidade, const Registro *novo) {

    // Verifica se ainda existe espaco para um registro
    if (*quantidade < MAX_REGISTROS) {

        // registros[i] e uma struct (operador .); novo e um ponteiro (operador ->)
        registros[*quantidade].tipo = novo->tipo;
        registros[*quantidade].entrada = novo->entrada;
        snprintf(registros[*quantidade].resultado, TAM_RESULTADO, "%s", novo->resultado);

        // Atualiza o contador original da main
        (*quantidade)++;
    }
}

// Exibe todos os registros armazenados
void exibirRelatorio(const char titulo[], const Registro registros[], int quantidade) {

    printf("\n===== %s =====\n", titulo);

    if (quantidade == 0) {
        printf("Nenhum resultado registrado.\n");
        return;
    }

    for (int i = 0; i < quantidade; i++) {
        printf("\nRegistro %d\n", i + 1);
        printf("Transformacao: %s\n", nomeTransformacao(registros[i].tipo));
        printf("Entrada: %.4f\n", registros[i].entrada);
        printf("Resultado: %s\n", registros[i].resultado);
    }

    printf("\nTotal de registros: %d/%d\n", quantidade, MAX_REGISTROS);
}
