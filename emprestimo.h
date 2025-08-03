#ifndef EMPRESTIMO_H
#define EMPRESTIMO_H

#include "livro.h"
#include "usuario.h"

void emprestimos(Emprestimo **loans, int *posicao, Livro *books, int posicaoLivros, Usuario *users, int posicaoUsuarios);
void alocarDinamicoEmprestimo(Emprestimo **loans);
void realocarDinamicoEmprestimo(Emprestimo **loans, int novaQtd);
void adicionarEmprestimo(Emprestimo **loans, Livro **books, Usuario **users, int *posicao, int posicaoLivros, int posicaoUsuarios);
void excluirEmprestimo(Emprestimo **loans, int *posicao);
void alterarEmprestimo(Emprestimo **loans, int *posicao);
void exibirEmprestimo(Emprestimo loans[], int qtd, char isbn[], char cpf[], struct tm retirada);
void listarTodosEmprestimos(Emprestimo loans[], int qtd);
int buscarEmprestimo(Emprestimo *loans, int *posicao, char isbn[], char cpf[], struct tm retirada);
void salvarEmprestimos(Emprestimo *books, int qtd);
int carregarEmprestimos(Emprestimo **books);

#endif