#include <ncurses.h>
#include <stdio.h>
#include "jogo.h"

#define ARQUIVO_MAPA "mapas/mapa1.txt"

int main(void) {
    Jogo jogo;
    int tecla = 0;

    initscr();
    cbreak();
    noecho();
    keypad(stdscr, TRUE);
    curs_set(0);

    if (!carregarMapa(ARQUIVO_MAPA, &jogo)) {
        endwin();
        printf("Erro ao carregar %s: %s.\n", ARQUIVO_MAPA, jogo.mensagem);
        return 1;
    }
    if (!telaCabe(&jogo)) {
        endwin();
        printf("Terminal pequeno. aumente a janela.\n");
        return 1;
    }

    do {

        desenharMapa(&jogo);
        tecla = getch();
        moverJogador(&jogo, tecla);

    } while(tecla != 'q' && tecla != 'Q');

    endwin();
    return 0;
}
