# Arithmos

> Documentação e especificação do projeto

## Informações do projeto

| | |
|---|---|
| **Curso** | Engenharia de Robôs — Universidade Federal da Paraíba (UFPB) |
| **Disciplina** | Laboratório de Programação em C |
| **Desenvolvedores** | Gabriel Holanda e Vinícius Wallach |
| **Professores** | Marcus Williams Aquino de Carvalho e Ana Liz Souto Oliveira |
| **Etapas** | 1 e 2 |
| **Status** | Etapa 1 e Etapa 2 implementadas |

---

## 1. Contextualização do sistema

O Arithmos é um mini-sistema desenvolvido em linguagem C para realizar transformações e análises matemáticas a partir de valores informados pelo usuário. O programa reúne operações envolvendo a constante de Euler (e ≈ 2,7182818284) e funcionalidades relacionadas a números primos.

O projeto foi desenvolvido como atividade da disciplina Laboratório de Programação em C, do curso de Engenharia de Robôs da Universidade Federal da Paraíba (UFPB), com o objetivo de aplicar conceitos fundamentais da linguagem C, como funções, estruturas de repetição, estruturas de seleção (`switch-case`), vetores, validação de entradas, passagem de parâmetros por valor e referência, estruturas (`struct`), enumerações (`enum`) e manipulação de arquivos.

O desenvolvimento do Arithmos foi dividido em duas etapas:

- **Etapa 1**: implementação das transformações matemáticas envolvendo Euler, operações com números primos e gerenciamento de um histórico temporário utilizando vetores paralelos.
- **Etapa 2**: aprimoramento da estrutura do programa com a utilização de `struct` e `enum`, além da implementação da persistência de dados em arquivo de texto, permitindo salvar e recuperar os registros mesmo após o encerramento do programa.

### 1.1. Regras de negócio

O usuário acessa as funcionalidades por meio de um menu principal, que disponibiliza as seguintes opções:

- 1 — Euler: realiza transformações matemáticas envolvendo a constante de Euler.
- 2 — Primos: permite verificar se um número inteiro é primo ou gerar os primeiros N números primos.
- 3 — Histórico: exibe os registros armazenados na memória.
- 4 — Salvar arquivo: salva os registros no arquivo `dados_sistema.txt`.
- 5 — Carregar arquivo: recupera os registros salvos e os apresenta na tela.
- 0 — Sair: encerra o programa.

### Transformações de Euler

O usuário informa um número real positivo N. O sistema calcula os valores que satisfazem as relações matemáticas definidas com a constante de Euler e apresenta os resultados acompanhados de interpretações textuais.

As transformações contemplam:

- Soma
- Subtração
- Produto
- Divisão
- Potência
- Logaritmo na base Euler
- Seno e cosseno.

Nas operações trigonométricas, o programa verifica se existe solução real antes de calcular o ângulo. Os resultados angulares são apresentados em graus.

### Operações com números primos

O usuário pode escolher entre:

- Verificar se determinado número inteiro é primo.
- Gerar os primeiros N números primos, sendo N um valor entre 1 e 1000.

### Histórico e armazenamento

O sistema mantém um histórico com capacidade máxima de quatro registros, definida pela constante `MAX_REGISTROS`.

Na Etapa 1, os dados eram armazenados em três vetores paralelos e permaneciam disponíveis somente durante a execução do programa.

Na Etapa 2, os registros passaram a ser agrupados em uma estrutura `struct`, e foi implementada a persistência em arquivo de texto, permitindo salvar e recuperar as informações.

As entradas inválidas, como letras no lugar de números, são tratadas pelas funções de leitura e validação, evitando que o programa seja interrompido inesperadamente.

O programa não utiliza variáveis globais para controlar o histórico. O vetor de registros e seu contador são declarados na função `main()` e compartilhados com os demais módulos por meio de ponteiros.

---

## 2. Etapa 1 — Implementação inicial

A primeira etapa teve como objetivo desenvolver as funcionalidades matemáticas e aplicar os conceitos básicos da linguagem C.

### 2.1. Organização das funcionalidades

O código foi organizado em quatro blocos principais:

### Bloco de Entrada

Responsável pela apresentação do menu e pela interação com o usuário.

`exibirMenu()`: apresenta as opções disponíveis no sistema.

As leituras e validações são realizadas pelas funções responsáveis por cada operação.

### Bloco de Histórico

Responsável pelo armazenamento temporário dos resultados.

- `registrarResultado(...)`: recebe os vetores de transformações, entradas e resultados, além de um ponteiro `int *quantidade`. Armazena os dados e incrementa o contador por referência.
- `exibirHistorico(...)`: percorre os registros existentes e apresenta as informações armazenadas.

Na Etapa 1, o histórico utilizava três vetores paralelos:

``
transformacoes[4][40]
entradas[4]
resultados[4][200]
``

Os elementos de mesma posição representavam o mesmo registro. Essa abordagem permitia armazenar até quatro transformações sem utilizar estruturas (`struct`).

### Bloco de Primos

Responsável pelas operações relacionadas aos números primos.

- `verificadorPrimo(numero)`: recebe um inteiro e verifica se ele possui exatamente dois divisores positivos.
- `proximoPrimo(numero)`: procura o próximo número primo a partir do valor informado, conforme a regra implementada.
- `executarPrimo(resultado, entrada)`: coordena a leitura, validação e execução das operações, além de fornecer os dados necessários para o histórico.

### Bloco de Euler

Responsável pelos cálculos envolvendo a constante de Euler.

- `soma(numero)`: calcula o valor que deve ser somado a N para obter e.
- `subtracao(numero)`: calcula o valor que deve ser subtraído de N para obter e.
- `produto(numero)`: calcula o fator que, multiplicado por N, resulta em e.
- `divisao(numero)`: calcula o divisor que faz N dividido por ele resultar em e.
- `potencia(numero)`: calcula o expoente x da relação N^x = e.
- `raiz(numero)`: calcula o logaritmo natural de N, ou seja, `ln(N)`.
- `trigonometrica1(numero)`: calcula o ângulo cujo seno corresponde a N/e.
- `trigonometrica2(numero)`: calcula o ângulo cujo seno, multiplicado por N, resulta em e.
- `trigonometrica3(numero)`: calcula o ângulo cujo cosseno corresponde a N/e.
- `trigonometrica4(numero)`: calcula o ângulo cujo cosseno, multiplicado por N, resulta em e.
- `executarEuler(resultado, entrada)`: coordena a leitura, validação e execução das transformações, apresentando os resultados e suas interpretações.

### 2.2. Passagem de parâmetros na Etapa 1

Na passagem por valor, a função recebe uma cópia do dado, sem modificar diretamente a variável original.

Na passagem por referência, utiliza-se um ponteiro para permitir que uma função acesse ou modifique uma variável pertencente à função chamadora.

No Arithmos, esse recurso foi utilizado para:

- Devolver à função principal o valor informado nas operações de Euler e primos.
- Atualizar a quantidade de registros do histórico por meio de `int *quantidade`.
- Compartilhar informações entre as funções sem utilizar variáveis globais.

---

## 3. Etapa 2 — Aprimoramento da estrutura do sistema

Na segunda etapa, o projeto passou por uma reorganização estrutural, com o objetivo de melhorar a organização, a legibilidade e o gerenciamento dos dados.

As principais mudanças foram:

- Substituição dos vetores paralelos por uma estrutura `struct`
- Implementação de enumerações (`enum`) para representar as opções do menu e os tipos de transformação
- Criação de um módulo específico para manipulação de arquivos
- Implementação da gravação e leitura dos registros em arquivo de texto
- Aprimoramento da validação das entradas.
- Organização do código em arquivos `.c` e `.h`.

### 3.1. Estrutura `enum OpcaoMenu`

A enumeração OpcaoMenu identifica as opções disponíveis no menu principal, evitando a utilização de números soltos no código.

| **Constante**       | **Valor** | **Ação**                               |
| ------------------- | --------- | -------------------------------------- |
| OP_INVALIDA         | -1        | Entrada que não é um número válido     |
| OP_SAIR             | 0         | Finalizar o programa                   |
| OP_EULER            | 1         | Transformação de Euler                 |
| OP_PRIMOS           | 2         | Operações com números primos           |
| OP_HISTORICO        | 3         | Exibir histórico em memória            |
| OP_SALVAR_ARQUIVO   | 4         | Salvar registros em arquivo            |
| OP_CARREGAR_ARQUIVO | 5         | Carregar e exibir registros do arquivo |

O laço principal e a estrutura `switch-case` da função `main()` utilizam esses identificadores, tornando o código mais organizado e compreensível.

### 3.2. Estrutura `enum TipoTransformacao`

A enumeração TipoTransformacao identifica a categoria da transformação responsável pela criação de cada registro.

Ela possui dois tipos:

- `TRANSF_EULER`: representa uma transformação envolvendo a constante de Euler.
- `TRANSF_PRIMOS`: representa uma operação relacionada aos números primos.

Na apresentação dos dados e no arquivo de texto, esses tipos são convertidos para os textos Euler e Primos, por meio das funções `nomeTransformacao()` e `converterTipo()`.

### 3.3. Estrutura `struct Registro`

A estrutura Registro representa uma transformação realizada pelo usuário e reúne todas as informações relacionadas a ela em uma única entidade.

``
typedef `struct` {
    TipoTransformacao tipo;
    double entrada;
    char resultado[TAM_RESULTADO];
} Registro;
``

Os campos possuem as seguintes responsabilidades:

| **Campo** | **Descrição**                                   |
| --------- | ----------------------------------------------- |
| tipo      | Identifica se a transformação é Euler ou Primos |
| entrada   | Armazena o valor informado pelo usuário         |
| resultado | Armazena um resumo textual do resultado         |

A função `main()` mantém um vetor de estruturas:

``
Registro registros[`MAX_REGISTROS`];
int quantidadeRegistros = 0;
``

Essa abordagem substitui os três vetores paralelos utilizados na Etapa 1, agrupando os dados de cada transformação em uma única estrutura.

---

## 4. Persistência de dados em arquivo

Uma das principais implementações da Etapa 2 foi a criação de um mecanismo de persistência, permitindo que os registros sejam armazenados permanentemente em um arquivo de texto.

O arquivo utilizado pelo sistema é:

``
`dados_sistema.txt`

``

Ele é criado no diretório de execução do programa.

### 4.1. Formato do arquivo

O arquivo utiliza um formato simples, organizado em linhas.

Primeira linha: quantidade de registros armazenados. Linhas seguintes: um registro por linha, com os campos separados por ponto e vírgula.

Exemplo:

``
4
Euler;2.5;Transformacoes aritmeticas e trigonometricas de Euler para N = 2.5000
Primos;17;17 e um numero primo
Primos;10;Foram encontrados os primeiros 10 primos
Euler;4;Transformacoes aritmeticas e trigonometricas de Euler para N = 4.0000

``

Cada registro contém três informações:

| **Campo** | **Conteúdo**                 |
| --------- | ---------------------------- |
| Tipo      | Euler ou Primos              |
| Entrada   | Valor informado pelo usuário |
| Resultado | Resumo textual da operação   |

O campo de resultado pode conter espaços, pois sua leitura considera o restante da linha.

### 4.2. Função `salvarDadosArquivo()`

Responsável por gravar os registros armazenados na memória em `dados_sistema.txt`.

Seu funcionamento envolve:

- Verificar se existem registros disponíveis
- Abrir o arquivo utilizando `fopen()` no modo `"w"`
- Gravar a quantidade de registros
- Gravar os dados de cada registro utilizando `fprintf()`.
- Fechar o arquivo com `fclose()`.

Caso não existam registros, o sistema não realiza a gravação, evitando apagar um arquivo anteriormente salvo.

Se o arquivo não puder ser criado, o programa apresenta um aviso ao usuário.

### 4.3. Função `lerExibirArquivo()`

Responsável por recuperar os dados armazenados no arquivo e atualizar o histórico em memória.

Seu funcionamento envolve:

- Abrir o arquivo utilizando `fopen()` no modo `"r"`
- Verificar se o arquivo existe e pode ser aberto
- Ler a quantidade de registros
- Verificar se a quantidade está dentro do limite permitido
- Ler e validar cada registro
- Verificar se os tipos de transformação são válidos
- Armazenar temporariamente os dados recuperados
- Atualizar o vetor de registros e o contador somente quando todo o conteúdo for considerado válido
- Exibir os registros recuperados.
- Fechar o arquivo utilizando `fclose()`.

A utilização de uma área temporária permite preservar os dados que já estão na memória caso o conteúdo do arquivo seja inválido.

Caso o arquivo não exista ou apresente informações inconsistentes, o programa exibe uma mensagem de aviso sem substituir indevidamente o histórico atual.

---

## 5. Organização dos arquivos e módulos

Na Etapa 2, o projeto foi dividido em arquivos específicos, facilitando a manutenção e separando as responsabilidades de cada funcionalidade.

| **Arquivo** | **Principais funções**                                                                                | **Responsabilidade**                                         |
| ----------- | ----------------------------------------------------------------------------------------------------- | ------------------------------------------------------------ |
| main.c      | `main()`                                                                                                | Controle do menu, `switch-case`, vetor de registros e contador |
| tipos.h     | Definições de `struct` e `enum`                                                                           | Centralização dos tipos utilizados no sistema                |
| entrada.c   | exibirMenu(), lerOpcao(), lerNumero(), lerInteiro(), limparBufferEntrada()                            | Entrada e validação dos dados                                |
| historico.c | registrarResultado(), exibirRelatorio(), nomeTransformacao(), converterTipo()                         | Gerenciamento e apresentação do histórico                    |
| arquivo.c   | salvarDadosArquivo(), lerExibirArquivo()                                                              | Persistência dos registros em arquivo de texto               |
| primo.c     | verificadorPrimo(), proximoPrimo(), executarPrimo()                                                   | Operações relacionadas aos números primos                    |
| euler.c     | soma(), subtracao(), produto(), divisao(), potencia(), raiz(), trigonometrica1() a 4, executarEuler() | Cálculos envolvendo a constante de Euler                     |

Os arquivos de cabeçalho (.h) correspondentes aos módulos também são utilizados para declarar as funções e permitir sua comunicação entre os diferentes arquivos do projeto.

---

## 6. Passagem de parâmetros e ponteiros na Etapa 2

A segunda etapa ampliou a utilização de ponteiros e passagem de parâmetros por referência.

### 6.1. Passagem por valor

As funções matemáticas recebem os valores necessários por cópia, sem alterar diretamente as variáveis originais.

### 6.2. Passagem por referência

As funções principais dos módulos recebem ponteiros para estruturas Registro, permitindo preencher diretamente os campos da estrutura.

Exemplo:

``
executarEuler(Registro *registro);
executarPrimo(Registro *registro);
``

Dentro dessas funções, o operador -> permite acessar os campos da estrutura por meio do ponteiro:

``
registro->entrada
registro->resultado
registro->tipo
``

### 6.3. Diferença entre os operadores `.` e `->`

O operador . é utilizado quando se acessa diretamente uma variável do tipo estrutura.

Exemplo:

``
registro.entrada
``

O operador -> é utilizado quando se acessa uma estrutura por meio de um ponteiro.

Exemplo:

``
registro->entrada
``

### 6.4. Função `registrarResultado()`

A função recebe o vetor de registros, um ponteiro para o contador e um ponteiro constante para o novo registro.

``
registrarResultado(Registro registros[],
                   int *quantidade,
                   const Registro *novo);
``

Sua responsabilidade é copiar os dados do novo registro para a próxima posição disponível e incrementar o contador por referência.

### 6.5. Atualização do histórico

A função `lerExibirArquivo()` também recebe acesso ao contador por referência, permitindo atualizar a quantidade de registros recuperados do arquivo.

Dessa maneira, o programa mantém o controle do histórico na função `main()`, sem precisar utilizar variáveis globais.

### 6.6. Funções matemáticas de Euler

Na implementação da Etapa 2, as funções auxiliares recebem N por valor e escrevem o valor da incógnita x por referência, utilizando um ponteiro `double *incognita`.

As relações matemáticas implementadas são:

| **Função**        | **Relação matemática** | **Resultado**     |
| ----------------- | ---------------------- | ----------------- |
| soma()            | N + x = e              | x = e - N         |
| subtracao()       | N - x = e              | x = N - e         |
| produto()         | N · x = e              | x = e / N         |
| divisao()         | N / x = e              | x = N / e         |
| potencia()        | N^x = e                | x = ln(e) / ln(N) |
| raiz()            | x = ln(N)              | Logaritmo natural |
| trigonometrica1() | sen(X) = N/e           | Ângulo em graus   |
| trigonometrica2() | N · sen(X) = e         | Ângulo em graus   |
| trigonometrica3() | cos(X) = N/e           | Ângulo em graus   |
| trigonometrica4() | N · cos(X) = e         | Ângulo em graus   |

As funções trigonométricas verificam a existência de solução real antes de calcular os ângulos.

---

## 7. Como compilar e executar

O projeto utiliza a biblioteca matemática padrão da linguagem C (`math.h`). Por isso, na compilação com GCC em ambientes Linux, é necessário incluir a opção -lm.

Como o projeto está dividido em vários arquivos .c, todos os módulos devem participar da compilação.

### 7.1. Linux (GCC)

Dentro da pasta do projeto, execute:

``
gcc *.c -o arithmos -lm
``

Para executar:

``
./arithmos
``

### 7.2. Windows (MinGW/GCC)

Compile os arquivos utilizando:

``
gcc main.c entrada.c euler.c primo.c historico.c arquivo.c -o arithmos.exe -lm
``

Para executar:

``
arithmos.exe
``

### 7.3. CLion

Para executar o projeto no CLion:

- Abra a pasta do projeto na IDE
- Verifique se todos os arquivos .c estão incluídos no alvo de compilação
- Confira se os arquivos de cabeçalho `.h` estão disponíveis.
- Configure o `CMakeLists.txt`.
- Execute o projeto pelo botão **Run**.

Exemplo de configuração:

``
cmake_minimum_required(VERSION 3.10)
project(Arithmos C)
``

`set(CMAKE_C_STANDARD 11)`

add_executable(arithmos `main.c` `entrada.c` `euler.c` `primo.c` `historico.c` `arquivo.c` )

`target_link_libraries(arithmos PRIVATE m)`

Em ambientes Windows com MinGW, caso a biblioteca m não seja reconhecida separadamente, deve-se verificar a configuração do compilador e do toolchain utilizado.

Importante: o arquivo `dados_sistema.txt` é criado e acessado no diretório de trabalho (working directory) do programa. No CLion, recomenda-se configurar esse diretório para a pasta do projeto, garantindo que a leitura e a gravação ocorram no local esperado.

---

## 8. Evolução do projeto: Etapa 1 e Etapa 2

A evolução do Arithmos ocorreu por meio da ampliação das funcionalidades e do aprimoramento da organização interna do código.

| **Característica**      | **Etapa 1**                  | **Etapa 2**                  |
| ----------------------- | ---------------------------- | ---------------------------- |
| Operações de Euler      | Implementadas                | Mantidas e organizadas       |
| Operações com primos    | Implementadas                | Mantidas e organizadas       |
| Menu principal          | Implementado com `switch-case` | Aprimorado com `enum`          |
| Histórico               | Três vetores paralelos       | Vetor de estruturas Registro |
| Capacidade do histórico | 4 registros                  | 4 registros                  |
| Organização dos dados   | Vetores independentes        | `struct`                       |
| Tipos de opções         | Valores numéricos            | `enum`                         |
| Persistência em arquivo | Não implementada             | Implementada                 |
| Leitura de arquivo      | Não implementada             | Implementada                 |
| Gravação de arquivo     | Não implementada             | Implementada                 |
| Validação de entradas   | Implementada                 | Aprimorada                   |

A primeira etapa estabeleceu a base matemática e funcional do programa. A segunda etapa aprimorou a estrutura do código, facilitou o gerenciamento das informações e acrescentou a possibilidade de persistência dos registros.

---

## 9. Considerações finais

O desenvolvimento do Arithmos permitiu aplicar, de maneira prática, diversos conceitos fundamentais da linguagem C, desde operações matemáticas e estruturas de controle até recursos mais avançados de organização e manipulação de dados.

Na Etapa 1, foram desenvolvidas as funcionalidades principais do sistema, envolvendo a constante de Euler, números primos e o armazenamento temporário de resultados.

Na Etapa 2, o projeto evoluiu com a implementação de estruturas (`struct`), enumerações (`enum`) e manipulação de arquivos, tornando o código mais organizado e permitindo que os registros fossem preservados mesmo após o encerramento do programa.

Além disso, a utilização de ponteiros e passagem de parâmetros por referência possibilitou uma comunicação mais eficiente entre os módulos, mantendo o controle dos dados na função principal e evitando o uso de variáveis globais.

Dessa forma, o Arithmos representa a aplicação progressiva dos conhecimentos adquiridos na disciplina Laboratório de Programação em C, demonstrando a evolução de um programa com funcionalidades matemáticas básicas para um sistema modular, estruturado e com persistência de dados.

Projeto desenvolvido por: Gabriel Holanda e Vinícius Wallach.

**Professores:** Marcus Williams Aquino de Carvalho e Ana Liz Souto Oliveira.

Universidade Federal da Paraíba — UFPB  
Curso de Engenharia de Robôs  
**Disciplina:** Laboratório de Programação em C
