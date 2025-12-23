#include <stdio.h>
#include <stdlib.h>

char jogovelha [3][3];   //aqui vai ficar armazenada os caracters para o jogo
char entrada[50];

void comecarojogo();
void mostrartabuleiro();
int verificarvitoria();
int leriteiroseguro();

int main() {
    int opcao;  //variavel para o switch case

    do{
        printf("escolha uma opcao:\n");
        printf("1 -comecar o jogo\n");
        printf("2 -sair\n");
        opcao = leriteiroseguro();

        switch (opcao) {
                case 1:
                    comecarojogo();
                    ;break;
                case 2:
                    ;break;
                default:
                    printf("Opcao invalida\n");
                    ;break;
        }
    } while (opcao != 2);
    return 0;
}

//=============
//jogo da velha
//=============

void comecarojogo(){
    int jogadas = 0;
    char jogador = 'x';
    for(int i=0;i<3;i++) {
        for(int j=0;j<3;j++) {
            jogovelha[i][j] = ' ';
        }
    }
    printf("escolha uma opcao para marcar o jogo da velha, sendo 'x' o primeiro e 'o' o segundo.\n");
    while (jogadas < 9) {
        mostrartabuleiro();
        int linha , coluna;
        int posicao;

        printf("\n 1 | 2 | 3\n");
        printf("\n------------\n");
        printf("\n 4 | 5 | 6\n");
        printf("\n------------\n");
        printf("\n 7 | 8 | 9\n");

        printf("vez do jogador %c\n", jogador);
        printf("escolha uma posicao\n");
        posicao = leriteiroseguro();

        if (posicao <1 || posicao >9) {
            printf("posicao invalida\n");
            continue;
        }
        linha = (posicao - 1) /3;
        coluna = (posicao - 1) % 3;

        if (jogovelha[linha][coluna] != ' ') {
            printf("essa posicao ja foi escolhida\n");
            continue;
        }

        jogovelha[linha][coluna] = jogador;
        jogadas++;

        if (verificarvitoria()) {
            mostrartabuleiro();
            printf("\njogador %c venceu!\n",jogador);
            return;
        }

        jogador = (jogador == 'x' ? 'o' : 'x');
    }
    printf("empate\n");
}

//=================
//mostrar tabuleiro
//=================

void mostrartabuleiro() {

    printf("\n %c | %c | %c\n", jogovelha[0][0], jogovelha[0][1], jogovelha[0][2]);
    printf("------------\n");
    printf("\n %c | %c | %c\n", jogovelha[1][0], jogovelha[1][1], jogovelha[1][2]);
    printf("------------\n");
    printf("\n %c | %c | %c\n", jogovelha[2][0], jogovelha[2][1], jogovelha[2][2]);
    printf("==================\n");
}

//=================
//virificar vitoria
//=================

int verificarvitoria() {

        // linhas
        for (int i = 0; i < 3; i++) {
            if (jogovelha[i][0] == jogovelha[i][1] &&
                jogovelha[i][1] == jogovelha[i][2] &&
                jogovelha[i][0] != ' ') {
                return 1;
                }
        }

        // colunas
        for (int j = 0; j < 3; j++) {
            if (jogovelha[0][j] == jogovelha[1][j] &&
                jogovelha[1][j] == jogovelha[2][j] &&
                jogovelha[0][j] != ' ') {
                return 1;
                }
        }

        // diagonais
        if (jogovelha[0][0] == jogovelha[1][1] &&
            jogovelha[1][1] == jogovelha[2][2] &&
            jogovelha[0][0] != ' ') {
            return 1;
            }

        if (jogovelha[0][2] == jogovelha[1][1] &&
            jogovelha[1][1] == jogovelha[2][0] &&
            jogovelha[0][2] != ' ') {
            return 1;
            }

        return 0; // ninguém ganhou
    }

    //================
    //ant quebra menu
    //================

    int leriteiroseguro(){

        int valor;

        while(1){
            if (fgets(entrada, sizeof(entrada),stdin) == NULL) {
                continue;
            }

            if (sscanf(entrada, "%d", &valor) == 1){
                return valor;
            }
            printf("opcao nao identificada\n");
        }
    }