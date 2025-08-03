#ifndef USUARIO_H
#define USUARIO_H
#include "structs.h"

void usuarios();
void alocarDinamicoUsuario(Usuario **users);
void realocarDinamicoUsuario(Usuario **users, int novaQtd);
void adicionarUsuario(Usuario **users, int *posicao);
void excluirUsuario(Usuario **users, int *posicao);
void alterarUsuario(Usuario **users, int *posicao);
void exibirUsuario(Usuario *users, int qtd, char cpf[]);
void listarTodosUsuarios(Usuario users[], int qtd);
int buscaUsuario(Usuario *users, int *posicao, char cpf[]);
void salvarUsuarios(Usuario *users, int qtd);
int carregarUsuarios(Usuario **users);

#endif
