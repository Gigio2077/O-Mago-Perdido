#include "raylib.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
#include <math.h>

#define LINHAS 28
#define COLUNAS 50
#define X_INICIAL 0
#define Y_INICIAL 0
#define VELOCIDADE_PADRAO 2
#define TAMANHO 32

typedef struct Jogador //Caracteristicas do jogador
{
    int x; //Posição x do jogador
    int y; //Posição y do jogador
	int velocidade; //Distancia que o jogador move por frame
	int contador; //Contagem para animacoes
	int animacao; //Animacao a ser utilizada baseado no que o jogador esta fazendo
	int direcao; //Pode ser -1 ou 1, se o jogador está virado pra esquerda ou direita
    Texture skin; //Textura de Jogador
} JOGADOR;

void Anima_Jogador(JOGADOR* jogador)
{
    DrawTextureRec(jogador->skin, (Rectangle){TAMANHO * (jogador->contador / 5), TAMANHO * jogador->animacao, TAMANHO * jogador->direcao, TAMANHO}, (Vector2){jogador->x, jogador->y}, WHITE);
}

JOGADOR Inicializar_Jogador()
{
    JOGADOR personagem;
    personagem.x = X_INICIAL;
    personagem.y = Y_INICIAL;
    personagem.velocidade = VELOCIDADE_PADRAO;
    personagem.contador  = 0;
    personagem.animacao = 0;
    personagem.direcao = 0;
    personagem.skin = LoadTexture("./images/personagem.png");
    return personagem;
}

void Inicializar_Mapa(char mapa[], char posicoesDaTela[][COLUNAS])
{
    FILE* arquivo_mapa;
    int j,k;
    if(arquivo_mapa = fopen(mapa, "r"))
    {
        for(j = 0; j < LINHAS; j++)
        {
                for(k = 0; k < COLUNAS; k++) //Passa pelos \n no fim de cada linha
                {
                    posicoesDaTela[j][k] = fgetc(arquivo_mapa);
                }
                fgetc(arquivo_mapa);
        }
    }
    return;
}

void Inicializar()
{
    int j, k;
    JOGADOR jogador = Inicializar_Jogador(jogador);
    char mapa[12] = "sala0808.txt";
    char posicoesDaTela[LINHAS][COLUNAS];
    Inicializar_Mapa(mapa, posicoesDaTela);
    while(true)
    {
        BeginDrawing();
        ClearBackground(WHITE);
        for(j = 0; j < LINHAS; j++)
        {
                for(k = 0; k < COLUNAS; k++) //Passa pelos \n no fim de cada linha
                {
                    if(posicoesDaTela[j][k] == '*')
                    {
                        DrawRectangle(TAMANHO * k, TAMANHO * j, TAMANHO, TAMANHO, RED);
                    }
                }

        }
        EndDrawing();
    }
}
