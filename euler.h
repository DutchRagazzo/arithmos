#ifndef euler_h
#define euler_h

#include "tipos.h"

void soma(double numero, double *incognita);
void subtracao(double numero, double *incognita);
void produto(double numero, double *incognita);
void divisao(double numero, double *incognita);
void potencia(double numero, double *incognita);
void raiz(double numero, double *incognita);
void trigonometrica1(double numero, double *incognita);
void trigonometrica2(double numero, double *incognita);
void trigonometrica3(double numero, double *incognita);
void trigonometrica4(double numero, double *incognita);

int executarEuler(Registro *registro);

#endif
