#include <ncurses.h>
#include <stdio.h>
#include "jogo.h"

#define ARQUIVO_MAPA "mapas/mapa1.txt"

int main(void) {
    Jogo jogo;

    initscr();
    cbreak();
    noecho();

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

    desenharMapa(&jogo);
    getch();// remover quando fazer o jogador
    //espera uma tecla antes de fechar

    endwin();
    return 0;
}
