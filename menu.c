#include <stdio.h>

void menu()
{
    printf("\n1. Submenu de Usuários\n2. Submenu de Livros\n3. Submenu de Empréstimos\n4. Submenu Relatórios\n5. Sair\n");
}

void submenu()
{
    printf("\n1. Listar todos os elementos\n2. Listar elemento por chave\n3. Adicionar elemento\n4. Alterar elemento\n5. Excluir elemento\n6. Voltar\n");
}

void submenuRelatorios()
{
    printf("\n1. Mostrar usuários com mais de X anos\n2. Mostrar livros com mais de X autores\n3. Mostrar empréstimos com data entre X e Y\n4. Voltar\n");
}
