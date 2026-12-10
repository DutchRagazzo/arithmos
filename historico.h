#ifndef historico_h
#define historico_h

#include "tipos.h"

const char *nomeTransformacao(TipoTransformacao tipo);
int converterTipo(const char nome[], TipoTransformacao *tipo);

void registrarResultado(Registro registros[], int *quantidade, const Registro *novo);

void exibirRelatorio(const char titulo[], const Registro registros[], int quantidade);

#endif
