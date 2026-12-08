#include <ncurses.h>
#include <stdio.h>
#include <string.h>
#include "jogo.h"

int main(void) {
    Jogo jogo;
    int tecla = 0;
    int moveu = 0;
    int resultado = EM_ANDAMENTO;
    int jogarNovamente = 0;
    int fase = 1;            // numero do mapa atual
    char arquivo[40];        // nome do arquivo, ex: mapas/mapa1.txt
    initscr();
    cbreak();
    noecho();
    keypad(stdscr, TRUE);
    curs_set(0);
do{
    sprintf(arquivo, "mapas/mapa%d.txt", fase);
    if (!carregarMapa(arquivo, &jogo)) {
        endwin();
        printf("Erro ao carregar %s: %s.\n", arquivo, jogo.mensagem);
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
    resultado = EM_ANDAMENTO; //redefini��o de variaveis para in�cio de jogo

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

            // pegou todos os cristais: tenta carregar o proximo mapa
            if (jogo.cristais >= jogo.minimoCristais) {
                sprintf(arquivo, "mapas/mapa%d.txt", fase + 1);
                if (carregarMapa(arquivo, &jogo)) {
                    fase++;
                    jogo.cristais = 0;
                    sprintf(jogo.mensagem, "Mapa %d carregado!", fase);
                } else {
                    resultado = VITORIA; // nao ha proximo mapa: zerou o jogo
                }
            }

                if(resultado == EM_ANDAMENTO && jogo.energia <= 0){
                    resultado = DERROTA;
                }
            }else if (moveu == 0){
            strcpy(jogo.mensagem, "Movimento invalido!");
           }
        }
    } while(resultado == EM_ANDAMENTO);

        jogarNovamente = mostrarFimDeJogo(&jogo, resultado); //recebe 0 se n�o quiser jogar

    fase = 1; // recomeca pelo primeiro mapa
    } while(jogarNovamente); //enquanto jogar novamente for != 0, ele executa o joggo todo dnv
    endwin();
    return 0;
}
