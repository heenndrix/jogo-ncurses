#include "jogo.h"
#include <ncurses.h>
#include <string.h>

int mostrarFimDeJogo(const Jogo *j, int resultado){
    int tecla = 0;
    clear();
    switch(resultado){
        case VITORIA:
            mvprintw(2, 2, "Parabens! Voce conseguiu escapar!");
        break;
        case DERROTA:
            mvprintw(2, 2, "Derrota! Sua energia acabou! Reiniciar?");
        break;
        case DESISTENCIA:
            mvprintw(2, 2, "Que pena! Desistencia! Reiniciar?");
        break;
        default:
            mvprintw(2, 2, "Que pena! Desistencia! Reiniciar?");

        break;
    }
    //resumo
    mvprintw(4, 2, "Resumo: ");
    mvprintw(5, 2, "Cristais coletados: %d (minimo exigido: %d)", j->cristais, j->minimoCristais);
    mvprintw(6, 2, "Turnos passados: %d, Energia restante: %d", j->turnos, j->energia);
    mvprintw(8, 2, "[R] Jogar novamente   [Q] Sair");
    refresh();
    do {
        tecla = getch();
    } while (tecla != 'r' && tecla != 'R' && tecla != 'q' && tecla != 'Q');

    if (tecla == 'r' || tecla == 'R') {
        return 1;
    }

    return 0;

}

void processarCasa(Jogo *j){

    char casa = j->mapa[j->linhaJ][j->colunaJ];

    switch (casa) {
        case 'C':
            j->cristais++;
            strcpy(j->mensagem, "Voce coletou um cristal!");
            j->mapa[j->linhaJ][j->colunaJ] = '.'; //amanha vou fazer resto dos casos e condicao de vitoria
        break;

        default:
        break;
        }
}
