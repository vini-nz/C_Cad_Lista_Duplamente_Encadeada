/* Autor.....: Vinicius Barbosa 
   Data.....: 24/09/2025
   Objetivo.: Sistema de cadastro de funcionarios
*/

#include <stdio.h>
#include <windows.h>
#include <stdlib.h>
#include <string.h>

// Funções de exibição na tela
void gotoxy(int x, int y) {
    COORD coord;
    coord.X = (short)x;
    coord.Y = (short)y;
    SetConsoleCursorPosition(GetStdHandle(STD_OUTPUT_HANDLE), coord);
}

void tela() {
    int l;
    system("color 0a");
    system("cls");
    for (l = 1; l < 25; l++)
    {
        gotoxy(01, l);
        printf("|");
        gotoxy(80, l);
        printf("|");
    }

    gotoxy(01, 01);
    printf("+------------------------------------------------------------------------------+");
    gotoxy(01, 04);
    printf("+------------------------------------------------------------------------------+");
    gotoxy(01, 22);
    printf("+------------------------------------------------------------------------------+");
    gotoxy(01, 24);
    printf("+------------------------------------------------------------------------------+");

    gotoxy(03, 02);
    printf("UNICV - Vinicius Barbosa");
    gotoxy(62, 02);
    printf("Estrutura de Dados");
    gotoxy(66, 03);
    printf("Prof. Rodney");
    gotoxy(02, 23);
    printf("MSG.: ");
}

void telaCadastro(){
    gotoxy(10, 6);
    printf("1 - Codigo: ");
    gotoxy(10, 8);
    printf("2 - Nome: ");
    gotoxy(10, 10);
    printf("3 - Endereco: ");
    gotoxy(10, 12);
    printf("4 - Cargo: ");
    gotoxy(10, 14);
    printf("5 - Data de admissao: ");
    gotoxy(10, 16);
    printf("6 - Telefone: ");
    gotoxy(10, 18);
    printf("7 - Salario: ");
}

void menuPincipal(){
    tela();
    gotoxy(30, 03);
    printf("MENU PRINCIPAL");

    gotoxy(14, 8);
    printf("1 - Cadastrar");
    gotoxy(14, 10);
    printf("2 - Remover");
    gotoxy(14, 12);
    printf("3 - Alteracao do Cadastro de Funcionario");
    gotoxy(14, 14);
    printf("4 - Consultar Funcionario");
    gotoxy(14, 16);
    printf("0 - Sair do Programa");
}

// Estrutura do funcionario
typedef struct
{
    int codigo;
    char nome[50];
    char endereco[50];
    char cargo[50];
    char dt_admissao[50];
    char telefone[50];
    float salario;
} reg_funcionario;

typedef struct TipoItem *TipoApontador;

typedef struct TipoItem
{
    TipoApontador anterior;
    reg_funcionario conteudo;
    TipoApontador proximo;
} TipoItem;

typedef struct
{
    TipoApontador Primeiro;
    TipoApontador Ultimo;
} TipoLista;

//inicializa a lista
void inicializaLista(TipoLista *L) {
    L->Primeiro = NULL;
    L->Ultimo = NULL;
}

// PERSISTÊNCIA

// carregar o arquivo
void le_arquivo(TipoLista *L){
    FILE *file;
    reg_funcionario func;
    TipoApontador novo;

    file = fopen("funcionarios.dat", "rb");
    if (file == NULL) {
        gotoxy(10, 23);
        printf("Erro ao abrir o arquivo!");
        return;
    }
    else {
        while (fread(&func, sizeof(reg_funcionario), 1, file)) {
            novo = (TipoApontador) malloc(sizeof(TipoItem));
            if (novo == NULL) {
                gotoxy(10, 23);
                printf("Erro: memoria insuficiente!");
                fclose(file);
                return;
            }
            novo->conteudo = func;
            novo->proximo = NULL;

            if (L->Primeiro == NULL) {
                L->Primeiro = novo;
                L->Ultimo = novo;
                novo->anterior = NULL;
            } else {
                novo->anterior = L->Ultimo;
                L->Ultimo->proximo = novo;
                L->Ultimo = novo;
            }
        }
    }

    fclose(file);
}

// salvar arquivo
void salvar_arquivo(TipoLista *L) {
    FILE *file;
    TipoApontador aux = L->Primeiro;

    file = fopen("funcionarios.dat", "wb");
    if (file == NULL) return;

    while (aux != NULL) {
        fwrite(&aux->conteudo, sizeof(reg_funcionario), 1, file);
        aux = aux->proximo;
    }

    fclose(file);
}


// FUNÇÕES DA CADASTRO

// cadastra final
void cadastrarFinal(TipoLista *L) {
    char resp;

    do {
        tela();
        gotoxy(15, 03);
        printf("CADASTRO DE FUNCIONARIO - FINAL DA LISTA");

        TipoApontador novo = (TipoApontador) malloc(sizeof(TipoItem)); // nó em que serao armazenados os dados
        if (novo == NULL) {
            gotoxy(10, 23);
            printf("Erro: memoria insuficiente!");
            return;
        }
        
        telaCadastro();

        // Leitura dos dados
        gotoxy(22, 6);
        scanf("%d", &novo->conteudo.codigo);

        gotoxy(20, 8);
        fgets(novo->conteudo.nome, 50, stdin);
        fgets(novo->conteudo.nome, 50, stdin);
        novo->conteudo.nome[strcspn(novo->conteudo.nome, "\n")] = 0;

        gotoxy(24, 10);
        fgets(novo->conteudo.endereco, 50, stdin);
        novo->conteudo.endereco[strcspn(novo->conteudo.endereco, "\n")] = 0;

        gotoxy(23, 12);
        fgets(novo->conteudo.cargo, 50, stdin);
        novo->conteudo.cargo[strcspn(novo->conteudo.cargo, "\n")] = 0;

        gotoxy(32, 14);
        fgets(novo->conteudo.dt_admissao, 50, stdin);
        novo->conteudo.dt_admissao[strcspn(novo->conteudo.dt_admissao, "\n")] = 0;

        gotoxy(24, 16);
        fgets(novo->conteudo.telefone, 50, stdin);
        novo->conteudo.telefone[strcspn(novo->conteudo.telefone, "\n")] = 0;

        gotoxy(23, 18);
        scanf("%f", &novo->conteudo.salario);

        // Confirmacao antes de salvar
        do {
            gotoxy(8, 23);
            printf("Confirma cadastro (S/N)? ");
            scanf(" %c", &resp);

            if (resp == 'S' || resp == 's') {
                novo->proximo = NULL; // como sera inserido no final, o proximo sera NULL (estará aterrado).

                if (L->Primeiro == NULL) {
                    L->Primeiro = novo; // se a lista estiver vazia, o primeiro sera o novo.
                    L->Ultimo = novo; // o ultimo tambem sera o novo.
                    novo->anterior = NULL; // o anterior do novo sera NULL, pois ele sera o primeiro.
                } else {
                    novo->anterior = L->Ultimo; // o anterior do novo sera o ultimo da lista atual (oque antes era o novo).
                    L->Ultimo->proximo = novo; // se não estiver vazia, o proximo do ultimo (atual), será o novo.
                    L->Ultimo = novo; // atualiza o ultimo da lista, o ultimo sera o novo.
                }

                gotoxy(24, 21);
                printf("Funcionario cadastrado com sucesso!");
            } else if (resp == 'N' || resp == 'n') {
                free(novo); // libera a memoria alocada para o novo, pois o cadastro foi cancelado.
                gotoxy(24, 21);
                printf("Cadastro cancelado!");
            } else {
                gotoxy(62, 23);
                printf("Opcao invalida!");
            }
        } while (resp != 'S' && resp != 's' && resp != 'N' && resp != 'n');

        // Pergunta se deseja cadastrar mais um
        gotoxy(8, 23);
        printf("Deseja cadastrar outro (S/N)? ");
        scanf(" %c", &resp);

    } while (resp == 'S' || resp == 's');
}

//cadastra inicio
void cadastrarInicio(TipoLista *L) {
    char resp;

    do {
        tela();
        gotoxy(15, 03);
        printf("CADASTRO DE FUNCIONARIO - INICIO DA LISTA");

        TipoApontador novo = (TipoApontador) malloc(sizeof(TipoItem)); // nó em que serao armazenados os dados
        if (novo == NULL) {
            gotoxy(10, 23);
            printf("Erro: memoria insuficiente!");
            return;
        }

        telaCadastro();

        // Leitura de dados
        // Leitura dos dados
        gotoxy(22, 6);
        scanf("%d", &novo->conteudo.codigo);

        gotoxy(20, 8);
        fgets(novo->conteudo.nome, 50, stdin);
        fgets(novo->conteudo.nome, 50, stdin);
        novo->conteudo.nome[strcspn(novo->conteudo.nome, "\n")] = 0;

        gotoxy(24, 10);
        fgets(novo->conteudo.endereco, 50, stdin);
        novo->conteudo.endereco[strcspn(novo->conteudo.endereco, "\n")] = 0;

        gotoxy(23, 12);
        fgets(novo->conteudo.cargo, 50, stdin);
        novo->conteudo.cargo[strcspn(novo->conteudo.cargo, "\n")] = 0;

        gotoxy(32, 14);
        fgets(novo->conteudo.dt_admissao, 50, stdin);
        novo->conteudo.dt_admissao[strcspn(novo->conteudo.dt_admissao, "\n")] = 0;

        gotoxy(24, 16);
        fgets(novo->conteudo.telefone, 50, stdin);
        novo->conteudo.telefone[strcspn(novo->conteudo.telefone, "\n")] = 0;

        gotoxy(23, 18);
        scanf("%f", &novo->conteudo.salario);

        // Confirmacao antes de salvar
        do {
            gotoxy(8, 23);
            printf("Confirma cadastro (S/N)? ");
            scanf(" %c", &resp);

            if (resp == 'S' || resp == 's') {
                // L referese-se a lista atual
                novo->anterior = NULL; // como sera inserido no inicio, o anterior sera NULL (aterrado).

                if (L->Primeiro == NULL) {
                    L->Primeiro = novo;
                    L->Ultimo = novo;
                    novo->proximo = NULL; // o proximo do novo sera NULL, pois ele sera o unico elemento da lista.
                } else {
                    novo->proximo = L->Primeiro; // o proximo do novo sera o primeiro da lista atual (oque antes era o novo).
                    L->Primeiro->anterior = novo; // o anterior do primeiro (atual), sera o novo.
                    L->Primeiro = novo;
                }

                gotoxy(24, 21);
                printf("Funcionario cadastrado com sucesso!");
            } else if (resp == 'N' || resp == 'n') {
                free(novo);
                gotoxy(24, 21);
                printf("Cadastro cancelado!");
            } else {
                gotoxy(62, 23);
                printf("Opcao invalida!");
            }
        } while (resp != 'S' && resp != 's' && resp != 'N' && resp != 'n');

        // Pergunta se deseja cadastrar mais um
        gotoxy(8, 23);
        printf("Deseja cadastrar outro (S/N)? ");
        scanf(" %c", &resp);

    } while (resp == 'S' || resp == 's');
}

//cadastra posição
void cadastrarPosicao(TipoLista *L) {
    char resp;
    int posicao, i= 1, qtd;

    do {
        tela();
        gotoxy(15, 03);
        printf("CADASTRO DE FUNCIONARIO - POR POSICAO");

        gotoxy(10, 5);
        printf("Informe a posicao que deseja incluir o usuario: ");
        scanf("%d", &posicao);

        qtd = contador(L);

        // valida posicao
        if (posicao <= 1) { // se for <= 1 cad inicio 
            cadastrarInicio(L);
            return;
        } else if (posicao > qtd) { // se for > qtd cad final
            cadastrarFinal(L);
            return;
        }

        TipoApontador novo = (TipoApontador) malloc(sizeof(TipoItem));
        
        if (novo == NULL) {
            gotoxy(10, 23);
            printf("Erro: memoria insuficiente!");
            return;
        }

        telaCadastro();

        // Leitura dos dados
        gotoxy(22, 6);
        scanf("%d", &novo->conteudo.codigo);

        gotoxy(20, 8);
        fgets(novo->conteudo.nome, 50, stdin);
        fgets(novo->conteudo.nome, 50, stdin);
        novo->conteudo.nome[strcspn(novo->conteudo.nome, "\n")] = 0;

        gotoxy(24, 10);
        fgets(novo->conteudo.endereco, 50, stdin);
        novo->conteudo.endereco[strcspn(novo->conteudo.endereco, "\n")] = 0;

        gotoxy(23, 12);
        fgets(novo->conteudo.cargo, 50, stdin);
        novo->conteudo.cargo[strcspn(novo->conteudo.cargo, "\n")] = 0;

        gotoxy(32, 14);
        fgets(novo->conteudo.dt_admissao, 50, stdin);
        novo->conteudo.dt_admissao[strcspn(novo->conteudo.dt_admissao, "\n")] = 0;

        gotoxy(24, 16);
        fgets(novo->conteudo.telefone, 50, stdin);
        novo->conteudo.telefone[strcspn(novo->conteudo.telefone, "\n")] = 0;

        gotoxy(23, 18);
        scanf("%f", &novo->conteudo.salario);

        
        do {
            gotoxy(8, 23);
            printf("Confirma cadastro (S/N)? ");
            scanf(" %c", &resp);

            if (resp == 'S' || resp == 's') {
                TipoApontador aux = L->Primeiro;
                while (aux != NULL && i < posicao - 1) { // percorre a lista ate a posicao anterior a que deseja inserir
                    aux = aux->proximo;
                    i++;
                }
                novo->proximo = aux->proximo; // o proximo do novo sera o proximo do aux
                novo->anterior = aux; // o anterior do novo sera o aux
                if (aux->proximo != NULL) {
                    aux->proximo->anterior = novo; // o anterior do proximo do aux sera o novo
                } else {
                    L->Ultimo = novo; // se o aux for o ultimo, atualiza o ultimo da lista
                }
                aux->proximo = novo; // proximo do aux sera o novo 

                gotoxy(24, 21);
                printf("Funcionario cadastrado com sucesso!");
            } else if (resp == 'N' || resp == 'n') {
                free(novo);
                gotoxy(24, 21);
                printf("Cadastro cancelado!");
            } else {
                gotoxy(62, 23);
                printf("Opcao invalida!");
            }
        } while (resp != 'S' && resp != 's' && resp != 'N' && resp != 'n');

        // Pergunta se deseja cadastrar mais um
        gotoxy(8, 23);
        printf("Deseja cadastrar outro (S/N)? ");
        scanf(" %c", &resp);

    } while (resp == 'S' || resp == 's');
}


// FUNÇÕES DE REMOVER

// remover inicio
void removerInicio(TipoLista *L) {
    char resp;

    if (L->Primeiro == NULL) {
        tela();
        gotoxy(30, 10); printf("Lista vazia!");
        getchar();
        return;
    }

    do {
        tela();
        gotoxy(15, 03);
        printf("REMOVER FUNCIONARIO - INICIO DA LISTA");

        TipoApontador aux = L->Primeiro;

        gotoxy(11, 5);
        printf("Tem certeza que deseja remover o funcionario: ");
        gotoxy(11, 7);
        printf("CODIGO: %d", aux->conteudo.codigo);
        gotoxy(11, 8);
        printf("NOME: %s", aux->conteudo.nome);
        gotoxy(11, 9);
        printf("CARGO: %s", aux->conteudo.cargo);
        gotoxy(07, 23);
        printf("Do inicio da lista? (S-Sim / N-Nao): ");
        scanf(" %c", &resp);


        if (resp == 'S' || resp == 's') {
            if (L->Primeiro == L->Ultimo) { // só um reg
                inicializaLista(L);
            } else {
                L->Primeiro = aux->proximo;
                L->Primeiro->anterior = NULL;
            }
            free(aux);

            tela();
            gotoxy(30, 10); printf("Funcionario removido do inicio!");
            getchar();
        } else if (resp == 'N' || resp == 'n') {
            tela();
            gotoxy(30, 10); printf("REMOCAO CANCELADA!");
            getchar();
            return;
        } else {
            gotoxy(10, 23);
            printf("Opcao invalida! Pressione ENTER para tentar novamente...");
            getchar(); getchar();
        }
    } while (resp != 'S' && resp != 's' && resp != 'N' && resp != 'n');
}

// Remover no final
void removerFinal(TipoLista *L) {
    char resp;

    if (L->Ultimo == NULL) {
        tela();
        gotoxy(30, 10); 
        printf("Lista vazia!");
        getchar();
        return;
    }

    do {
        tela();
        gotoxy(15, 03);
        printf("REMOVER FUNCIONARIO - FINAL DA LISTA");

        TipoApontador aux = L->Ultimo;

        gotoxy(11, 5);
        printf("USUARIO A SER REMOVIDA: ");
        gotoxy(11, 7);
        printf("CODIGO: %d", aux->conteudo.codigo);
        gotoxy(11, 8);
        printf("NOME: %s", aux->conteudo.nome);
        gotoxy(11, 9);
        printf("CARGO: %s", aux->conteudo.cargo);
        gotoxy(07, 23);
        printf("Tem certeza que deseja remover o funcionario do final da lista? (S-Sim / N-Nao): ");
        scanf(" %c", &resp);

        if (resp == 'S' || resp == 's') {
            // Caso a lista tenha só 1 elemento
            if (L->Primeiro == L->Ultimo) {
                TipoItem *ItemExcluir = L->Ultimo;
                inicializaLista(L);
                free(ItemExcluir);
            } else {
                L->Ultimo = aux->anterior;
                L->Ultimo->proximo = NULL;
            }

            free(aux);

            tela();
            gotoxy(30, 10); 
            printf("Funcionario removido do final!");
            getchar();
            return;

        } else if (resp == 'N' || resp == 'n') {
            tela();
            gotoxy(30, 10); 
            printf("REMOCAO CANCELADA!");
            getchar(); 
            return;
        } else {
            gotoxy(10, 23);
            printf("Opcao invalida! Pressione ENTER para tentar novamente...");
            getchar(); getchar();
        }

    } while (resp != 'S' && resp != 's' && resp != 'N' && resp != 'n');
}

// Remover por posição
void removerPosicao(TipoLista *L) {
    char resp;
    int posicao, i = 1;

    if (L->Primeiro == NULL) {
        tela();
        gotoxy(30, 10); 
        printf("Lista vazia!");
        getchar();
        return;
    }

    tela();
    gotoxy(15, 03);
    printf("REMOVER FUNCIONARIO - POR POSICAO");

    gotoxy(10, 5);
    printf("Informe a posicao que deseja remover: ");
    scanf("%d", &posicao);

    TipoApontador aux = L->Primeiro;

    // percorre até a posição desejada
    while (aux != NULL && i < posicao) {
        aux = aux->proximo;
        i++;
    }

    if (aux == NULL) {
        tela();
        gotoxy(30, 10); 
        printf("Posicao invalida!");
        getchar(); 
        return;
    }

    // Confirmação
    tela();
    gotoxy(15, 03);
    printf("REMOVER FUNCIONARIO - POSICAO %d", posicao);
    gotoxy(11, 6);
    printf("Codigo: %d", aux->conteudo.codigo);
    gotoxy(11, 7);
    printf("Nome: %s", aux->conteudo.nome);
    gotoxy(11, 8);
    printf("Cargo: %s", aux->conteudo.cargo);

    gotoxy(07, 23);
    printf("Confirma remocao? (S/N): ");
    scanf(" %c", &resp);

    if (resp == 'S' || resp == 's') {
        // Caso seja o primeiro
        if (aux == L->Primeiro) {
            L->Primeiro = aux->proximo;
            if (L->Primeiro != NULL) 
                L->Primeiro->anterior = NULL;
            else 
                L->Ultimo = NULL; // lista ficou vazia
        }
        // Caso seja o último
        else if (aux == L->Ultimo) {
            L->Ultimo = aux->anterior;
            if (L->Ultimo != NULL) 
                L->Ultimo->proximo = NULL;
            else 
                L->Primeiro = NULL; // lista ficou vazia
        }
        // Caso seja um elemento no meio
        else {
            aux->anterior->proximo = aux->proximo;
            aux->proximo->anterior = aux->anterior;
        }

        free(aux);

        tela();
        gotoxy(30, 10); 
        printf("Funcionario removido da posicao %d!", posicao);
        getchar();
    } else {
        tela();
        gotoxy(30, 10); 
        printf("Remocao cancelada!");
        getchar();
    }
}


// Alterar funcionário pelo código
void alterarFuncionario(TipoLista *L) {
    if (L->Primeiro == NULL) {
        tela();
        gotoxy(30, 10);
        printf("Lista vazia!");
        getchar();
        getchar();
        return;
    }
    int codigo, opcao;
    tela();
    gotoxy(10, 6);
    printf("Digite o codigo do funcionario: ");
    scanf("%d", &codigo);
    TipoApontador aux = L->Primeiro;
    while (aux != NULL && aux->conteudo.codigo != codigo) {
        aux = aux->proximo;
    }
    if (aux == NULL) {
        gotoxy(10, 10);
        printf("FUNCIONARIO NAO ENCONTRADO!");
        getchar();
        getchar();
        return;
    }
    do {
        tela();
        gotoxy(15, 03);
        printf("ALTERAR FUNCIONARIO - CODIGO %d", codigo);
        gotoxy(10, 6);
        printf("1 - Nome: %s", aux->conteudo.nome);
        gotoxy(10, 7);
        printf("2 - Endereco: %s", aux->conteudo.endereco);
        gotoxy(10, 8);
        printf("3 - Cargo: %s", aux->conteudo.cargo);
        gotoxy(10, 9);
        printf("4 - Data admissao: %s", aux->conteudo.dt_admissao);
        gotoxy(10, 10);
        printf("5 - Telefone: %s", aux->conteudo.telefone);
        gotoxy(10, 11);
        printf("6 - Salario: %.2f", aux->conteudo.salario);
        gotoxy(10, 12);
        printf("7 - Voltar");
        gotoxy(10, 14);
        printf("Digite a opcao: ");
        scanf("%d", &opcao);
        getchar();
        switch (opcao) {
            case 1:
                gotoxy(10, 16);
                printf("Novo nome: ");
                fgets(aux->conteudo.nome, 50, stdin);
                aux->conteudo.nome[strcspn(aux->conteudo.nome, "\n")] = 0;
                break;
            case 2:
                gotoxy(10, 16);
                printf("Novo endereco: ");
                fgets(aux->conteudo.endereco, 50, stdin);
                aux->conteudo.endereco[strcspn(aux->conteudo.endereco, "\n")] = 0;
                break;
            case 3:
                gotoxy(10, 16);
                printf("Novo cargo: ");
                fgets(aux->conteudo.cargo, 50, stdin);
                aux->conteudo.cargo[strcspn(aux->conteudo.cargo, "\n")] = 0;
                break;
            case 4:
                gotoxy(10, 16);
                printf("Nova data admissao: ");
                fgets(aux->conteudo.dt_admissao, 50, stdin);
                aux->conteudo.dt_admissao[strcspn(aux->conteudo.dt_admissao, "\n")] = 0;
                break;
            case 5:
                gotoxy(10, 16);
                printf("Novo telefone: ");
                fgets(aux->conteudo.telefone, 50, stdin);
                aux->conteudo.telefone[strcspn(aux->conteudo.telefone, "\n")] = 0;
                break;
            case 6:
                gotoxy(10, 16);
                printf("Novo salario: ");
                scanf("%f", &aux->conteudo.salario);
                break;
            case 7:
                break;
            default:
                gotoxy(10, 18);
                printf("Opcao invalida!");
                getchar();
                getchar();
        }
    } while (opcao != 7);
}

// conta cada registro na lista
int contador(TipoLista *L) {
    int count = 0;
    TipoApontador aux = L->Primeiro;

    while (aux != NULL) {
        count++;
        aux = aux->proximo;
    }
    return count;
}


// FUNÇÕES PARA CONSULTAR

// ordena reg por codigo
void ordena_codigo(TipoLista *L)
{
    TipoApontador p, r;
    int i, j, quant;
    reg_funcionario aux;

    quant = contador(L);

    p = L->Primeiro;
    for (i = 0; i < quant - 1; i++) {
        r = p->proximo;
        for (j = i + 1; j < quant; j++) {
            if (r != NULL && p->conteudo.codigo > r->conteudo.codigo) {
                aux = p->conteudo;
                p->conteudo = r->conteudo;
                r->conteudo = aux;
            }
            r = r->proximo; // avança r
        }
        p = p->proximo; // avança p
    }
}

// ordena reg por codigo
void ordena_nome(TipoLista *L)
{
    TipoApontador p, r;
    int i, j, quant;
    reg_funcionario aux;

    quant = contador(L);

    p = L->Primeiro;
    for (i = 0; i < quant - 1; i++) {
        r = p->proximo;
        for (j = i + 1; j < quant; j++) {
            if (r != NULL && strcmp (p->conteudo.nome, r->conteudo.nome) > 0) {
                aux = p->conteudo;
                p->conteudo = r->conteudo;
                r->conteudo = aux;
            }
            r = r->proximo; // avança r
        }
        p = p->proximo; // avança p
    }
}

// Listar todos os funcionarios
void consultaFuncionarios(TipoLista *L) {
    tela();
    gotoxy(30, 3); 
    printf("LISTA DE FUNCIONARIOS");

    TipoApontador aux = L->Primeiro;
    int linha = 8, count = 0;

    // Cabeçalho
    gotoxy(2, 5);
    printf("+------+----------------------+-----------------+--------------+------------+");
    gotoxy(2, 6);
    printf("| COD  | NOME FUNCIONARIO     | CARGO           | DATA ADM.    |   SALARIO  |");
    gotoxy(2, 7);
    printf("+------+----------------------+-----------------+--------------+------------+");

    // Listagem
    while (aux != NULL) {
        gotoxy(2, linha++);
        printf("| %-4d | %-20s | %-15s | %-12s | %10.2f |",
               aux->conteudo.codigo,
               aux->conteudo.nome,
               aux->conteudo.cargo,
               aux->conteudo.dt_admissao,
               aux->conteudo.salario);

        gotoxy(2, linha++);
        printf("+------+----------------------+-----------------+--------------+------------+");

        aux = aux->proximo;
        count++;

        // Se passar de 15 registros, pausa
        if (count % 15 == 0) {
            gotoxy(7, 23);
            printf("Pressione ENTER para continuar...");
            getchar(); getchar();
            tela();
            linha = 8;

            // Reimprime cabeçalho
            gotoxy(2, 5);
            printf("+------+----------------------+-----------------+--------------+------------+");
            gotoxy(2, 6);
            printf("| COD  | NOME FUNCIONARIO     | CARGO           | DATA ADM.    |   SALARIO  |");
            gotoxy(2, 7);
            printf("+------+----------------------+-----------------+--------------+------------+");
        }
    }

    gotoxy(7, 23);
    printf("Fim da lista. Pressione ENTER...");
    getchar(); getchar();
}

// Consultar funcionário por código
void consultaFuncionarioPorCodigo(TipoLista *L) {
    int codigo;
    if (L->Primeiro == NULL) {
        gotoxy(34, 5);
        printf("Lista vazia!");
        return;
    }

    system("cls");
    tela();
    gotoxy(30, 3);
    printf("CONSULTA POR CODIGO");
    gotoxy(30, 5);
    printf("Digite o codigo do funcionario: ");
    scanf("%d", &codigo);
    getchar(); // consome o ENTER

    TipoApontador aux = L->Primeiro;
    while (aux != NULL && aux->conteudo.codigo != codigo) {
        aux = aux->proximo;
    }

    if (aux == NULL) {
        gotoxy(34, 7);
        printf("Codigo %d inexistente!", codigo);
        gotoxy(7, 23);
        printf("Pressione ENTER para continuar...");
        getchar();
        return;
    }

    tela();
    gotoxy(30, 3);
    printf("DADOS DO FUNCIONARIO");
    telaCadastro();

    gotoxy(22, 6);
    printf("%d", aux->conteudo.codigo);
    gotoxy(20, 8);
    printf("%s", aux->conteudo.nome);
    gotoxy(24, 10);
    printf("%s", aux->conteudo.endereco);
    gotoxy(21, 12);
    printf("%s", aux->conteudo.cargo);
    gotoxy(32, 14);
    printf("%s", aux->conteudo.dt_admissao);
    gotoxy(24, 16);
    printf("%s", aux->conteudo.telefone);
    gotoxy(23, 18);
    printf("%.2f", aux->conteudo.salario);
    gotoxy(7, 23);
    printf("Pressione ENTER para continuar...");
    getchar();
}

int main() {
    int opcao;
    int executando = 1;
    TipoLista L;
    inicializaLista(&L);
    
    le_arquivo(&L);
    
    do {
        menuPincipal();

        gotoxy(07, 23);
        printf("Digite sua opcao: ");
        scanf("%d", &opcao);

        switch (opcao) {
            case 1:
                system("cls");
                tela();

                gotoxy(30, 03);
                printf("MENU DE CADASTROS");

                gotoxy(14, 8);
                printf("1 - Cadastrar Funcionario no Final da Lista");
                gotoxy(14, 9);
                printf("2 - Cadastrar Funcionario no Inicio da Lista");
                gotoxy(14, 10);
                printf("3 - Cadastrar Funcionario em uma Posicao da Lista");
                gotoxy(14, 11);
                printf("4 - VOLTAR AO MENU PRINCIPAL");

                gotoxy(07, 23);
                printf("Digite sua opcao: ");
                scanf("%d", &opcao);

                switch (opcao) {
                    case 1:
                        cadastrarFinal(&L);
                        break;
                    case 2:
                        cadastrarInicio(&L);
                        break;
                    case 3:
                        cadastrarPosicao(&L);
                        break;
                    case 4:
                        break;
                    default:
                        break;
                }
                break;
            case 2:
                system("cls");
                tela();

                gotoxy(14, 8);
                printf("1 - Remover Funcionario no Final da Lista");
                gotoxy(14, 9);
                printf("2 - Remover Funcionario no Inicio da Lista");
                gotoxy(14, 10);
                printf("3 - Remover Funcionario em uma Posicao da Lista");
                gotoxy(14, 11);
                printf("4 - VOLTAR AO MENU PRINCIPAL");

                gotoxy(07, 23);
                printf("Digite sua opcao: ");
                scanf("%d", &opcao);

                switch (opcao) {
                    case 1:
                        removerFinal(&L);
                        break;
                    case 2:
                        removerInicio(&L);
                        break;
                    case 3:
                        removerPosicao(&L);
                        break;
                    case 4:
                        break;
                    default:
                        break;
                }
                break;
            case 3:
                alterarFuncionario(&L);
                break;
            case 4:
                system("cls");
                tela();

                gotoxy(14, 8);
                printf("1 - Consultar Funcionario por Codigo");
                gotoxy(14, 9);
                printf("2 - Listar Todos os Funcionarios");
                gotoxy(14, 10);
                printf("3 - Listar Funcionarios por codigo");
                gotoxy(14, 11);
                printf("4 - Listar Funcionarios por nome");
                gotoxy(14, 12);
                printf("5 - VOLTAR AO MENU PRINCIPAL");

                gotoxy(07, 23);
                printf("Digite sua opcao: ");
                scanf("%d", &opcao);

                switch (opcao) {
                    case 1:
                        consultaFuncionarioPorCodigo(&L);
                        break;
                    case 2:
                        consultaFuncionarios(&L);
                        break;
                    case 3:
                        ordena_codigo(&L);
                        consultaFuncionarios(&L);
                        break;
                    case 4:
                        ordena_nome(&L);
                        consultaFuncionarios(&L);
                        break;
                    case 5:
                        break;
                    default:
                        break;
                }
                break;
            case 0:
                salvar_arquivo(&L);
                executando = 0;
                break;
            default:
                gotoxy(07, 23);
                printf("Opcao invalida! Pressione ENTER...");
                getchar(); getchar();
                break;
        }
    } while (executando);

    return 0;
}