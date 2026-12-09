#include <ncurses.h>
#include <stdio.h>
#include <string.h>
#include "jogo.h"

// Carrega o mapa. Retorna 0 se houver erro (o motivo fica em j->mensagem)
int carregarMapa(const char *nomeArquivo, Jogo *j) {
    char linha[MAX_COLUNAS + 1]; // colunas + \0
    int totalP = 0, totalS = 0, totalC = 0; // quantos P, S e C o mapa tem
    int l, c;
    FILE *arq;

    arq = fopen(nomeArquivo, "r");
    if (arq == NULL) {
        strcpy(j->mensagem, "arquivo nao encontrado");
        return 0;
    }

    // le os numeros do inicio do arquivo
    fscanf(arq, "%d %d", &j->linhas, &j->colunas); //8 linhas e 16 colunas
    fscanf(arq, "%d %d", &j->energia, &j->minimoCristais); //comeca com 40 de energia e 2 cristais pra vencer

    // confere se os numeros fazem sentido
    if (j->linhas < MIN_LINHAS || j->linhas > MAX_LINHAS ||
        j->colunas < MIN_COLUNAS || j->colunas > MAX_COLUNAS ||
        j->energia <= 0 || j->minimoCristais < 0) {
        strcpy(j->mensagem, "numeros do inicio do arquivo invalidos");
        fclose(arq);
        return 0;
    }

    // le o mapa, uma linha por vez
    for (l = 0; l < j->linhas; l++) {
        // se faltar linha ou ela tiver o tamanho errado, da erro
        if (fscanf(arq, "%40s", linha) != 1 || (int)strlen(linha) != j->colunas) {
            strcpy(j->mensagem, "linha do mapa faltando ou com tamanho errado");
            fclose(arq);
            return 0;
        }

        for (c = 0; c < j->colunas; c++) {
            // strchr procura o simbolo na lista de simbolos permitidos
            if (strchr(".#CRAEPS", linha[c]) == NULL) {
                strcpy(j->mensagem, "simbolo desconhecido no mapa");
                fclose(arq);
                return 0;
            }

            j->mapa[l][c] = linha[c];

            // guarda a posicao do P e deixa a casa livre
            if (linha[c] == 'P') {
                totalP++;
                j->linhaJ = l;
                j->colunaJ = c;
                j->mapa[l][c] = '.';
            }
            if (linha[c] == 'S') {
                totalS++;
            }
            if (linha[c] == 'C') {
                totalC++;
            }
        }
    }

    fclose(arq);

    // so da para conferir depois de ler o mapa inteiro
    if (totalP != 1 || totalS != 1) {
        strcpy(j->mensagem, "o mapa deve ter exatamente um P e um S");
        return 0;
    }
    if (j->minimoCristais > totalC) {
        strcpy(j->mensagem, "minimo de cristais maior que o total do mapa");
        return 0;
    }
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
