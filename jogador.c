#include <ncurses.h>
#include "jogo.h"

int movimentoValido(const Jogo *j, int novaLinha, int novaColuna){

    if(novaLinha >= 0 && novaLinha < j->linhas && novaColuna >= 0 && novaColuna < j->colunas && j->mapa[novaLinha][novaColuna] != '#'){
        return 1;
    }
    return 0;
}

int moverJogador(Jogo *j, int tecla){

        int novaLinha = j->linhaJ;
        int novaColuna = j->colunaJ;
        switch(tecla){
            case KEY_UP:
                novaLinha--;
            break;
            case KEY_DOWN:
                novaLinha++;
            break;
            case KEY_LEFT:
                novaColuna--;
            break;
            case KEY_RIGHT:
                novaColuna++;
            break;
            default:
                return -1;
        }

        if(movimentoValido(j, novaLinha, novaColuna) == 1){
            j->linhaJ = novaLinha;
            j->colunaJ = novaColuna;
            return 1;
        } else {
            return 0;
        }

}
