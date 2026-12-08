#include <ncurses.h>
#include <stdio.h>
#include <string.h>
#include "jogo.h"

// Carrega o mapa
int carregarMapa(const char *nomeArquivo, Jogo *j) {
    char linha[MAX_COLUNAS + 1]; // colunas + \0
    int l, c;
    FILE *arq;

    arq = fopen(nomeArquivo, "r");
    if (arq == NULL) {
        strcpy(j->mensagem, "arquivo nao encontrado");
        return 0;
    }

    // le os numeros do inicio do arquivo
    fscanf(arq, "%d %d", &j->linhas, &j->colunas); //8 linhas e 16 colunas
    fscanf(arq, "%d %d", &j->energia, &j->minimoCristais); //começa com 40 de energia e 2 cristais pra vencer

    // le o mapa, uma linha por vez
    for (l = 0; l < j->linhas; l++) {
        fscanf(arq, "%s", linha);

        for (c = 0; c < j->colunas; c++) {
            j->mapa[l][c] = linha[c];

            // guarda a posicao do P e deixa a casa livre
            if (linha[c] == 'P') {
                j->linhaJ = l;
                j->colunaJ = c;
                j->mapa[l][c] = '.';
            }
        }
    }

    fclose(arq);
    return 1;
}

// Retorna 1 se o mapa e o aviso cabem no terminal
int telaCabe(const Jogo *j) {
    int linhasTerminal, colunasTerminal;
    int largura = LARGURA_AVISO;

    if (j->colunas > largura) {
        largura = j->colunas;
    }

    getmaxyx(stdscr, linhasTerminal, colunasTerminal);

    return linhasTerminal >= j->linhas + LINHAS_AVISO &&
           colunasTerminal >= largura;
}

// Desenha o mapa, um caractere por vez.
void desenharMapa(const Jogo *j) {
    int l, c;

    clear();
    for (l = 0; l < j->linhas; l++) {
        for (c = 0; c < j->colunas; c++) {
            mvaddch(l, c, j->mapa[l][c]);
        }
    }
    mvaddch(j->linhaJ, j->colunaJ, 'P');
    mvprintw(j->linhas + 1, 0, "Setas: mover   Q: sair");
    mvprintw(j->linhas + 3, 0, "Folego: %d Cristais: %d/%d Turnos: %d", j->energia, j->cristais, j->minimoCristais, j->turnos);
    mvprintw(j->linhas + 4, 0, "%s", j->mensagem);


    refresh();
}
