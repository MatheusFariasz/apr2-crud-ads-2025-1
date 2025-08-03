#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include "usuario.h"
#include "menu.h"
#include "structs.h"

void usuarios(Usuario **users, int *posicao)
{
    char cpf[15];
    int opcao = 0;
    while (opcao != 6)
    {
        printf("\n-----------------------------------MENU USUÁRIOS-----------------------------------------\n");
        submenu();
        printf("Digite a opção: ");
        scanf("%d", &opcao);
        getchar();

        switch (opcao)
        {
        case 1:
            listarTodosUsuarios(*users, *posicao);
            break;
        case 2:
            printf("\nDigite o CPF do usuário [15]: ");
            fgets(cpf, 15, stdin);
            cpf[strcspn(cpf, "\n")] = '\0';
            exibirUsuario(*users, *posicao, cpf);
            break;
        case 3:
            adicionarUsuario(users, posicao);
            break;
        case 4:
            alterarUsuario(users, posicao);
            break;
        case 5:
            excluirUsuario(users, posicao);
            break;
        case 6:
            printf("Voltando ao menu principal.\n");
            break;
        default:
            printf("Opção inválida.\n");
        }
    }
}

void alocarDinamicoUsuario(Usuario **users)
{
    *users = (Usuario *)malloc(sizeof(Usuario));
}

void realocarDinamicoUsuario(Usuario **users, int novaQtd)
{
    *users = (Usuario *)realloc(*users, novaQtd * sizeof(Usuario));
}

int buscaUsuario(Usuario *users, int *posicao, char cpf[])
{
    for (int i = 0; i < *posicao; i++)
    {
        if (strcmp(cpf, users[i].cpf) == 0)
        {
            return i;
        }
    }
    return -1;
}

void adicionarUsuario(Usuario **users, int *posicao)
{
    char cpf[15], dataStr[11];
    int qtd, dia, mes, ano, i;

    printf("\nDigite o CPF do usuário [15]: ");
    fgets(cpf, 15, stdin);
    cpf[strcspn(cpf, "\n")] = '\0'; 

    i = buscaUsuario(*users, posicao, cpf);

    if (i < 0)
    {
        realocarDinamicoUsuario(users, *posicao + 1);

        printf("Digite o nome do usuário: ");
        fgets((*users)[*posicao].nome, 50, stdin);

        strcpy((*users)[*posicao].cpf, cpf);

        printf("Digite a rua: ");
        fgets((*users)[*posicao].rua, 100, stdin);

        printf("Digite o número da casa: ");
        scanf("%d", &(*users)[*posicao].numero);
        getchar();

        printf("Digite o CEP: ");
        fgets((*users)[*posicao].cep, 10, stdin);

        int contadorEmail = 0;
        do
        {
            printf("Digite o e-mail %d: ", contadorEmail + 1);
            fgets((*users)[*posicao].emails[contadorEmail], 100, stdin);
            (*users)[*posicao].emails[contadorEmail][strcspn((*users)[*posicao].emails[contadorEmail], "\n")] = '\0';
            contadorEmail++;

            if (contadorEmail < 3)
            {
                char opcao;
                printf("Deseja adicionar mais um e-mail? (s/n): ");
                scanf(" %c", &opcao);
                getchar();
                if (opcao != 's' && opcao != 'S')
                    break;
            }
        } while (contadorEmail < 3);

        int contadorTelefone = 0;
        do
        {
            printf("Digite o telefone %d: ", contadorTelefone + 1);
            fgets((*users)[*posicao].telefones[contadorTelefone], 20, stdin);
            (*users)[*posicao].telefones[contadorTelefone][strcspn((*users)[*posicao].telefones[contadorTelefone], "\n")] = '\0';
            contadorTelefone++;

            if (contadorTelefone < 3)
            {
                char opcao;
                printf("Deseja adicionar mais um telefone? (s/n): ");
                scanf(" %c", &opcao);
                getchar();
                if (opcao != 's' && opcao != 'S')
                    break;
            }
        } while (contadorTelefone < 3);

        printf("Digite a data de nascimento (dd/mm/aaaa) ex: 01/01/2001: ");
        fgets(dataStr, sizeof(dataStr), stdin);
        dataStr[strcspn(dataStr, "\n")] = '\0';

        if (sscanf(dataStr, "%d/%d/%d", &dia, &mes, &ano) != 3)
        {
            printf("Data inválida!\n");
            return;
        }

        (*users)[*posicao].dataNascimento.tm_mday = dia;
        (*users)[*posicao].dataNascimento.tm_mon = mes - 1;
        (*users)[*posicao].dataNascimento.tm_year = ano - 1900;
        (*users)[*posicao].dataNascimento.tm_hour = 0;
        (*users)[*posicao].dataNascimento.tm_min = 0;
        (*users)[*posicao].dataNascimento.tm_sec = 0;
        (*users)[*posicao].dataNascimento.tm_isdst = -1;

        mktime(&(*users)[*posicao].dataNascimento);
        getchar();

        printf("Digite a profissão: ");
        fgets((*users)[*posicao].profissao, 50, stdin);

        (*posicao)++;
    }
    else
    {
        printf("Usuário já cadastrado!\n");
    }
}

void alterarUsuario(Usuario **users, int *posicao)
{
    char cpf[15];
    int i;

    printf("Digite o CPF do usuário a ser alterado: ");
    fgets(cpf, 15, stdin);
    cpf[strcspn(cpf, "\n")] = '\0';

    i = buscaUsuario(*users, posicao, cpf);

    if (i >= 0)
    {
        int opcao;
        printf("\nUsuário encontrado.\n");
        exibirUsuario(*users, *posicao, cpf);

        printf("O que deseja alterar?\n1. Nome\n2. Rua\n3. Número\n4. CEP\n5. Emails\n6. Telefones\n7. Data de Nascimento\n8. Profissão\nDigite a opção: ");
        scanf("%d", &opcao);
        getchar();

        switch (opcao)
        {
        case 1:
            printf("Novo nome: ");
            fgets((*users)[i].nome, 50, stdin);
            break;
        case 2:
            printf("Nova rua: ");
            fgets((*users)[i].rua, 100, stdin);
            break;
        case 3:
            printf("Novo número da casa: ");
            scanf("%d", &(*users)[i].numero);
            getchar();
            break;
        case 4:
            printf("Novo CEP: ");
            fgets((*users)[i].cep, 10, stdin);
            break;
        case 5:
            printf("E-mails cadastrados:\n");
            for (int j = 0; j < 3; j++)
            {
                if ((*users)[i].emails[j][0] != '\0')
                {
                    printf("%d. %s\n", j, (*users)[i].emails[j]);
                }
            }

            printf("Qual e-mail deseja alterar? (0 a 2): ");
            int emailIndex;
            scanf("%d", &emailIndex);
            getchar();

            if (emailIndex >= 0 && emailIndex < 3 && (*users)[i].emails[emailIndex][0] != '\0')
            {
                printf("Novo e-mail %d: ", emailIndex + 1);
                fgets((*users)[i].emails[emailIndex], 100, stdin);
                (*users)[i].emails[emailIndex][strcspn((*users)[i].emails[emailIndex], "\n")] = '\0';
            }
            else
            {
                printf("Índice inválido ou e-mail inexistente.\n");
            }
            break;
        case 6:
            printf("Telefones cadastrados:\n");
            for (int j = 0; j < 3; j++)
            {
                if ((*users)[i].telefones[j][0] != '\0')
                {
                    printf("%d. %s\n", j, (*users)[i].telefones[j]);
                }
            }

            printf("Qual telefone deseja alterar? (0 a 2): ");
            int telefoneIndex;
            scanf("%d", &telefoneIndex);
            getchar();

            if (telefoneIndex >= 0 && telefoneIndex < 3 && (*users)[i].telefones[telefoneIndex][0] != '\0')
            {
                printf("Novo telefone %d: ", telefoneIndex + 1);
                fgets((*users)[i].telefones[telefoneIndex], 20, stdin);
                (*users)[i].telefones[telefoneIndex][strcspn((*users)[i].telefones[telefoneIndex], "\n")] = '\0';
            }
            else
            {
                printf("Índice inválido ou telefone inexistente.\n");
            }
            break;
        case 7:
            char dataStr[11];
            int dia, mes, ano;
            printf("Nova data de nascimento (dd/mm/aaaa) ex: 01/01/2001: ");
            fgets(dataStr, sizeof(dataStr), stdin);
            dataStr[strcspn(dataStr, "\n")] = '\0';

            if (sscanf(dataStr, "%d/%d/%d", &dia, &mes, &ano) != 3)
            {
                printf("Data inválida!\n");
                return;
            }

            (*users)[i].dataNascimento.tm_mday = dia;
            (*users)[i].dataNascimento.tm_mon = mes - 1;
            (*users)[i].dataNascimento.tm_year = ano - 1900;
            (*users)[i].dataNascimento.tm_hour = 0;
            (*users)[i].dataNascimento.tm_min = 0;
            (*users)[i].dataNascimento.tm_sec = 0;
            (*users)[i].dataNascimento.tm_isdst = -1;

            mktime(&(*users)[i].dataNascimento); 
            getchar();
            break;
        case 8:
            printf("Nova profissão: ");
            fgets((*users)[i].profissao, 50, stdin);
            break;
        default:
            printf("Opção inválida!\n");
        }
    }
    else
    {
        printf("Usuário não encontrado!\n");
    }
}

void excluirUsuario(Usuario **users, int *posicao)
{
    char cpf[15];
    int i;

    printf("\nDigite o CPF do usuário [15]: ");
    fgets(cpf, 15, stdin);
    cpf[strcspn(cpf, "\n")] = '\0';

    i = buscaUsuario(*users, posicao, cpf);

    if (i >= 0)
    {
        printf("Usuário com CPF: %s, foi excluido\n", (*users)[i].cpf);

        for (int j = i; j < *posicao - 1; j++)
        {
            (*users)[j] = (*users)[j + 1];
        }

        realocarDinamicoUsuario(users, *posicao - 1);
        (*posicao)--;
        return;
    }
    else
    {
        printf("Usuário não cadastrado! Retornando ao menu");
    }
}

void listarTodosUsuarios(Usuario users[], int qtd)
{
    if (qtd > 0)
    {
        printf("\nTODOS OS USUÁRIOS:\n");
        for (int i = 0; i < qtd; i++)
        {
            printf("\n--- Usuário %d ---", i + 1);
            printf("\nCPF: %s", users[i].cpf);
            printf("\nNome: %s", users[i].nome);
            printf("Rua: %s", users[i].rua);
            printf("Número: %d", users[i].numero);
            printf("\nCEP: %s", users[i].cep);

            printf("Emails:\n");
            for (int j = 0; j < 3; j++)
            {
                if (strlen(users[i].emails[j]) > 1)
                {
                    printf(" - Email %d: %s\n", j + 1, users[i].emails[j]);
                }
            }

            printf("Telefones:\n");
            for (int j = 0; j < 3; j++)
            {
                if (strlen(users[i].telefones[j]) > 1)
                {
                    printf(" - Telefone %d: %s\n", j + 1, users[i].telefones[j]);
                }
            }
            printf("Data de Nascimento: %02d/%02d/%04d\n", users[i].dataNascimento.tm_mday, users[i].dataNascimento.tm_mon + 1, users[i].dataNascimento.tm_year + 1900);
            printf("Profissão: %s\n", users[i].profissao);
        }
    }
    else
    {
        printf("Nenhum usuário registrado! Retornando ao menu\n");
    }
}

void exibirUsuario(Usuario users[], int qtd, char cpf[])
{
    int i;
    i = buscaUsuario(users, &qtd, cpf);
    if (i >= 0)
    {
        printf("--- Usuário ---\n");
        printf("CPF: %s\n", users[i].cpf);
        printf("Nome: %s", users[i].nome);
        printf("Rua: %s", users[i].rua);
        printf("Número: %d\n", users[i].numero);
        printf("CEP: %s", users[i].cep);

        printf("Emails:\n");
        for (int j = 0; j < 3; j++)
        {
            if (strlen(users[i].emails[j]) > 0)
            {
                printf(" - Email %d: %s\n", j + 1, users[i].emails[j]);
            }
        }

        printf("Telefones:\n");
        for (int j = 0; j < 3; j++)
        {
            if (strlen(users[i].telefones[j]) > 1)
            {
                printf(" - Telefone %d: %s\n", j + 1, users[i].telefones[j]);
            }
        }
        printf("\nData de Nascimento: %02d/%02d/%04d\n", users[i].dataNascimento.tm_mday, users[i].dataNascimento.tm_mon + 1, users[i].dataNascimento.tm_year + 1900);
        printf("Profissão: %s\n\n", users[i].profissao);
        return;
    }
    else
    {
        printf("Usuário não cadastrado! Retornando ao menu\n");
    }
}

void salvarUsuarios(Usuario *users, int qtd)
{
    FILE *f = fopen("usuarios.bin", "wb");
    if (f == NULL)
        return;

    fwrite(&qtd, sizeof(int), 1, f);
    fwrite(users, sizeof(Usuario), qtd, f);
    fclose(f);
}

int carregarUsuarios(Usuario **users)
{
    FILE *f = fopen("usuarios.bin", "rb");
    if (f == NULL)
        return 0;

    int qtd;
    fread(&qtd, sizeof(int), 1, f);

    *users = (Usuario *)malloc(qtd * sizeof(Usuario));

    fread(*users, sizeof(Usuario), qtd, f);
    fclose(f);
    return qtd;
}