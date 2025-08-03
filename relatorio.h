#ifndef RELATORIOS_H
#define RELATORIOS_H

#include "structs.h"


void relatorios(Usuario *users, int qtdUsers, Livro *books, int qtdBooks, Emprestimo *loans, int qtdLoans);
void relatorioUsuariosMaisDeXAnos(Usuario *usuarios, int qtdUsuarios);
void relatorioLivrosMaisDeXAutores(Livro *livros, int qtdLivros);
int estaEntre(struct tm d, struct tm inicio, struct tm fim);
void relatorioEmprestimosEntreDatas(Emprestimo *emprestimos, int qtdEmprestimos, Usuario *usuarios, int qtdUsuarios, Livro *livros, int qtdLivros);

#endif
