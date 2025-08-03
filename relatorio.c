#include <stdio.h>
#include <time.h>
#include <string.h>
#include "relatorio.h"
#include "menu.h"
#include "structs.h"

void relatorios(Usuario *users, int qtdUsers, Livro *books, int qtdBooks, Emprestimo *loans, int qtdLoans)
{
    int opcao = 0;

    while (opcao != 4)
    {
        printf("\n\n-----------------------------------MENU RELATÓRIOS-----------------------------------\n");
        submenuRelatorios(); 
        printf("Digite a opção: ");
        scanf("%d", &opcao);
        getchar(); 

        switch (opcao)
        {
        case 1:
            relatorioUsuariosMaisDeXAnos(users, qtdUsers);
            break;
        case 2:
            relatorioLivrosMaisDeXAutores(books, qtdBooks);
            break;
        case 3:
            relatorioEmprestimosEntreDatas(loans, qtdLoans, users, qtdUsers, books, qtdBooks);
            break;
        case 4:
            printf("Voltando ao menu principal.\n");
            break;
        default:
            printf("Opção inválida.\n");
        }
    }
}

void relatorioUsuariosMaisDeXAnos(Usuario *users, int qtdUsuarios)
{
    int x, achou = 0;
    printf("Digite a idade mínima: ");
    scanf("%d", &x);
    getchar();

    FILE *arquivo = fopen("relatorio_usuarios.txt", "a");
    if (!arquivo)
    {
        printf("Erro ao abrir arquivo de relatório de usuários.\n");
        return;
    }

    time_t t = time(NULL);
    struct tm *hoje = localtime(&t);

    fprintf(arquivo, "\n--- RELATÓRIO DE USUÁRIOS COM MAIS DE %d ANOS ---\n", x);
    for (int i = 0; i < qtdUsuarios; i++)
    {
        int idade = hoje->tm_year - users[i].dataNascimento.tm_year;

        if ((hoje->tm_mon < users[i].dataNascimento.tm_mon) ||
            (hoje->tm_mon == users[i].dataNascimento.tm_mon && hoje->tm_mday < users[i].dataNascimento.tm_mday))
        {
            idade--;
        }

        if (idade > x)
        {
            achou = 1;
            printf("\n--- Usuário %d ---\n", i + 1);
            fprintf(arquivo, "\n--- Usuário %d ---\n", i + 1);

            printf("Nome: %s", users[i].nome);
            fprintf(arquivo, "Nome: %s", users[i].nome);

            printf("CPF: %s\n", users[i].cpf);
            fprintf(arquivo, "CPF: %s\n", users[i].cpf);

            printf("Rua: %s", users[i].rua);
            fprintf(arquivo, "Rua: %s", users[i].rua);

            printf("Número: %d\n", users[i].numero);
            fprintf(arquivo, "Número: %d\n", users[i].numero);

            printf("CEP: %s", users[i].cep);
            fprintf(arquivo, "CEP: %s", users[i].cep);

            printf("Data de Nascimento: %02d/%02d/%04d\n",
                   users[i].dataNascimento.tm_mday,
                   users[i].dataNascimento.tm_mon + 1,
                   users[i].dataNascimento.tm_year + 1900);
            fprintf(arquivo, "Data de Nascimento: %02d/%02d/%04d\n",
                    users[i].dataNascimento.tm_mday,
                    users[i].dataNascimento.tm_mon + 1,
                    users[i].dataNascimento.tm_year + 1900);

            printf("Profissão: %s", users[i].profissao);
            fprintf(arquivo, "Profissão: %s", users[i].profissao);

            for (int j = 0; j < 3; j++)
            {
                if (strlen(users[i].emails[j]) > 1)
                {
                    printf("Email %d: %s\n", j + 1, users[i].emails[j]);
                    fprintf(arquivo, "Email %d: %s\n", j + 1, users[i].emails[j]);
                }
            }

            for (int j = 0; j < 3; j++)
            {
                if (strlen(users[i].telefones[j]) > 1)
                {
                    printf("Telefone %d: %s\n", j + 1, users[i].telefones[j]);
                    fprintf(arquivo, "Telefone %d: %s\n", j + 1, users[i].telefones[j]);
                }
            }
        }
    }

    if (!achou)
    {
        printf("Nenhum usuário com mais de %d anos foi encontrado.\n", x);
        fprintf(arquivo, "Nenhum usuário com mais de %d anos foi encontrado.\n", x);
    }

    fclose(arquivo);
}

void relatorioLivrosMaisDeXAutores(Livro *books, int qtdLivros)
{
    int x, achou = 0;
    printf("Digite o número mínimo de autores: ");
    scanf("%d", &x);
    getchar();

    FILE *arquivo = fopen("relatorio_livros.txt", "a");
    if (!arquivo)
    {
        printf("Erro ao abrir arquivo de relatório de livros.\n");
        return;
    }

    fprintf(arquivo, "\n--- RELATÓRIO DE LIVROS COM MAIS DE %d AUTORES ---\n", x);
    for (int i = 0; i < qtdLivros; i++)
    {
        int contadorAutores = 0;
        for (int j = 0; j < 5; j++)
        {
            if (strlen(books[i].autores[j]) > 0)
            {
                contadorAutores++;
            }
        }

        if (contadorAutores > x)
        {
            achou = 1;
            printf("\n--- Livro %d ---\n", i + 1);
            fprintf(arquivo, "\n--- Livro %d ---\n", i + 1);

            printf("Título: %s\n", books[i].titulo);
            fprintf(arquivo, "Título: %s\n", books[i].titulo);

            printf("ISBN: %s\n", books[i].isbn);
            fprintf(arquivo, "ISBN: %s\n", books[i].isbn);

            printf("Número de páginas: %d\n", books[i].numPaginas);
            fprintf(arquivo, "Número de páginas: %d\n", books[i].numPaginas);

            printf("Gêneros:\n");
            fprintf(arquivo, "Gêneros:\n");
            for (int j = 0; j < 5; j++)
            {
                if (strlen(books[i].genero[j]) > 0)
                {
                    printf(" - %s\n", books[i].genero[j]);
                    fprintf(arquivo, " - %s\n", books[i].genero[j]);
                }
            }

            printf("Autores:\n");
            fprintf(arquivo, "Autores:\n");
            for (int j = 0; j < 5; j++)
            {
                if (strlen(books[i].autores[j]) > 0)
                {
                    printf(" - %s\n", books[i].autores[j]);
                    fprintf(arquivo, " - %s\n", books[i].autores[j]);
                }
            }
        }
    }

    if (!achou)
    {
        printf("Nenhum livro com mais de %d autores foi encontrado.\n", x);
        fprintf(arquivo, "Nenhum livro com mais de %d autores foi encontrado.\n", x);
    }

    fclose(arquivo);
}

int estaEntre(struct tm d, struct tm inicio, struct tm fim)
{
    time_t t_d = mktime(&d);
    time_t t_ini = mktime(&inicio);
    time_t t_fim = mktime(&fim);
    return (difftime(t_d, t_ini) >= 0 && difftime(t_d, t_fim) <= 0);
}

void relatorioEmprestimosEntreDatas(Emprestimo *emprestimos, int qtdEmprestimos, Usuario *usuarios, int qtdUsuarios, Livro *livros, int qtdLivros)
{
    char dataInicioStr[11], dataFimStr[11];
    int dia1, mes1, ano1, dia2, mes2, ano2;
    struct tm inicio = {0}, fim = {0};

    printf("Digite a data inicial (dd/mm/aaaa) ex: 01/01/2001: ");
    fgets(dataInicioStr, sizeof(dataInicioStr), stdin);
    sscanf(dataInicioStr, "%d/%d/%d", &dia1, &mes1, &ano1);
    getchar();
    inicio.tm_mday = dia1;
    inicio.tm_mon = mes1 - 1;
    inicio.tm_year = ano1 - 1900;

    printf("Digite a data final (dd/mm/aaaa) ex: 01/01/2001: ");
    fgets(dataFimStr, sizeof(dataFimStr), stdin);
    sscanf(dataFimStr, "%d/%d/%d", &dia2, &mes2, &ano2);
    getchar();
    fim.tm_mday = dia2;
    fim.tm_mon = mes2 - 1;
    fim.tm_year = ano2 - 1900;

    FILE *arquivo = fopen("relatorio_emprestimos.txt", "a");
    if (!arquivo)
    {
        printf("Erro ao abrir arquivo de relatório de empréstimos.\n");
        return;
    }

    fprintf(arquivo, "\n--- RELATÓRIO DE EMPRÉSTIMOS ENTRE %02d/%02d/%04d E %02d/%02d/%04d ---\n",
            dia1, mes1, ano1, dia2, mes2, ano2);

    int achou = 0;
    for (int i = 0; i < qtdEmprestimos; i++)
    {
        if (estaEntre(emprestimos[i].dataDevolucao, inicio, fim))
        {
            achou = 1;
            Usuario *u = NULL;
            Livro *l = NULL;

            for (int j = 0; j < qtdUsuarios; j++)
                if (strcmp(usuarios[j].cpf, emprestimos[i].cpfPessoa) == 0)
                    u = &usuarios[j];

            for (int j = 0; j < qtdLivros; j++)
                if (strcmp(livros[j].isbn, emprestimos[i].isbnLivro) == 0)
                    l = &livros[j];

            printf("\n--- Empréstimo %d ---\n", i + 1);
            fprintf(arquivo, "\n--- Empréstimo %d ---\n", i + 1);

            if (u)
            {
                printf("CPF: %s\n", u->cpf);
                printf("Nome: %s", u->nome);
                fprintf(arquivo, "CPF: %s\n", u->cpf);
                fprintf(arquivo, "Nome: %s", u->nome);
            }
            if (l)
            {
                printf("ISBN: %s\n", l->isbn);
                printf("Título: %s\n", l->titulo);
                fprintf(arquivo, "ISBN: %s\n", l->isbn);
                fprintf(arquivo, "Título: %s\n", l->titulo);
            }

            printf("Data de retirada: %02d/%02d/%04d\n",
                   emprestimos[i].dataRetirada.tm_mday,
                   emprestimos[i].dataRetirada.tm_mon + 1,
                   emprestimos[i].dataRetirada.tm_year + 1900);
            fprintf(arquivo, "Data de retirada: %02d/%02d/%04d\n",
                    emprestimos[i].dataRetirada.tm_mday,
                    emprestimos[i].dataRetirada.tm_mon + 1,
                    emprestimos[i].dataRetirada.tm_year + 1900);

            printf("Data de devolução: %02d/%02d/%04d\n",
                   emprestimos[i].dataDevolucao.tm_mday,
                   emprestimos[i].dataDevolucao.tm_mon + 1,
                   emprestimos[i].dataDevolucao.tm_year + 1900);
            fprintf(arquivo, "Data de devolução: %02d/%02d/%04d\n",
                    emprestimos[i].dataDevolucao.tm_mday,
                    emprestimos[i].dataDevolucao.tm_mon + 1,
                    emprestimos[i].dataDevolucao.tm_year + 1900);

            printf("Multa diária: R$ %.2f\n", emprestimos[i].valorMultaDiaria);
            fprintf(arquivo, "Multa diária: R$ %.2f\n", emprestimos[i].valorMultaDiaria);
        }
    }

    if (!achou)
    {
        printf("Nenhum empréstimo encontrado no intervalo de datas informado.\n");
        fprintf(arquivo, "Nenhum empréstimo encontrado no intervalo de datas informado.\n");
    }

    fclose(arquivo);
}