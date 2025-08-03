#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
#include "usuario.h"
#include "livro.h"
#include "emprestimo.h"
#include "menu.h"
#include "structs.h"

void emprestimos(Emprestimo **loans, int *posicao, Livro *books, int posicaoLivros, Usuario *users, int posicaoUsuarios)
{
    char isbn[15], cpf[15], dataStr[11];
    struct tm retirada;
    int opcao = 0;
    while (opcao != 6)
    {
        printf("\n-----------------------------------MENU EMPRÉSTIMOS-----------------------------------------");
        submenu();
        printf("Digite a opção: ");
        scanf("%d", &opcao);
        getchar();
        switch (opcao)
        {
        case 1:
            listarTodosEmprestimos(*loans, *posicao);
            break;
        case 2:
            printf("\nDigite o ISBN do Livro [15]: ");
            fgets(isbn, 15, stdin);
            printf("\nDigite o CPF do usuário [15]: ");
            fgets(cpf, 15, stdin);
            printf("Digite a data da retirada (formato dd/mm/aaaa): ");
            fgets(dataStr, sizeof(dataStr), stdin);
            dataStr[strcspn(dataStr, "\n")] = '\0';

            int dia, mes, ano;
            if (sscanf(dataStr, "%d/%d/%d", &dia, &mes, &ano) != 3)
            {
                printf("Data inválida! Repita a operação\n");
                break;
            }

            retirada.tm_mday = dia;
            retirada.tm_mon = mes - 1;
            retirada.tm_year = ano - 1900;
            retirada.tm_hour = 0;
            retirada.tm_min = 0;
            retirada.tm_sec = 0;
            retirada.tm_isdst = -1;
            mktime(&retirada);
            exibirEmprestimo(*loans, *posicao, isbn, cpf, retirada);
            break;
        case 3:
            adicionarEmprestimo(loans, &books, &users, posicao, posicaoLivros, posicaoUsuarios);
            break;
        case 4:
            alterarEmprestimo(loans, posicao);
            break;
        case 5:
            excluirEmprestimo(loans, posicao);
            break;
        case 6:
            printf("Voltando ao menu principal.\n");
            break;
        default:
            printf("Opção inválida.\n");
        }
    }
}

void alocarDinamicoEmprestimo(Emprestimo **loans)
{
    *loans = (Emprestimo *)malloc(sizeof(Emprestimo));
}

void realocarDinamicoEmprestimo(Emprestimo **loans, int novaQtd)
{
    *loans = (Emprestimo *)realloc(*loans, novaQtd * sizeof(Emprestimo));
}

int buscarEmprestimo(Emprestimo *loans, int *posicao, char isbn[], char cpf[], struct tm retirada)
{
    for (int i = 0; i < *posicao; i++)
    {
        if (strcmp(isbn, loans[i].isbnLivro) == 0 &&
            strcmp(cpf, loans[i].cpfPessoa) == 0 &&
            retirada.tm_mday == loans[i].dataRetirada.tm_mday &&
            retirada.tm_mon == loans[i].dataRetirada.tm_mon &&
            retirada.tm_year == loans[i].dataRetirada.tm_year)
        {
            return i;
        }
    }
    return -1;
}

void adicionarEmprestimo(Emprestimo **loans, Livro **books, Usuario **users, int *posicao, int posicaoLivros, int posicaoUsuarios)
{
    char isbn[15], cpf[15];
    struct tm retirada;
    int i, j, k;

    printf("\nDigite o ISBN do empréstimo [15]: ");
    fgets(isbn, sizeof(isbn), stdin);
    isbn[strcspn(isbn, "\n")] = '\0';
    j = buscaLivro(*books, &posicaoLivros, isbn);

    printf("Digite o CPF do empréstimo [15]: ");
    fgets(cpf, sizeof(cpf), stdin);
    cpf[strcspn(cpf, "\n")] = '\0';
    k = buscaUsuario(*users, &posicaoUsuarios, cpf);

    time_t now = time(NULL);
    retirada = *localtime(&now);

    i = buscarEmprestimo(*loans, posicao, isbn, cpf, retirada);

    if ((i < 0) && (j >= 0) && (k >= 0))
    {
        realocarDinamicoEmprestimo(loans, *posicao + 1);

        strcpy((*loans)[*posicao].isbnLivro, isbn);
        strcpy((*loans)[*posicao].cpfPessoa, cpf);

        (*loans)[*posicao].dataRetirada = retirada;

        struct tm devolucao = retirada;
        devolucao.tm_mday += 14;
        mktime(&devolucao); 

        (*loans)[*posicao].dataDevolucao = devolucao;
        (*loans)[*posicao].valorMultaDiaria = 0.0;

        (*posicao)++;

        printf("Empréstimo registrado com sucesso!\n");
    }
    else
    {
        printf("Empréstimo já registrado ou CPF/ISBN inválidos!\n");
    }
}

void alterarEmprestimo(Emprestimo **loans, int *posicao)
{
    char isbn[15], cpf[15], dataStr[11];
    struct tm retirada;
    int i;

    printf("\nDigite o ISBN do empréstimo [15]: ");
    fgets(isbn, sizeof(isbn), stdin);
    isbn[strcspn(isbn, "\n")] = '\0';

    printf("Digite o CPF do empréstimo [15]: ");
    fgets(cpf, sizeof(cpf), stdin);
    cpf[strcspn(cpf, "\n")] = '\0';

    printf("Digite a data da retirada (formato dd/mm/aaaa) ex: 01/01/2001: ");
    fgets(dataStr, sizeof(dataStr), stdin);
    dataStr[strcspn(dataStr, "\n")] = '\0';

    int dia, mes, ano;
    if (sscanf(dataStr, "%d/%d/%d", &dia, &mes, &ano) != 3)
    {
        printf("Data inválida!\n");
        return;
    }

    retirada.tm_mday = dia;
    retirada.tm_mon = mes - 1;
    retirada.tm_year = ano - 1900;
    retirada.tm_hour = 0;
    retirada.tm_min = 0;
    retirada.tm_sec = 0;
    retirada.tm_isdst = -1;
    mktime(&retirada);

    i = buscarEmprestimo(*loans, posicao, isbn, cpf, retirada);

    if (i >= 0)
    {
        int opcao;
        printf("\nEmpréstimo encontrado. O que deseja alterar?\n");
        printf("1. Data de Devolução\n2. Valor da Multa Diária\n");
        printf("Digite a opção: ");
        scanf("%d", &opcao);
        getchar();

        switch (opcao)
        {
        case 1:
            printf("Nova data de devolução (dd/mm/aaaa) ex: 01/01/2001: ");
            fgets(dataStr, sizeof(dataStr), stdin);
            dataStr[strcspn(dataStr, "\n")] = '\0';

            if (sscanf(dataStr, "%d/%d/%d", &dia, &mes, &ano) == 3)
            {
                struct tm devolucao;
                devolucao.tm_mday = dia;
                devolucao.tm_mon = mes - 1;
                devolucao.tm_year = ano - 1900;
                devolucao.tm_hour = 0;
                devolucao.tm_min = 0;
                devolucao.tm_sec = 0;
                devolucao.tm_isdst = -1;
                mktime(&devolucao);

                (*loans)[i].dataDevolucao = devolucao;
                printf("Data de devolução atualizada com sucesso!\n");
            }
            else
            {
                printf("Data inválida!\n");
            }
            break;

        case 2:
            printf("Novo valor da multa diária: ");
            scanf("%f", &(*loans)[i].valorMultaDiaria);
            getchar();
            printf("Valor da multa diária atualizado com sucesso!\n");
            break;

        default:
            printf("Opção inválida.\n");
        }
    }
    else
    {
        printf("Empréstimo não encontrado!\n");
    }
}

void excluirEmprestimo(Emprestimo **loans, int *posicao)
{
    char isbn[15], cpf[15], dataStr[11];
    struct tm retirada;
    int i;

    printf("\nDigite o ISBN do empréstimo [15]: ");
    fgets(isbn, sizeof(isbn), stdin);
    isbn[strcspn(isbn, "\n")] = '\0';

    printf("Digite o CPF do empréstimo [15]: ");
    fgets(cpf, sizeof(cpf), stdin);
    cpf[strcspn(cpf, "\n")] = '\0';

    printf("Digite a data da retirada (formato dd/mm/aaaa): ");
    fgets(dataStr, sizeof(dataStr), stdin);
    dataStr[strcspn(dataStr, "\n")] = '\0';

    int dia, mes, ano;
    if (sscanf(dataStr, "%d/%d/%d", &dia, &mes, &ano) != 3)
    {
        printf("Data inválida!\n");
        return;
    }

    retirada.tm_mday = dia;
    retirada.tm_mon = mes - 1;
    retirada.tm_year = ano - 1900;
    retirada.tm_hour = 0;
    retirada.tm_min = 0;
    retirada.tm_sec = 0;
    retirada.tm_isdst = -1;
    mktime(&retirada);

    i = buscarEmprestimo(*loans, posicao, isbn, cpf, retirada);

    if (i >= 0)
    {
        printf("Empréstimo excluído com sucesso!\n");

        for (int j = i; j < *posicao - 1; j++)
        {
            (*loans)[j] = (*loans)[j + 1];
        }

        realocarDinamicoEmprestimo(loans, *posicao - 1);
        (*posicao)--;
    }
    else
    {
        printf("Emprestimo não cadastrado! Retornando ao menu");
    }
}

void listarTodosEmprestimos(Emprestimo loans[], int qtd)
{
    if (qtd > 0)
    {
        printf("\nTODOS OS EMPRÉSTIMOS:\n");
        for (int i = 0; i < qtd; i++)
        {
            printf("\nEmpréstimo %d:", i + 1);
            printf("\nCPF: %s", loans[i].cpfPessoa);
            printf("\nISBN: %s", loans[i].isbnLivro);
            printf("\nData de retirada: %02d/%02d/%04d", loans[i].dataRetirada.tm_mday, loans[i].dataRetirada.tm_mon + 1, loans[i].dataRetirada.tm_year + 1900);
            printf("\nData de devolução: %02d/%02d/%04d", loans[i].dataDevolucao.tm_mday, loans[i].dataDevolucao.tm_mon + 1, loans[i].dataDevolucao.tm_year + 1900);
            printf("\nValor da multa diária: %.2f\n", loans[i].valorMultaDiaria);
        }
    }
    else
    {
        printf("Nenhum empréstimo registrado!\n");
    }
}

void exibirEmprestimo(Emprestimo loans[], int qtd, char isbn[], char cpf[], struct tm retirada)
{
    int quantidade, i;

    i = buscarEmprestimo(loans, &qtd, isbn, cpf, retirada);

    if (qtd > 0)
    {
        if (i >= 0)
        {
            printf("\nEmpréstimo %d:", i + 1);
            printf("\nCPF: %s", loans[i].cpfPessoa);
            printf("\nISBN: %s", loans[i].isbnLivro);
            printf("\nData de retirada: %02d/%02d/%04d", loans[i].dataRetirada.tm_mday, loans[i].dataRetirada.tm_mon + 1, loans[i].dataRetirada.tm_year + 1900);
            printf("\nData de devolução: %02d/%02d/%04d", loans[i].dataDevolucao.tm_mday, loans[i].dataDevolucao.tm_mon + 1, loans[i].dataDevolucao.tm_year + 1900);
            printf("\nValor da multa diária: %.2f\n", loans[i].valorMultaDiaria);
        }
        else
        {
            printf("Empréstimo não cadastrado! Retornando ao menu\n");
        }
    }
    else
    {
        printf("Nenhum Empréstimo registrado! Retornando ao menu\n");
    }
}

void salvarEmprestimos(Emprestimo *loans, int qtd)
{
    FILE *f = fopen("emprestimos.bin", "wb");
    if (f == NULL)
        return;

    fwrite(&qtd, sizeof(int), 1, f);
    fwrite(loans, sizeof(Emprestimo), qtd, f);
    fclose(f);
}

int carregarEmprestimos(Emprestimo **loans)
{
    FILE *f = fopen("emprestimos.bin", "rb");
    if (f == NULL)
        return 0;

    int qtd;
    fread(&qtd, sizeof(int), 1, f);

    *loans = (Emprestimo *)malloc(qtd * sizeof(Emprestimo));

    fread(*loans, sizeof(Emprestimo), qtd, f);
    fclose(f);
    return qtd;
}