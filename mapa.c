#include <ncurses.h>
#include <stdio.h>
#include <string.h>
#include "jogo.h"

// Guarda a mensagem de erro e fecha o arquivo
static int falhar(FILE *arq, Jogo *j, const char *erro) {
    strcpy(j->mensagem, erro);
    fclose(arq);
    return 0;
}

// Carrega e valida o mapa, 1 se deu certo e 0 se deu red.
int carregarMapa(const char *nomeArquivo, Jogo *j) {
    Jogo novo;                   // so e copiado para j se tudo estiver certo
    char linha[MAX_COLUNAS + 3]; // colunas + \r + \n + \0
    int totalP = 0, totalS = 0, totalC = 0;
    int l, c;
    FILE *arq;

    arq = fopen(nomeArquivo, "r");
    if (arq == NULL) {
        strcpy(j->mensagem, "arquivo nao encontrado");
        return 0;
    }

    // linhas e colunas do mapa
    if (fgets(linha, sizeof(linha), arq) == NULL || //le a linha inteira
        sscanf(linha, "%d %d", &novo.linhas, &novo.colunas) != 2) { // retorna quantos numeros leu
        return falhar(arq, j, "tamanho do mapa invalido");
    }
    if (novo.linhas < MIN_LINHAS || novo.linhas > MAX_LINHAS) { //verifica se o tamanho esta entre min e max permitidos
        return falhar(arq, j, "numero de linhas fora do limite");
    }
    if (novo.colunas < MIN_COLUNAS || novo.colunas > MAX_COLUNAS) {
        return falhar(arq, j, "numero de colunas fora do limite");
    }

    // energia inicial e minimo de cristais
    if (fgets(linha, sizeof(linha), arq) == NULL ||
        sscanf(linha, "%d %d", &novo.energia, &novo.minimoCristais) != 2) {
        return falhar(arq, j, "energia ou minimo de cristais invalido");
    }
    if (novo.energia <= 0 || novo.minimoCristais < 0) {
        return falhar(arq, j, "energia ou minimo de cristais invalido");
    }

    // demais linhas: o mapa, uma linha por vez
    for (l = 0; l < novo.linhas; l++) {
        if (fgets(linha, sizeof(linha), arq) == NULL) {
            return falhar(arq, j, "faltam linhas no mapa");
        }
        linha[strcspn(linha, "\r\n")] = '\0'; // remove a tecla enter e coloca o /0

        if ((int)strlen(linha) != novo.colunas) {
            return falhar(arq, j, "linha do mapa com comprimento diferente do informado"); //comparacao do numero informado no cabecalho com o numero q realmente o bgl tem
        }


        for (c = 0; c < novo.colunas; c++) {
            // procura o caractere na lista de simbolos permitidos
            if (strchr(".#CRAEPS", linha[c]) == NULL) { //lista dos caracters permitidos
                return falhar(arq, j, "simbolo desconhecido no mapa");
            }

            novo.mapa[l][c] = linha[c]; //Copia o caractere da linha do arquivo para a posição [l][c]

            if (linha[c] == 'P') {
                totalP++;
                // guarda a posicao do P e deixa a casa livre
                novo.linhaJ = l;
                novo.colunaJ = c;
                novo.mapa[l][c] = '.';
            }
            if (linha[c] == 'S') {
                totalS++;
            }
            if (linha[c] == 'C') {
                totalC++;
            }
        }
    }

    if (totalP != 1) {
        return falhar(arq, j, "o mapa deve ter exatamente um P");
    }
    if (totalS != 1) {
        return falhar(arq, j, "o mapa deve ter exatamente um S");
    }
    if (novo.minimoCristais > totalC) {
        return falhar(arq, j, "minimo de cristais maior que o total do mapa");
    }

    fclose(arq);

    //copia so os dados do mapa
    memcpy(j->mapa, novo.mapa, sizeof(j->mapa));  // copia a matriz toda
    j->linhas = novo.linhas;
    j->colunas = novo.colunas;
    j->linhaJ = novo.linhaJ;
    j->colunaJ = novo.colunaJ;
    j->energia = novo.energia;
    j->minimoCristais = novo.minimoCristais;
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
