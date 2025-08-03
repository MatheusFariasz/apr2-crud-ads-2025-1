#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "livro.h"
#include "menu.h"
#include "structs.h"

void livros(Livro **books, int *posicao)
{
    char isbn[15];
    int opcao = 0;
    while (opcao != 6)
    {
        printf("\n-----------------------------------MENU LIVROS-----------------------------------------\n");
        submenu();
        printf("Digite a opção: ");
        scanf("%d", &opcao);
        getchar();

        switch (opcao)
        {
        case 1:
            listarTodosLivros(*books, *posicao);
            break;
        case 2:
            printf("\nDigite o ISBN do livro [15]: ");
            fgets(isbn, 15, stdin);
            exibirLivro(*books, *posicao, isbn);
            break;
        case 3:
            adicionarLivro(books, posicao);
            break;
        case 4:
            alterarLivro(books, posicao);
            break;
        case 5:
            excluirLivro(books, posicao);
            break;
        case 6:
            printf("Voltando ao menu principal.\n");
            break;
        default:
            printf("Opção inválida.\n");
        }
    }
}

void alocarDinamicoLivro(Livro **books)
{
    *books = (Livro *)malloc(sizeof(Livro));
}

void realocarDinamicoLivro(Livro **books, int novaQtd)
{
    *books = (Livro *)realloc(*books, novaQtd * sizeof(Livro));
}

int buscaLivro(Livro *books, int *posicao, char isbn[])
{
    for (int i = 0; i < *posicao; i++)
    {
        if (strcmp(isbn, books[i].isbn) == 0)
        {
            return i;
        }
    }
    return -1;
}

void adicionarLivro(Livro **books, int *posicao)
{
    char isbn[15];
    int qtd, i;

    printf("\nDigite o isbn do Livro [15]: ");
    fgets(isbn, 15, stdin);
    isbn[strcspn(isbn, "\n")] = '\0';

    i = buscaLivro(*books, posicao, isbn);

    if (i < 0)
    {
        realocarDinamicoLivro(books, *posicao + 1);

        strcpy((*books)[*posicao].isbn, isbn);

        printf("Digite o título do livro: ");
        fgets((*books)[*posicao].titulo, 50, stdin);

        int contadorGenero = 0;
        do
        {
            printf("Digite o gênero %d: ", contadorGenero + 1);
            fgets((*books)[*posicao].genero[contadorGenero], 100, stdin);
            (*books)[*posicao].genero[contadorGenero][strcspn((*books)[*posicao].genero[contadorGenero], "\n")] = '\0';
            contadorGenero++;

            if (contadorGenero < 5)
            {
                char opcao;
                printf("Deseja adicionar mais um gênero? (s/n): ");
                scanf("%c", &opcao);
                getchar();
                if (opcao != 's' && opcao != 'S')
                    break;
            }
        } while (contadorGenero < 5);

        int contadorAutor = 0;
        do
        {
            printf("Digite o nome do autor %d: ", contadorAutor + 1);
            fgets((*books)[*posicao].autores[contadorAutor], 100, stdin);
            (*books)[*posicao].autores[contadorAutor][strcspn((*books)[*posicao].autores[contadorAutor], "\n")] = '\0';
            contadorAutor++;

            if (contadorAutor < 5)
            {
                char opcao;
                printf("Deseja adicionar mais um autor? (s/n): ");
                scanf("%c", &opcao);
                getchar();
                if (opcao != 's' && opcao != 'S')
                    break;
            }
        } while (contadorAutor < 5);

        printf("Digite o número de páginas: ");
        scanf("%d", &(*books)[*posicao].numPaginas);
        getchar();

        (*posicao)++;
    }
    else
    {
        printf("Livro já cadastrado!\n");
    }
}

void alterarLivro(Livro **books, int *posicao)
{
    char isbn[15];
    int i;
    printf("Digite o ISBN do livro a ser alterado: ");
    fgets(isbn, 15, stdin);
    isbn[strcspn(isbn, "\n")] = '\0';

    i = buscaLivro(*books, posicao, isbn);

    if (i >= 0)
    {
        int opcao;
        printf("Livro encontrado.\n");
        exibirLivro(*books, *posicao, isbn);

        printf("O que deseja alterar?\n1. Título\n2. Gênero\n3. Autores\n4. Número de Páginas\nDigite a opção: ");
        scanf("%d", &opcao);
        getchar();

        switch (opcao)
        {
        case 1:
            printf("Novo título: ");
            fgets((*books)[i].titulo, 50, stdin);
            break;
        case 2:
            printf("Gêneros:\n");
            for (int j = 0; j < 5; j++)
            {
                if ((*books)[i].genero[j][0] != '\0')
                {
                    printf("%d. %s\n", j, (*books)[i].genero[j]);
                }
            }

            printf("Qual gênero deseja alterar? (0 a 4): ");
            int generoIndex;
            scanf("%d", &generoIndex);
            getchar();

            if (generoIndex >= 0 && generoIndex < 3 && (*books)[i].genero[generoIndex][0] != '\0')
            {
                printf("Novo gênero %d: ", generoIndex + 1);
                fgets((*books)[i].genero[generoIndex], 100, stdin);
                (*books)[i].genero[generoIndex][strcspn((*books)[i].genero[generoIndex], "\n")] = '\0';
            }
            else
            {
                printf("Índice inválido ou gênero inexistente.\n");
            }
            break;
        case 3:
            printf("Autores:\n");
            for (int j = 0; j < 5; j++)
            {
                if ((*books)[i].autores[j][0] != '\0')
                {
                    printf("%d. %s\n", j, (*books)[i].autores[j]);
                }
            }

            printf("Qual autor deseja alterar? (0 a 4): ");
            int autorIndex;
            scanf("%d", &autorIndex);
            getchar();

            if (autorIndex >= 0 && autorIndex < 3 && (*books)[i].autores[autorIndex][0] != '\0')
            {
                printf("Novo autor %d: ", autorIndex + 1);
                fgets((*books)[i].autores[autorIndex], 100, stdin);
                (*books)[i].autores[autorIndex][strcspn((*books)[i].autores[autorIndex], "\n")] = '\0';
            }
            else
            {
                printf("Índice inválido ou gênero inexistente.\n");
            }
            break;
        case 4:
            printf("Novo número de páginas: ");
            scanf("%d", &(*books)[i].numPaginas);
            getchar();
            break;
        default:
            printf("Opção inválida!\n");
        }
    }
    else
    {
        printf("Livro não encontrado! Retornando ao menu\n");
    }
}

void excluirLivro(Livro **books, int *posicao)
{
    char isbn[15];
    int i;

    printf("\nDigite o ISBN do Livro [15]: ");
    fgets(isbn, 15, stdin);
    isbn[strcspn(isbn, "\n")] = '\0';

    i = buscaLivro(*books, posicao, isbn);

    if (i >= 0)
    {
        printf("Livro com ISBN: %s, foi excluido\n", (*books)[i].isbn);

        for (int j = i; j < *posicao - 1; j++)
        {
            (*books)[j] = (*books)[j + 1];
        }

        realocarDinamicoLivro(books, *posicao - 1);
        (*posicao)--;
    }
    else
    {
        printf("Livro não cadastrado! Retornando ao menu");
    }
}

void listarTodosLivros(Livro books[], int qtd)
{
    if (qtd > 0)
    {
        printf("\nTODOS OS LIVROS:\n");
        for (int i = 0; i < qtd; i++)
        {
            printf("\n\n--- Livro %d ---\n", i + 1);
            printf("\nISBN: %s", books[i].isbn);
            printf("\nTítulo: %s", books[i].titulo);
            printf("Número de páginas: %d", books[i].numPaginas);

            for (int j = 0; j < 5; j++)
            {
                if (strlen(books[i].genero[j]) > 1)
                {
                    printf("\n - Gênero %d: %s", j + 1, books[i].genero[j]);
                }
            }

            for (int j = 0; j < 5; j++)
            {
                if (strlen(books[i].autores[j]) > 1)
                {
                    printf("\n - Autor %d: %s", j + 1, books[i].autores[j]);
                }
            }
        }
    }
    else
    {
        printf("Nenhum livro registrado! Retornando ao menu\n");
    }
}

void exibirLivro(Livro books[], int qtd, char isbn[])
{
    int i;

    i = buscaLivro(books, &qtd, isbn);

    if (qtd > 0)
    {
        if (i >= 0)
        {
            printf("\n--- Livro ---");
            printf("\nISBN: %s", books[i].isbn);
            printf("\nTítulo: %s", books[i].titulo);
            printf("Número de páginas: %d", books[i].numPaginas);

            for (int j = 0; j < 5; j++)
            {
                if (strlen(books[i].genero[j]) > 1)
                {
                    printf("\n - Gênero %d: %s", j + 1, books[i].genero[j]);
                }
            }

            for (int j = 0; j < 5; j++)
            {
                if (strlen(books[i].autores[j]) > 1)
                {
                    printf("\n - Autor %d: %s", j + 1, books[i].autores[j]);
                }
            }
        }
        else
        {
            printf("Livro não cadastrado! Retornando ao menu\n");
        }
    }
    else
    {
        printf("Nenhum livro registrado! Retornando ao menu\n");
    }
}

void salvarLivros(Livro *books, int qtd)
{
    FILE *f = fopen("livros.bin", "wb");
    if (f == NULL)
        return;

    fwrite(&qtd, sizeof(int), 1, f); 
    fwrite(books, sizeof(Livro), qtd, f);
    fclose(f);
}

int carregarLivros(Livro **books)
{
    FILE *f = fopen("livros.bin", "rb");
    if (f == NULL)
        return 0;

    int qtd;
    fread(&qtd, sizeof(int), 1, f);

    *books = (Livro *)malloc(qtd * sizeof(Livro));

    fread(*books, sizeof(Livro), qtd, f);
    fclose(f);
    return qtd;
}