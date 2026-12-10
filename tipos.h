#ifndef tipos_h
#define tipos_h

/* ============================================================
   TIPOS E CONSTANTES COMPARTILHADOS (enums e struct)
   ============================================================ */

#define MAX_REGISTROS  4                    // capacidade do vetor de registros
#define TAM_TIPO       20                   // tamanho do nome da transformacao
#define TAM_RESULTADO  200                  // tamanho do resumo do resultado
#define ARQUIVO_DADOS  "dados_sistema.txt"  // arquivo de persistencia

// Opcoes do menu principal
typedef enum {
    OP_INVALIDA = -1,
    OP_SAIR = 0,
    OP_EULER = 1,
    OP_PRIMOS,
    OP_HISTORICO,
    OP_SALVAR_ARQUIVO,
    OP_CARREGAR_ARQUIVO
} OpcaoMenu;

// Tipos de transformacao que o sistema sabe registrar
typedef enum {
    TRANSF_EULER,
    TRANSF_PRIMOS
} TipoTransformacao;

// Um registro do historico (entidade principal do sistema)
typedef struct {
    TipoTransformacao tipo;
    double entrada;
    char resultado[TAM_RESULTADO];
} Registro;

#endif
