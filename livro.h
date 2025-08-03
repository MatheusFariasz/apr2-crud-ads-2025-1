#ifndef LIVRO_H
#define LIVRO_H
#include "structs.h"

void livros(Livro **books, int *posicao);
void alocarDinamicoLivro(Livro **books);
void realocarDinamicoLivro(Livro **books, int novaQtd);
void adicionarLivro(Livro **books, int *posicao);
void excluirLivro(Livro **books, int *posicao);
void alterarLivro(Livro **books, int *posicao);
void exibirLivro(Livro books[], int qtd, char cpf[]);
void listarTodosLivros(Livro books[], int qtd);
int buscaLivro(Livro *books, int *posicao, char isbn[]);
void salvarLivros(Livro *books, int qtd);
int carregarLivros(Livro **books);

#endif
