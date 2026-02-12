#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#define MAX 50

typedef struct {
    int numero;
    char nome[50];
    int dia, ano;
    char mes[15];
    int altura;
    float peso;
    char posicao[30];
    char pe;
} Jogador;

/* ================= FUNCOES AUXILIARES ================= */

void paraMinusculas(char texto[]) {
    for (int i = 0; texto[i] != '\0'; i++) {
        if (texto[i] >= 'A' && texto[i] <= 'Z') {
            texto[i] += 32;
        }
    }
}

void mostrarJogador(Jogador jog) {
    printf("Numero: %d\n", jog.numero);
    printf("Nome: %s\n", jog.nome);
    printf("Data de Nascimento: %d de %s de %d\n", jog.dia, jog.mes, jog.ano);
    printf("Altura: %d cm\n", jog.altura);
    printf("Peso: %.2f Kg\n", jog.peso);
    printf("Posicao: %s\n", jog.posicao);
    printf("Pe Preferencial: %s\n\n", (jog.pe == 'D' || jog.pe == 'd') ? "Destro" : "Canhoto");
}

/* ================= FICHEIRO ================= */

void escreverJogadoresFicheiro(Jogador equipa[], int nrJogadores) {
    FILE *ficheiro = fopen("mainequi.txt", "w");
    if (ficheiro == NULL) {
        printf("Erro ao escrever no ficheiro\n");
        return;
    }

    fprintf(ficheiro, "%d\n", nrJogadores);

    for (int i = 0; i < nrJogadores; i++) {
        fprintf(ficheiro, "%d:%s:%d:%s:%d:%d:%.2f:%s:%c\n",
                equipa[i].numero,
                equipa[i].nome,
                equipa[i].dia,
                equipa[i].mes,
                equipa[i].ano,
                equipa[i].altura,
                equipa[i].peso,
                equipa[i].posicao,
                equipa[i].pe);
    }

    fclose(ficheiro);
}

void lerJogadoresFicheiro(Jogador equipa[], int *nrJogadores) {
    FILE *ficheiro = fopen("mainequi.txt", "r");
    if (ficheiro == NULL) return;

    fscanf(ficheiro, "%d\n", nrJogadores);

    for (int i = 0; i < *nrJogadores; i++) {
        fscanf(ficheiro, "%d:%49[^:]:%d:%14[^:]:%d:%d:%f:%29[^:]:%c\n",
               &equipa[i].numero,
               equipa[i].nome,
               &equipa[i].dia,
               equipa[i].mes,
               &equipa[i].ano,
               &equipa[i].altura,
               &equipa[i].peso,
               equipa[i].posicao,
               &equipa[i].pe);
    }

    fclose(ficheiro);
}

/* ================= FUNCIONALIDADES ================= */

void listarJogadores(Jogador equipa[], int total) {
    if (total == 0) {
        printf("Nao ha jogadores.\n");
        return;
    }

    for (int i = 0; i < total; i++) {
        printf("%d - %s\n", equipa[i].numero, equipa[i].nome);
    }
}

void adicionarJogador(Jogador equipa[], int *total) {
    if (*total >= MAX) {
        printf("Limite de jogadores atingido!\n");
        return;
    }

    Jogador *j = &equipa[*total];

    printf("Numero: ");
    scanf("%d", &j->numero);

    printf("Nome: ");
    getchar();
    fgets(j->nome, 50, stdin);
    j->nome[strcspn(j->nome, "\n")] = '\0';

    printf("Dia nascimento: ");
    scanf("%d", &j->dia);

    printf("Mes nascimento: ");
    getchar();
    fgets(j->mes, 15, stdin);
    j->mes[strcspn(j->mes, "\n")] = '\0';

    printf("Ano nascimento: ");
    scanf("%d", &j->ano);

    printf("Altura (cm): ");
    scanf("%d", &j->altura);

    printf("Peso (kg): ");
    scanf("%f", &j->peso);

    printf("Posicao: ");
    getchar();
    fgets(j->posicao, 30, stdin);
    j->posicao[strcspn(j->posicao, "\n")] = '\0';

    printf("Pe preferencial (D/E): ");
    scanf(" %c", &j->pe);

    (*total)++;
    escreverJogadoresFicheiro(equipa, *total);
    printf("Jogador adicionado com sucesso!\n");
}

void editarJogador(Jogador equipa[], int total) {
    int num, encontrado = 0;

    printf("Numero do jogador a editar: ");
    scanf("%d", &num);

    for (int i = 0; i < total; i++) {
        if (equipa[i].numero == num) {
            Jogador *j = &equipa[i];

            printf("Novo nome: ");
            getchar();
            fgets(j->nome, 50, stdin);
            j->nome[strcspn(j->nome, "\n")] = '\0';

            printf("Novo dia: ");
            scanf("%d", &j->dia);

            printf("Novo mes: ");
            getchar();
            fgets(j->mes, 15, stdin);
            j->mes[strcspn(j->mes, "\n")] = '\0';

            printf("Novo ano: ");
            scanf("%d", &j->ano);

            printf("Nova altura: ");
            scanf("%d", &j->altura);

            printf("Novo peso: ");
            scanf("%f", &j->peso);

            printf("Nova posicao: ");
            getchar();
            fgets(j->posicao, 30, stdin);
            j->posicao[strcspn(j->posicao, "\n")] = '\0';

            printf("Pe preferencial (D/E): ");
            scanf(" %c", &j->pe);

            escreverJogadoresFicheiro(equipa, total);
            printf("Jogador editado com sucesso!\n");
            encontrado = 1;
            break;
        }
    }

    if (!encontrado) {
        printf("Jogador nao encontrado.\n");
    }
}

void removerJogador(Jogador equipa[], int *total) {
    int num, encontrado = 0;

    printf("Numero do jogador a remover: ");
    scanf("%d", &num);

    for (int i = 0; i < *total; i++) {
        if (equipa[i].numero == num) {
            for (int j = i; j < *total - 1; j++) {
                equipa[j] = equipa[j + 1];
            }
            (*total)--;
            escreverJogadoresFicheiro(equipa, *total);
            printf("Jogador removido com sucesso!\n");
            encontrado = 1;
            break;
        }
    }

    if (!encontrado) {
        printf("Jogador nao encontrado.\n");
    }
}

void mostrarDetalhes(Jogador equipa[], int total) {
    int num, encontrado = 0;

    printf("Numero do jogador: ");
    scanf("%d", &num);

    for (int i = 0; i < total; i++) {
        if (equipa[i].numero == num) {
            mostrarJogador(equipa[i]);
            encontrado = 1;
            break;
        }
    }

    if (!encontrado) {
        printf("Jogador nao encontrado.\n");
    }
}

void pesquisarPorPosicao(Jogador equipa[], int total) {
    char posicaoUser[30];
    int encontrados = 0;

    printf("Posicao a pesquisar: ");
    getchar();
    fgets(posicaoUser, 30, stdin);
    posicaoUser[strcspn(posicaoUser, "\n")] = '\0';

    paraMinusculas(posicaoUser);

    for (int i = 0; i < total; i++) {
        char posicaoJogador[30];
        strcpy(posicaoJogador, equipa[i].posicao);
        paraMinusculas(posicaoJogador);

        if (strcmp(posicaoJogador, posicaoUser) == 0) {
            mostrarJogador(equipa[i]);
            encontrados++;
        }
    }

    if (encontrados == 0) {
        printf("Nenhum jogador encontrado nessa posicao.\n");
    }
}

void pesquisarPorPe(Jogador equipa[], int total) {
    int encontrados = 0;
    char pe;

    printf("Qual e o pe que queres ver: (D/E)");
    fflush(stdin);
    getchar();
    scanf("%c",&pe);


    for (int i = 0; i < total; i++) {


        if (equipa[i].pe == pe) {
            mostrarJogador(equipa[i]);
            encontrados++;
        }
    }

    if (encontrados == 0) {
        printf("Nenhum jogador encontrado nessa posicao.\n");
    }
    else{
        printf("%d Jogadores encontrados", encontrados);
    }
}

void ordenarPorCamisola(Jogador equipa[], int total){
     int i, j;
     Jogador temp;
     for (i = 0; i < total - 1; i++) {
        for (j = 0; j < total - i - 1; j++) {
            if (equipa[j].numero > equipa[j + 1].numero) {
                // Troca os elementos
                temp = equipa[j];
                equipa[j] = equipa[j + 1];
                equipa[j + 1] = temp;
            }
        }
    }

    // Exibir o vetor ordenado
    for (i = 0; i < total; i++) {
        mostrarJogador(equipa[i]);
    }

}

/* ================= MAIN ================= */

int main() {
    Jogador equipa[MAX];
    int total = 0;
    int opcao;

    lerJogadoresFicheiro(equipa, &total);

    do {
        printf("\n===== MENU =====\n");
        printf("1. Listar jogadores\n");
        printf("2. Adicionar jogador\n");
        printf("3. Editar jogador\n");
        printf("4. Remover jogador\n");
        printf("5. Mostrar detalhes\n");
        printf("6. Pesquisar por posicao\n");
        printf("7. Pesquisar por pe\n");
        printf("8. Ordenar por camisola\n");
        printf("0. Sair\n");
        printf("Opcao: ");
        scanf("%d", &opcao);

        switch (opcao) {
            case 1: listarJogadores(equipa, total); break;
            case 2: adicionarJogador(equipa, &total); break;
            case 3: editarJogador(equipa, total); break;
            case 4: removerJogador(equipa, &total); break;
            case 5: mostrarDetalhes(equipa, total); break;
            case 6: pesquisarPorPosicao(equipa, total); break;
            case 7: pesquisarPorPe(equipa, total); break;
            case 8: ordenarPorCamisola(equipa, total); break;
            case 0: printf("A sair...\n"); break;
            default: printf("Opcao invalida!\n");
        }

    } while (opcao != 0);

    return 0;
}
