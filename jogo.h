#ifndef JOGO_H
#define JOGO_H

/* Limites do mapa */
#define MIN_LINHAS   6
#define MIN_COLUNAS  8
#define MAX_LINHAS  20
#define MAX_COLUNAS 40
#define TAM_MSG     80

#define EM_ANDAMENTO 0
#define VITORIA      1
#define DERROTA      2
#define DESISTENCIA  3

#define LINHAS_AVISO   5
#define LARGURA_AVISO 45

/* Dados lidos do arquivo de mapa */
typedef struct {
    char mapa[MAX_LINHAS][MAX_COLUNAS];
    int linhas, colunas;
    int linhaJ, colunaJ;          //posicao inicial do jogador
    int energia, cristais, turnos;
    int minimoCristais;
    char mensagem[TAM_MSG];
} Jogo;

// funcoes para carregar mapa.c
int carregarMapa(const char *nomeArquivo, Jogo *j);
int telaCabe(const Jogo *j);
void desenharMapa(const Jogo *j);

//funcoes pro jogador

int movimentoValido(const Jogo *j, int novaLinha, int novaColuna);
int moverJogador(Jogo *j, int tecla);

//funcoes pros eventos

int mostrarFimDeJogo(const Jogo *j, int resultado);
void processarCasa(Jogo *j);
int chegouNaSaida(const Jogo *j);
void telaTransicao(const Jogo *j, int fase, int turnosPassados, int energiaPassada, int minimoPassado);

#endif
