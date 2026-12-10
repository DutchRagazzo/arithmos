#include <stdio.h>
#include <math.h>
#include "euler.h"
#include "entrada.h"

// Constantes matematicas (macros, para nao usar variaveis globais)
#define EULER 2.7182818284
#define PI    3.14159265358979323846

// Calcula o valor da incognita, tal que: numero + incognita = EULER
void soma(double numero, double *incognita) {

    // numero + incognita = EULER
    // incognita = EULER - numero

    *incognita = EULER - numero;
}

// Calcula o valor da incognita, tal que: numero - incognita = EULER
void subtracao(double numero, double *incognita) {

    // numero - incognita = EULER
    // incognita = numero - EULER

    *incognita = numero - EULER;
}

// Calcula o valor da incognita, tal que: numero * incognita = EULER
void produto(double numero, double *incognita) {

    // numero * incognita = EULER
    // incognita = EULER / numero

    *incognita = EULER / numero;
}

// Calcula o valor da incognita, tal que: numero / incognita = EULER
void divisao(double numero, double *incognita) {

    // numero / incognita = EULER
    // incognita = numero / EULER

    *incognita = numero / EULER;
}

// Calcula o valor da incognita, tal que: (numero) ^ incognita = EULER 
void potencia(double numero, double *incognita) {

    // numero ^ incognita = EULER
    // incognita = log(EULER) / log(numero)

    if (numero <= 0 || numero == 1) {
        *incognita = NAN;
        return;
    }

    *incognita = 1.0 / log(numero);
}

// Calcula o logaritmo na base Euler, tal que: (numero) ^ 1/2 = EULER
void raiz(double numero, double *incognita) {

    // EULER ^ incognita = numero
    // incognita = log(numero) / log(EULER)

    if (numero <= 0) {
        *incognita = NAN;
        return;
    }

    *incognita = log(numero) / log(EULER);
}

// Calcula o angulo da primeira relacao: N / EULER = sen(X)
void trigonometrica1(double numero, double *incognita) {
    double seno = numero / EULER;
    if (seno < -1 || seno > 1) {
        *incognita = NAN;
        return;
    }
    *incognita = asin(seno) * 180.0 / PI;
}

// Calcula o angulo da segunda relacao: N * sen(X) = EULER
void trigonometrica2(double numero, double *incognita) {
    double seno = EULER / numero;
    if (seno < -1 || seno > 1) {
        *incognita = NAN;
        return;
    }
    *incognita = asin(seno) * 180.0 / PI;
}

// Calcula o angulo da primeira relacao: N / EULER = cos(X)
void trigonometrica3(double numero, double *incognita) {
    double cosseno = numero / EULER;
    if (cosseno < -1 || cosseno > 1) {
        *incognita = NAN;
        return;
    }
    *incognita = acos(cosseno) * 180.0 / PI;
}

// Calcula o angulo da segunda relacao: N * cos(X) = EULER
void trigonometrica4(double numero, double *incognita) {
    double cosseno = EULER / numero;
    if (cosseno < -1 || cosseno > 1) {
        *incognita = NAN;
        return;
    }
    *incognita = acos(cosseno) * 180.0 / PI;
}

// Funcao mae da transformacao de Euler
int executarEuler(Registro *registro) {
    double numero;
    double valorSoma, valorSubtracao, valorProduto, valorDivisao;
    double valorPotencia, valorRaiz, angulo1, angulo2, angulo3, angulo4;

    printf("\n===== TRANSFORMACAO DE EULER =====\n");
    numero = lerNumero();

    if (!isfinite(numero) || numero <= 0) {
        printf("Numero invalido! Informe um numero positivo.\n");
        return 0;
    }

    // Guarda o numero para o historico sem pedir novamente
    registro->tipo = TRANSF_EULER;
    registro->entrada = numero;

    // Calcula os resultados usando as funcoes auxiliares, sob o parâmetro do valor de entrada e do ponteiro dos valores de saida
    soma(numero,&valorSoma);
    subtracao(numero,&valorSubtracao);
    produto(numero,&valorProduto);
    divisao(numero,&valorDivisao);
    potencia(numero,&valorPotencia);
    raiz(numero,&valorRaiz);
    trigonometrica1(numero,&angulo1);
    trigonometrica2(numero,&angulo2);
    trigonometrica3(numero,&angulo3);
    trigonometrica4(numero,&angulo4);

    printf("\n========== OPERACOES ARITMETICAS ==========\n");

    printf("\n1. SOMA\n");
    printf("Valor encontrado: %.10f\n", valorSoma);

        if(valorSoma < 0){
            printf("Interpretacao: %.10f + (%.10f) = %.10f.\n",
            numero, valorSoma, EULER);
        }
        else{
            printf("Interpretacao: %.10f + %.10f = %.10f.\n",
            numero, valorSoma, EULER);
        }

    printf("\n2. SUBTRACAO\n");
    printf("Valor encontrado: %.10f\n", valorSubtracao);

        if(valorSubtracao < 0){
            printf("Interpretacao: %.10f - (%.10f) = %.10f.\n",
            numero, valorSubtracao, EULER);
        }
        else{
            printf("Interpretacao: %.10f - %.10f = %.10f.\n",
            numero, valorSubtracao, EULER);
        }    

    printf("\n3. PRODUTO\n");
    printf("Valor encontrado: %.10f\n", valorProduto);
    printf("Interpretacao: %.10f * %.10f = %.10f.\n",
           numero, valorProduto, EULER);

    printf("\n4. DIVISAO\n");
    printf("Valor encontrado: %.10f\n", valorDivisao);
    printf("Interpretacao: %.10f / %.10f = %.10f.\n",
           numero, valorDivisao, EULER);

    printf("\n5. POTENCIA\n");
    if (isnan(valorPotencia)) {
        printf("Transformacao nao definida para N = %.10f.\n", numero);
    } else {
        printf("Valor encontrado: %.10f\n", valorPotencia);
        printf("Interpretacao: %.10f elevado a %.10f = %.10f.\n",
               numero, valorPotencia, EULER);
    }

    printf("\n6. LOGARITMO NA BASE EULER\n");
    printf("Valor encontrado: %.10f\n", valorRaiz);
    printf("Interpretacao: o logaritmo de %.10f na base %.10f e %.10f.\n",
           numero, EULER, valorRaiz);

    printf("\n========== OPERACOES TRIGONOMETRICAS ==========\n");

    printf("\n7. PRIMEIRA RELACAO TRIGONOMETRICA\n");
    printf("Relacao: N / e = sen(X)\n");
    if (isnan(angulo1)) {
        printf("Nao existe angulo real para essa transformacao.\n");
    } else {
        printf("Valor encontrado: X = %.4f graus\n", angulo1);
        printf("Interpretacao: o seno de %.4f graus corresponde a %.10f / %.10f.\n",
               angulo1, numero, EULER);
    }

    printf("\n8. SEGUNDA RELACAO TRIGONOMETRICA\n");
    printf("Relacao: N * sen(X) = e\n");
    if (isnan(angulo2)) {
        printf("Nao existe angulo real para essa transformacao.\n");
    } else {
        printf("Valor encontrado: X = %.4f graus\n", angulo2);
        printf("Interpretacao: o seno de %.4f graus, multiplicado por %.10f, resulta em %.10f.\n",
               angulo2, numero, EULER);
    }

    printf("\n9. TERCEIRA RELACAO TRIGONOMETRICA\n");
    printf("Relacao: N / e = cos(X)\n");
    if (isnan(angulo3)) {
        printf("Nao existe angulo real para essa transformacao.\n");
    } else {
        printf("Valor encontrado: X = %.4f graus\n", angulo3);
        printf("Interpretacao: o cosseno de %.4f graus corresponde a %.10f / %.10f.\n",
               angulo3, numero, EULER);
    }

     printf("\n10. QUARTA RELACAO TRIGONOMETRICA\n");
    printf("Relacao: N * cos(X) = e\n");
    if (isnan(angulo4)) {
        printf("Nao existe angulo real para essa transformacao.\n");
    } else {
        printf("Valor encontrado: X = %.4f graus\n", angulo4);
        printf("Interpretacao: o cosseno de %.4f graus corresponde a %.10f / %.10f.\n",
               angulo4, numero, EULER);
    }



    snprintf(registro->resultado, TAM_RESULTADO,
             "Transformacoes aritmeticas e trigonometricas de Euler para N = %.4f",
             numero);
    return 1;
}
