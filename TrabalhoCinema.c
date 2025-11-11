#include <stdio.h>
#include <stdlib.h>
#include <conio.h>
#include <windows.h>

#define LINHAS 6
#define COLUNAS 8
#define PRECO_INTEIRA 30.0
#define PRECO_MEIA 15.0
#define EMPRESA "Cinema"

void gotoxy(int x, int y) {
    COORD coord;
    coord.X = x;
    coord.Y = y;
    SetConsoleCursorPosition(GetStdHandle(STD_OUTPUT_HANDLE), coord);
}

void mostrarTela(int sala[LINHAS][COLUNAS]) {
    system("cls");
    printf("========== %s ==========\n", EMPRESA);

    printf("    ");
    for (int j = 0; j < COLUNAS; j++) {
        printf("%2d ", j + 1);
    }
    printf("\n");

    for (int i = 0; i < LINHAS; i++) {
        printf("%c | ", 'A' + i);
        for (int j = 0; j < COLUNAS; j++) {
            switch (sala[i][j]) {
                case 0: printf("[ ] "); break;
                case 1: printf("[M] "); break;
                case 2: printf("[I] "); break;
                case 3: printf("[P] "); break;
            }
        }
        if (i == 0) printf(" <- Fileira PCD");
        printf("\n");
    }
}

void reservarPoltrona(int sala[LINHAS][COLUNAS]) {
    char fileira;
    int coluna, tipo;
    mostrarTela(sala);
    printf("\nDigite a fileira (A-F): ");
    scanf(" %c", &fileira);
    printf("Digite a coluna (1-%d): ", COLUNAS);
    scanf("%d", &coluna);

    int i = fileira - 'A';
    int j = coluna - 1;

    if (i < 0 || i >= LINHAS || j < 0 || j >= COLUNAS) {
        printf("\nPosição inválida!\n");
        getch();
        return;
    }

    if (sala[i][j] != 0) {
        printf("\nEssa poltrona já está ocupada.\n");
        getch();
        return;
    }

    if (i == 0) {
        sala[i][j] = 3;
        printf("\nPoltrona reservada para PCD.\n");
    } else {
        printf("\nTipo de ingresso:\n1 - Inteira (R$%.2f)\n2 - Meia (R$%.2f)\n> ", PRECO_INTEIRA, PRECO_MEIA);
        scanf("%d", &tipo);
        if (tipo == 1) sala[i][j] = 2;
        else sala[i][j] = 1;
        printf("\nReserva feita com sucesso.\n");
    }
    getch();
}

void cancelarReserva(int sala[LINHAS][COLUNAS]) {
    char fileira;
    int coluna;
    mostrarTela(sala);
    printf("\nDigite a fileira (A-F): ");
    scanf(" %c", &fileira);
    printf("Digite a coluna (1-%d): ", COLUNAS);
    scanf("%d", &coluna);

    int i = fileira - 'A';
    int j = coluna - 1;

    if (i < 0 || i >= LINHAS || j < 0 || j >= COLUNAS) {
        printf("\nPosição inválida!\n");
        getch();
        return;
    }

    if (sala[i][j] == 0) {
        printf("\nEssa poltrona já está livre.\n");
    } else {
        sala[i][j] = 0;
        printf("\nReserva cancelada.\n");
    }
    getch();
}

void listarSimples(int sala[LINHAS][COLUNAS]) {
    int ocupadas = 0, livres = 0, pcd = 0;

    for (int i = 0; i < LINHAS; i++) {
        for (int j = 0; j < COLUNAS; j++) {
            if (sala[i][j] != 0) ocupadas++;
            if (sala[i][j] == 3) pcd++;
        }
    }

    livres = LINHAS * COLUNAS - ocupadas;

    system("cls");
    printf("===== LISTAGEM SIMPLES =====\n\n");
    printf("Total de poltronas: %d\n", LINHAS * COLUNAS);
    printf("Ocupadas: %d\n", ocupadas);
    printf("Livres:   %d\n", livres);
    printf("Reservadas PCD: %d\n\n", pcd);

    printf("Gráfico:\n");
    printf("Ocupadas: ");
    for (int i = 0; i < ocupadas; i++) printf("|");
    printf("\nLivres:   ");
    for (int i = 0; i < livres; i++) printf("|");
    printf("\n");
    getch();
}

void listarDetalhada(int sala[LINHAS][COLUNAS]) {
    int inteiras = 0, meias = 0, pcd = 0;
    double total = 0;

    for (int i = 0; i < LINHAS; i++) {
        for (int j = 0; j < COLUNAS; j++) {
            switch (sala[i][j]) {
                case 1: meias++; total += PRECO_MEIA; break;
                case 2: inteiras++; total += PRECO_INTEIRA; break;
                case 3: pcd++; break;
            }
        }
    }

    system("cls");
    printf("===== LISTAGEM DETALHADA =====\n\n");
    printf("Ingressos inteiros: %d (R$%.2f)\n", inteiras, inteiras * PRECO_INTEIRA);
    printf("Ingressos meia:     %d (R$%.2f)\n", meias, meias * PRECO_MEIA);
    printf("Reservas PCD:       %d (R$0.00)\n", pcd);
    printf("-----------------------------------\n");
    printf("Total de ingressos vendidos: %d\n", inteiras + meias + pcd);
    printf("Faturamento total: R$%.2f\n\n", total);

    printf("Gráfico de vendas:\n");
    printf("Inteiras: ");
    for (int i = 0; i < inteiras; i++) printf("|");
    printf("\nMeias:    ");
    for (int i = 0; i < meias; i++) printf("|");
    printf("\nPCD:      ");
    for (int i = 0; i < pcd; i++) printf("|");
    printf("\n");
    getch();
}

int main() {
    int sala[LINHAS][COLUNAS] = {0};
    int opcao;

    do {
        system("cls");
        mostrarTela(sala);
        printf("\n\n1 - Reservar poltrona");
        printf("\n2 - Cancelar reserva");
        printf("\n3 - Listagem simples");
        printf("\n4 - Listagem detalhada");
        printf("\n0 - Sair");
        printf("\n\nEscolha: ");
        scanf("%d", &opcao);

        switch (opcao) {
            case 1: reservarPoltrona(sala); break;
            case 2: cancelarReserva(sala); break;
            case 3: listarSimples(sala); break;
            case 4: listarDetalhada(sala); break;
            case 0: printf("\nEncerrando o sistema...\n"); break;
            default: printf("\nOpção inválida!\n"); getch();
        }
    } while (opcao != 0);

    return 0;
}
