#include <stdio.h>

#define TAM_TABULEIRO 10
#define TAM_HABILIDADE 5

// Função para imprimir o tabuleiro na tela
void imprimirTabuleiro(int tabuleiro[TAM_TABULEIRO][TAM_TABULEIRO]) {
    printf("\n=== TABULEIRO ===\n");
    for (int i = 0; i < TAM_TABULEIRO; i++) {
        for (int j = 0; j < TAM_TABULEIRO; j++) {
            if (tabuleiro[i][j] == 0)
                printf(" ~ ");   // Água
            else if (tabuleiro[i][j] == 3)
                printf(" N ");   // Navio
            else if (tabuleiro[i][j] == 5)
                printf(" * ");   // Área afetada por habilidade
        }
        printf("\n");
    }
}

// Função que sobrepõe a matriz da habilidade ao tabuleiro
void aplicarHabilidade(int tabuleiro[TAM_TABULEIRO][TAM_TABULEIRO],
                       int habilidade[TAM_HABILIDADE][TAM_HABILIDADE],
                       int origemLinha, int origemColuna) {
    int centro = TAM_HABILIDADE / 2;

    for (int i = 0; i < TAM_HABILIDADE; i++) {
        for (int j = 0; j < TAM_HABILIDADE; j++) {
            if (habilidade[i][j] == 1) {
                // Calcula a posição correspondente no tabuleiro
                int linhaTab = origemLinha - centro + i;
                int colunaTab = origemColuna - centro + j;

                // Garante que não ultrapasse os limites do tabuleiro
                if (linhaTab >= 0 && linhaTab < TAM_TABULEIRO &&
                    colunaTab >= 0 && colunaTab < TAM_TABULEIRO) {
                    // Marca as posições afetadas (sem apagar navios)
                    if (tabuleiro[linhaTab][colunaTab] != 3)
                        tabuleiro[linhaTab][colunaTab] = 5;
                }
            }
        }
    }
}

// Cria habilidade em forma de CONE (origem no topo, expandindo para baixo)
void criarHabilidadeCone(int habilidade[TAM_HABILIDADE][TAM_HABILIDADE]) {
    for (int i = 0; i < TAM_HABILIDADE; i++) {
        for (int j = 0; j < TAM_HABILIDADE; j++) {
            habilidade[i][j] = 0;
        }
    }

    for (int i = 0; i < TAM_HABILIDADE; i++) {
        int inicio = TAM_HABILIDADE / 2 - i;
        int fim = TAM_HABILIDADE / 2 + i;
        for (int j = 0; j < TAM_HABILIDADE; j++) {
            if (j >= inicio && j <= fim && i >= 0)
                habilidade[i][j] = 1;
        }
    }
}

// Cria habilidade em forma de CRUZ (origem no centro)
void criarHabilidadeCruz(int habilidade[TAM_HABILIDADE][TAM_HABILIDADE]) {
    for (int i = 0; i < TAM_HABILIDADE; i++) {
        for (int j = 0; j < TAM_HABILIDADE; j++) {
            if (i == TAM_HABILIDADE / 2 || j == TAM_HABILIDADE / 2)
                habilidade[i][j] = 1;
            else
                habilidade[i][j] = 0;
        }
    }
}

// Cria habilidade em forma de LOSANGO (origem no centro)
void criarHabilidadeLosango(int habilidade[TAM_HABILIDADE][TAM_HABILIDADE]) {
    int centro = TAM_HABILIDADE / 2;

    for (int i = 0; i < TAM_HABILIDADE; i++) {
        for (int j = 0; j < TAM_HABILIDADE; j++) {
            if (abs(i - centro) + abs(j - centro) <= centro)
                habilidade[i][j] = 1;
            else
                habilidade[i][j] = 0;
        }
    }
}

int main() {
    int tabuleiro[TAM_TABULEIRO][TAM_TABULEIRO];
    int cone[TAM_HABILIDADE][TAM_HABILIDADE];
    int cruz[TAM_HABILIDADE][TAM_HABILIDADE];
    int losango[TAM_HABILIDADE][TAM_HABILIDADE];

    // 1️⃣ Inicializa o tabuleiro com água (0)
    for (int i = 0; i < TAM_TABULEIRO; i++) {
        for (int j = 0; j < TAM_TABULEIRO; j++) {
            tabuleiro[i][j] = 0;
        }
    }

    // 2️⃣ Coloca alguns navios fixos (valor 3)
    tabuleiro[2][3] = 3;
    tabuleiro[2][4] = 3;
    tabuleiro[2][5] = 3;
    tabuleiro[5][5] = 3;
    tabuleiro[6][5] = 3;

    // 3️⃣ Cria as habilidades
    criarHabilidadeCone(cone);
    criarHabilidadeCruz(cruz);
    criarHabilidadeLosango(losango);

    // 4️⃣ Aplica as habilidades em pontos diferentes do tabuleiro
    aplicarHabilidade(tabuleiro, cone, 2, 2);      // Cone no canto superior esquerdo
    aplicarHabilidade(tabuleiro, cruz, 5, 5);      // Cruz no centro
    aplicarHabilidade(tabuleiro, losango, 8, 7);   // Losango na parte inferior

    // 5️⃣ Exibe o tabuleiro final com tudo aplicado
    imprimirTabuleiro(tabuleiro);

    printf("\nLegenda:\n");
    printf("~ = Água (0)\n");
    printf("N = Navio (3)\n");
    printf("* = Área afetada por habilidade (5)\n");

    return 0;
}