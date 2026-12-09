#include <ncurses.h>
#include <stdio.h>
#include <string.h>
#include <time.h>
#include <stdlib.h>
#include "jogo.h"

#define ARQUIVO_MAPA "mapas/mapa1.txt"

int main(void) {
    Jogo jogo;
    int tecla = 0;
    int moveu = 0;
    int turnosPassados = 0;
    int energiaPassada = 0; //para fim de estatisticas
    int resultado = EM_ANDAMENTO;
    int jogarNovamente = 0;
    initscr();
    srand(time(NULL));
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
        printf("Terminal pequeno. Este mapa precisa de pelo menos %d linhas e %d colunas.\n",
        jogo.linhas + LINHAS_AVISO,
        (jogo.colunas > LARGURA_AVISO) ? jogo.colunas : LARGURA_AVISO);
        return 1;
    }

    jogo.cristais = 0;
    jogo.turnos = 0;
    jogo.mensagem[0] = '\0';
<<<<<<< HEAD
    resultado = EM_ANDAMENTO; //redefinição de variaveis para início de jogo
=======
    resultado = EM_ANDAMENTO; //redefinicao das variavel
>>>>>>> ccfdcc6759accefbfaac7fc3087e6c5abaa14df2

    do {

        desenharMapa(&jogo);
        tecla = getch();
        jogo.mensagem[0] = '\0';
        if(tecla == 'q' || tecla == 'Q'){
            resultado = DESISTENCIA;
        }else {
        moveu = moverJogador(&jogo, tecla);

        if (moveu == 1){ //se ele moveu, faz isso
            jogo.energia--;
            jogo.turnos++;
            processarCasa(&jogo); //processa a casa que o jogador caiu (moverjogador atualiza pra onde ele foi)

<<<<<<< HEAD
            // se pegar 3 cristais carrega o mapa 2
            if (jogo.cristais >= 3) {
                carregarMapa("mapas/mapa2.txt", &jogo);
                jogo.cristais = 0;
            }

                if(jogo.energia <= 0){
                    resultado = DERROTA;
                }
=======
            if(chegouNaSaida(&jogo)) { //se jogador chegou numa saida, "S", ele verifica se ganhou ou nao
                if (jogo.cristais >= jogo.minimoCristais) {
                    resultado = VITORIA;
                } else {
                    sprintf(jogo.mensagem, "Faltam cristais! Minimo: %d", jogo.minimoCristais);
                }
            }

            if(resultado == EM_ANDAMENTO && jogo.energia <= 0){
                resultado = DERROTA;
            }

>>>>>>> ccfdcc6759accefbfaac7fc3087e6c5abaa14df2
            }else if (moveu == 0){
            strcpy(jogo.mensagem, "Movimento invalido!");
           }
        }
    } while(resultado == EM_ANDAMENTO);

<<<<<<< HEAD
        jogarNovamente = mostrarFimDeJogo(&jogo, resultado); //recebe 0 se não quiser jogar
=======
        turnosPassados = jogo.turnos; //para estatistica, ja que arquivo virou outro jogo nao adianta apenas passar endereco
        energiaPassada = jogo.energia;

        sprintf(arquivo, "mapas/mapa%d.txt", fase + 1); // define nome do proximo mapa

        if (resultado == VITORIA && carregarMapa(arquivo, &jogo)) {
            telaTransicao(&jogo, fase, turnosPassados, energiaPassada);   // ganhou e tem proxima fase
            fase++;
            jogarNovamente = 1;           // volta pro inicio do loop
        } else {
            jogarNovamente = mostrarFimDeJogo(&jogo, resultado);
            fase = 1;                     // recomeca do primeiro mapa
        }
>>>>>>> ccfdcc6759accefbfaac7fc3087e6c5abaa14df2

    } while(jogarNovamente); //enquanto jogar novamente for != 0, ele executa o joggo todo dnv
    endwin();
    return 0;
}

