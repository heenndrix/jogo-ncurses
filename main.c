#include <ncurses.h>
#include <stdio.h>
#include <string.h>
#include "jogo.h"

#define ARQUIVO_MAPA "mapas/mapa1.txt"

int main(void) {
    Jogo jogo;
    int tecla = 0;
    int moveu = 0;
    int resultado = EM_ANDAMENTO;
    int jogarNovamente = 0;
    initscr();
    cbreak();
    noecho();
    keypad(stdscr, TRUE);
    curs_set(0);
do{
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

    jogo.cristais = 0;
    jogo.turnos = 0;
    jogo.mensagem[0] = '\0';
    resultado = EM_ANDAMENTO; //redefinição de variaveis para início de jogo

    do {

        desenharMapa(&jogo);
        tecla = getch();
        jogo.mensagem[0] = '\0';
        if(tecla == 'q' || tecla == 'Q'){
            resultado = DESISTENCIA;
        }else {
        moveu = moverJogador(&jogo, tecla);

        if (moveu == 1){
            jogo.energia--;
            jogo.turnos++;
            processarCasa(&jogo); //processa a casa que o jogador caiu (moverjogador atualiza pra onde ele foi)

            // se pegar 3 cristais carrega o mapa 2
            if (jogo.cristais >= 3) {
                carregarMapa("mapas/mapa2.txt", &jogo);
                jogo.cristais = 0;
            }

                if(jogo.energia <= 0){
                    resultado = DERROTA;
                }
            }else if (moveu == 0){
            strcpy(jogo.mensagem, "Movimento invalido!");
           }
        }
    } while(resultado == EM_ANDAMENTO);

        jogarNovamente = mostrarFimDeJogo(&jogo, resultado); //recebe 0 se não quiser jogar

    } while(jogarNovamente); //enquanto jogar novamente for != 0, ele executa o joggo todo dnv
    endwin();
    return 0;
}
