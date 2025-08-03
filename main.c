#include <stdlib.h>
#include <stdio.h>
#include "menu.h"
#include "usuario.h"
#include "livro.h"
#include "emprestimo.h"
#include "relatorio.h"

int main()
{
    Livro *books = NULL;
    Usuario *users = NULL;
    Emprestimo *loans = NULL;

    int posicaoLivros = 0;
    int posicaoUsuarios = 0;
    int posicaoEmprestimos = 0;

    posicaoLivros = carregarLivros(&books);
    posicaoUsuarios = carregarUsuarios(&users);
    posicaoEmprestimos = carregarEmprestimos(&loans);

    if (posicaoLivros == 0)
        alocarDinamicoLivro(&books);
    if (posicaoUsuarios == 0)
        alocarDinamicoUsuario(&users);
    if (posicaoEmprestimos == 0)
        alocarDinamicoEmprestimo(&loans);

    int opcao = 0;
    while (opcao != 5)
    {
        printf("\n\n-----------------------------------MENU PRINCIPAL-----------------------------------------");
        menu();
        printf("Digite a opção: ");
        scanf("%d", &opcao);
        switch (opcao)
        {
        case 1:
            usuarios(&users, &posicaoUsuarios);
            break;
        case 2:
            livros(&books, &posicaoLivros);
            break;
        case 3:
            emprestimos(&loans, &posicaoEmprestimos, books, posicaoLivros, users, posicaoUsuarios);
            break;
            break;
        case 4:
            relatorios(users, posicaoUsuarios, books, posicaoLivros, loans, posicaoEmprestimos);
            break;
        case 5:
            printf("\nEncerrando Programa!\n\n");
            break;
        default:
            printf("Opção inválida!\n");
        }
    }

    if (posicaoEmprestimos > 0)
        salvarEmprestimos(loans, posicaoEmprestimos);
    if (posicaoLivros > 0)
        salvarLivros(books, posicaoLivros);
    if (posicaoUsuarios > 0)
        salvarUsuarios(users, posicaoUsuarios);

    free(books);
    free(users);
    free(loans);
}