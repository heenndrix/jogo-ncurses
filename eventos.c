#include "jogo.h"
#include <ncurses.h>
#include <string.h>
#include <stdlib.h>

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

        case 'R':
            j->energia = j->energia + 5;
            strcpy(j->mensagem, "Ufa! Mais 5 de energia!");
            j->mapa[j->linhaJ][j->colunaJ] = '.';
        break;

        case 'A':
            j->energia = j->energia - 3;
            if(j->energia < 0){
                j->energia = 0;
            }
            strcpy(j->mensagem, "Armadilha! Menos 3 de energia.");
            j->mapa[j->linhaJ][j->colunaJ] = '.';
        break;

        case 'E': {
            int sorteio = rand() % 3;
            switch(sorteio){
                case 0:
                    j->cristais++;
                    strcpy(j->mensagem, "Evento! Mais um cristal!");
                break;
                case 1:
                    if(j->cristais > 0){
                        j->cristais--;
                        strcpy(j->mensagem, "Evento! Menos um cristal!");
                    } else{
                        strcpy(j->mensagem, "Evento! Nada aconteceu!");
                    }
                break;
                case 2:
                    if(j->minimoCristais > 1){
                        j->minimoCristais--;
                        strcpy(j->mensagem, "Evento! Menos um cristal exigido!");
                    } else{
                        strcpy(j->mensagem, "Evento! Nada aconteceu!");
                    }
                break;
            }
            j->mapa[j->linhaJ][j->colunaJ] = '.';
        break;
        }

        default:
        break;
        }
}

int chegouNaSaida(const Jogo *j){
    return j->mapa[j->linhaJ][j->colunaJ] == 'S'; // retorna 1 se ele ta em S, se nao retorna 0
}

void telaTransicao(const Jogo *j, int fase, int turnosPassados, int energiaPassada, int minimoPassado){
    int s; //contador
    //se tem fase, ele mostra concluida essa e conta ate 3
    for (s = 3; s > 0; s--) {
        clear();
        mvprintw(2, 2, "Fase %d concluida!", fase);
        mvprintw(4, 2, "Resumo: ");
        mvprintw(5, 2, "Cristais coletados: %d (minimo exigido: %d)", j->cristais, minimoPassado);
        mvprintw(6, 2, "Turnos passados: %d, Energia restante: %d", turnosPassados, energiaPassada);
        mvprintw(8, 2, "Proxima fase em %d...", s);
        refresh();
        napms(1000); //demora 1 segundo
    }
    flushinp();
}
