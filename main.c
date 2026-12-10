#include <stdio.h>
#include "tipos.h"
#include "entrada.h"
#include "euler.h"
#include "primo.h"
#include "historico.h"
#include "arquivo.h"

int main(void) {

    OpcaoMenu opcao;
    int quantidadeRegistros = 0;

    // Vetor de structs que armazena os registros
    Registro registros[MAX_REGISTROS];

    // Registro temporario preenchido pelas transformacoes
    Registro registroAtual;

    do {

        exibirMenu();

        opcao = lerOpcao();

        switch (opcao) {

            case OP_EULER:

                if (quantidadeRegistros < MAX_REGISTROS) {
                    if (executarEuler(&registroAtual)) {
                        registrarResultado(registros, &quantidadeRegistros, &registroAtual);
                    }
                } else {
                    printf("Limite de %d registros atingido!\n", MAX_REGISTROS);
                }

                break;

            case OP_PRIMOS:

                if (quantidadeRegistros < MAX_REGISTROS) {
                    if (executarPrimo(&registroAtual)) {
                        registrarResultado(registros, &quantidadeRegistros, &registroAtual);
                    }
                } else {
                    printf("Limite de %d registros atingido!\n", MAX_REGISTROS);
                }

                break;

            case OP_HISTORICO:

                exibirRelatorio("HISTORICO DO ARITHMOS", registros, quantidadeRegistros);

                break;

            case OP_SALVAR_ARQUIVO:

                salvarDadosArquivo(registros, quantidadeRegistros);

                break;

            case OP_CARREGAR_ARQUIVO:

                lerExibirArquivo(registros, &quantidadeRegistros);

                break;

            case OP_SAIR:

                printf("Encerrando o Arithmos...\n");
                break;

            default:

                printf("Opcao invalida!\n");
                break;
        }

    } while (opcao != OP_SAIR);

    return 0;
}
