Vitor Schulz Machado - 00619697
Hendrix Escobar Oliveira - 00609678

Interface: ncurses

Compilação via: gcc -std=c11 -Wall -Wextra -o jogo *.c -lncurses && ./jogo

Como executar:
1. Abrir terminal Ubuntu/WSL
2. Entrar na pasta do projeto/jogo (dentro dela precisa ter a subpasta mapas)
3. Compilar com o código mencionado (compila todos ".c" mostrando todos warnings e, em caso de sucesso, monta o programa na própria pasta e executa o main)

Tamanho mínimo do terminal: 13x45
13 linhas x 45 colunas (mapa 8x16)
8 (mapa) + 5 (painel) = 13 linhas
43 (largura da tela de fim) + 2 (margem) = 45 colunas, maior que qualquer mapa ou painel

Teclas de comando:
Mover: setas, Q/q: desistir/sair, r/R: Reiniciar (tela final)

Efeitos de cada evento do jogo:
'C' = Cristais, necessários para ganhar a fase

'R' = Recupera 5 de energia

'A' = Armadilha que retira 3 pontos de energia do jogador

'E' = Evento aleatório, podem ser 3 casos:
1 - Ganha mais um cristal
2 - Perde um cristal
3 - Diminui o mínimo exigido de cristais para sair da fase

Divisão de responsabilidades:

Vitor - eventos.c, jogador.c
Realizou a movimentação do jogador, colisão dos caracteres, lógica de início/fim/reinício,
laços externos e internos do main, telas de transição e o processamento de eventos e "estatísticas".

Hendrix - mapa.c, mapas.txt
Realizou a lógica de mapas, validação de mapas e arquivos, leitura dos mapas via arquivos.txt, arquivos de mapa,
validações de linhas e colunas, matriz do mapa e posições dos caracteres.

Ambos utilizaram o main.c e o jogo.h

Extensões:

Evento aleatório do evento 'E' - Foi implementado, utilizando as funções rand() e srand(),
casos aleatórios, entre os 3 possíveis, quando o jogador "pisa" no evento 'E'.

Múltiplos mapas - No jogo, ao vencer, carrega o próximo mapa, com 3 implementados. O jogador,
quando vence os 3, "zera" o jogo. Caso contrário, reinicia desde a fase 1.

Tela de transição - Após vencer um mapa, mostra as estatísticas da fase passada enquanto
"carrega", por 3 segundos, a próxima fase/próximo mapa.

Limitações conhecidas:

Jogo funciona apenas em terminais com ncurses, dentro do Linux/WSL.
Mapas são fixos e não são gerados automaticamente, ficam guardados na subpasta '/mapas'.
Jogo não trata redimensionamento do terminal durante a partida, apenas quando executado.

Caminhos para vitória:

Será documentado um caminho para cada mapa, sem depender do evento 'E' que, por ser aleatório,
pode auxiliar em alternativas mais fáceis ou não.

Mapa 1:
Descer até primeiro cristal, ir à direita até a parede, subir até a parede, ir à direita até a parede, descer duas casas, ir até o cristal colado
à esquerda, ir uma casa para baixo, direita 3x, e subir para saída.
Energia restante: 7 
Turnos passados: 25

Mapa 2:
Descer 2x, ir até o cristal colado à direita, andar uma casa à esquerda, subir até a parede, ir à direita até a parede, descer até a parede, direita até a parede, subir até a parede, direita até a parede, descer até a penúltima casa, pegar cristal na esquerda, retornar para a direita e descer para a saída.
Energia restante: 10
Turnos passados: 30

Mapa 3:
Direita até a parede, descer 2x, direita 2x, subir até a parede, ir à direita até a parede, descer até a saída.
Energia restante: 8
Turnos passados: 22

Testes:

Formatação: Caso - Ação - Resultado

1. Carregamento do mapa - Iniciar o jogo - Mapa do arquivo aparece na tela junto com painel do jogo.
Certo!

2. Arquivo ausente - Remover ou renomear os arquivos dos mapas - Programa avisa e encerra.
Certo!

3. Arquivo malformado - Linhas erradas, símbolos inválidos ou dois jogadores - Programa avisa e encerra.
Certo!

4. Tela pequena - Iniciar em um terminal menor do que o necessário - Programa avisa tamanho mínimo e encerra.
Certo!

5. Movimento bloqueado - Tentar entrar em '#' - Programa avisa "Movimento invalido!" sem mudar turno, fôlego e posição.
Certo!

6. Limite - Tentar sair do mapa - Programa avisa "Movimento invalido!" sem mudar turno, fôlego e posição.
Certo!

7. Coleta - Entrar em 'C' - Programa avisa "Voce coletou um cristal!", cristais aumentam e casa vira '.'.
Certo!

8. Evento positivo - Entrar em 'R' - Programa avisa "Ufa! Mais 5 de energia!" e jogador recebe +5 de energia.
Certo!

9. Evento negativo - Entrar em 'A' - Programa avisa "Armadilha! Menos 3 de energia." e jogador perde 3 de energia.
Certo!

10. Evento consumido - Voltar à casa de um evento - Casa vira '.', logo, nada acontece.
Certo!

11. Saída sem requisito - Entrar em 'S' cedo demais - Programa avisa "Faltam cristais! Minimo: (mínimo do mapa)" e partida segue normal.
Certo!

12. Vitória - Chegar a 'S' com cristais suficientes - Programa mostra tela de transição ou, em caso de último mapa, tela final do jogo, junto
das estatísticas do jogador na fase.
Certo!

13. Derrota - Gastar a energia até zero - Programa vai para a tela de derrota, mostra estatísticas e sugere reinício ou a saída do jogo.
Certo!

14. Desistência - Pressionar a tecla de desistir ('Q' ou 'q') - Programa vai para a tela de desistência, mostra estatísticas e sugere reinício ou a saída do jogo.
Certo!

15. Jogar novamente - Escolher 'R' (ou 'r') - Jogo retorna ao mapa 1 com os dados e posições reiniciados.
Certo!

16. Sair - Escolher 'Q' ou 'q' na tela de fim - Programa encerra normalmente.
Certo!








