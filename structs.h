#ifndef STRUCTS_H
#define STRUCTS_H
#include <time.h>

typedef struct
{
    char cpf[15];
    char nome[50];
    char rua[100];
    int numero;
    char cep[10];
    char emails[3][100];
    char telefones[3][20];
    struct tm dataNascimento;
    char profissao[50];
} Usuario;

typedef struct
{
    char isbn[20];
    char titulo[100];
    char genero[5][50];
    char autores[5][50];
    int numPaginas;
} Livro;

typedef struct
{
    char cpfPessoa[11];
    char isbnLivro[20];
    struct tm dataRetirada;
    struct tm dataDevolucao;
    float valorMultaDiaria;
} Emprestimo;

#endif
