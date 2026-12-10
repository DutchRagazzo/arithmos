#include <stdio.h>
#include "arquivo.h"
#include "historico.h"

/* ============================================================
   PERSISTENCIA EM ARQUIVO (.txt)

   Formato de dados_sistema.txt:
     linha 1  : quantidade de registros
     demais   : uma linha por registro -> Tipo;Entrada;Resultado
   ============================================================ */

// Grava todos os registros cadastrados no arquivo de texto
void salvarDadosArquivo(const Registro registros[], int quantidade) {

    FILE *arquivo;

    // Nao grava arquivo vazio (evita apagar dados salvos antes por engano)
    if (quantidade == 0) {
        printf("\nNao ha registros para salvar. Faca uma transformacao antes.\n");
        return;
    }

    arquivo = fopen(ARQUIVO_DADOS, "w");

    if (arquivo == NULL) {
        printf("\nErro: nao foi possivel criar o arquivo '%s'.\n", ARQUIVO_DADOS);
        return;
    }

    fprintf(arquivo, "%d\n", quantidade);

    for (int i = 0; i < quantidade; i++) {
        fprintf(arquivo, "%s;%.15g;%s\n",
                nomeTransformacao(registros[i].tipo),
                registros[i].entrada,
                registros[i].resultado);
    }

    if (fclose(arquivo) != 0) {
        printf("\nErro ao finalizar a gravacao do arquivo '%s'.\n", ARQUIVO_DADOS);
        return;
    }

    printf("\n%d registro(s) salvo(s) em '%s'.\n", quantidade, ARQUIVO_DADOS);
}

// Le o arquivo de texto para a memoria e exibe o relatorio na tela
void lerExibirArquivo(Registro registros[], int *quantidade) {

    FILE *arquivo;
    Registro lidos[MAX_REGISTROS];  // area temporaria: so substitui a memoria se o arquivo estiver correto
    char nomeTipo[TAM_TIPO];
    int total;

    arquivo = fopen(ARQUIVO_DADOS, "r");

    // Arquivo inexistente (ex.: lido antes de ser salvo pela primeira vez)
    if (arquivo == NULL) {
        printf("\nO arquivo '%s' ainda nao existe.\n", ARQUIVO_DADOS);
        printf("Salve os registros (opcao %d) antes de tentar le-los.\n", OP_SALVAR_ARQUIVO);
        return;
    }

    if (fscanf(arquivo, "%d", &total) != 1 || total < 1 || total > MAX_REGISTROS) {
        printf("\nArquivo invalido: quantidade de registros ausente ou fora do limite (1 a %d).\n",
               MAX_REGISTROS);
        fclose(arquivo);
        return;
    }

    // Os numeros em %19 e %199 correspondem a TAM_TIPO - 1 e TAM_RESULTADO - 1
    for (int i = 0; i < total; i++) {

        if (fscanf(arquivo, " %19[^;];%lf;%199[^\n]",
                   nomeTipo, &lidos[i].entrada, lidos[i].resultado) != 3
            || !converterTipo(nomeTipo, &lidos[i].tipo)) {

            printf("\nArquivo invalido: erro ao ler o registro %d.\n", i + 1);
            fclose(arquivo);
            return;
        }
    }

    fclose(arquivo);

    if (*quantidade > 0) {
        printf("\nAviso: os registros que estavam na memoria foram substituidos pelos do arquivo.\n");
    }

    // Copia os registros lidos para o vetor da main
    for (int i = 0; i < total; i++) {
        registros[i].tipo = lidos[i].tipo;
        registros[i].entrada = lidos[i].entrada;
        snprintf(registros[i].resultado, TAM_RESULTADO, "%s", lidos[i].resultado);
    }

    *quantidade = total;

    printf("\n%d registro(s) carregado(s) de '%s'.\n", total, ARQUIVO_DADOS);

    exibirRelatorio("RELATORIO DO ARQUIVO " ARQUIVO_DADOS, registros, *quantidade);
}
