#include "raylib.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
#include <math.h>

#define LINHAS 28
#define COLUNAS 50
#define X_INICIAL 800
#define Y_INICIAL 448
#define VELOCIDADE_PADRAO 2
#define TAMANHO 32

typedef struct bloco {
    Rectangle tamanho; //Rectangle(double x, double y, double width, double height)
    int solido;
    Texture2D textura;
    //TODO:
    //adicionar outros atributos, bloco com interação, etc

} BLOCO;

typedef struct mapa{
    char matriz[LINHAS][COLUNAS];
    BLOCO blocos[LINHAS][COLUNAS];

}MAPA;

typedef struct Jogador //Caracteristicas do jogador
{
    int x; //Posição x do jogador
    int y; //Posição y do jogador
	int velocidade; //Distancia que o jogador move por frame
	int contador; //Contagem para animacoes
	int animacao; //Animacao a ser utilizada baseado no que o jogador esta fazendo
	int direcao; //Pode ser -1 ou 1, se o jogador está virado pra esquerda ou direita
    int sala[2]; //Numeros que representam coordenada da sala
    int nao_escapou; //Indica se o jogador venceu o jogo
    Texture skin; //Textura de Jogador
} JOGADOR;

//Função chamada uma única vez, lê o mapa.txt e assinala nas estruturas correspondentes
void mapa_load(char mapa_nome[], MAPA *mapa_atual)
{
    SetRandomSeed(time(NULL));

    char path[256];
    Texture2D grass[10];
        for(int i = 0; i<10; i++){
            sprintf(path, "images/grass%d.png", i);
            grass[i] = LoadTexture(path);
     }
    Texture2D ground[10];
        for(int i = 0; i<10; i++){
            sprintf(path, "images/ground%d.png", i);
            ground[i] = LoadTexture(path);
     }

    FILE* arquivo_mapa;
    arquivo_mapa = fopen(mapa_nome, "r");

    if(arquivo_mapa == NULL)
    {
        printf("falha ao abrir arquivo: arquivo %s nao encontrado.",mapa_nome);
        exit(1);
    }
    else
    {
        int j,k;
        //laço que pega caracteres
        for(int i = 0; i<LINHAS; i++)
        {
            fgets((mapa_atual->matriz[i]), 70, arquivo_mapa);
        }
        fclose(arquivo_mapa);

        //laço que atribui caracteristicas
        for(j = 0; j < LINHAS; j++)
        {
            for(k = 0; k < COLUNAS; k++)
            {
                if(mapa_atual->matriz[j][k] == '*')
                {
                    mapa_atual->blocos[j][k].textura = grass[GetRandomValue(0, 9)];
                    mapa_atual->blocos[j][k].solido = 0;
                }
                else if(mapa_atual->matriz[j][k] == '+')
                {
                    mapa_atual->blocos[j][k].textura = ground[GetRandomValue(0, 9)];
                    mapa_atual->blocos[j][k].solido = 0;
                }
            }
        }
    }
}



void mapa_core(JOGADOR* jogador, int *musica)
{
    Music crumbling_castle = LoadMusicStream("./music/crumbling_castle.mp3");
    int j, k;
    MAPA mapa_atual;
    char mapa_nome[15];
    sprintf(mapa_nome, "sala%d%d.txt", jogador->sala[0], jogador->sala[1]);
    mapa_load(mapa_nome, &mapa_atual);
    while(true)
    {
        Musica(crumbling_castle, *musica);
        BeginDrawing();
        ClearBackground(WHITE);
        //laço principal que desenha as texturas
        for(j = 0; j < LINHAS; j++){
                for(k = 0; k < COLUNAS; k++)
                {
                    if(mapa_atual.matriz[j][k] == '*' || mapa_atual.matriz[j][k] == '+')
                    {
                        DrawTexture(mapa_atual.blocos[j][k].textura, TAMANHO * k, TAMANHO * j, RAYWHITE);
                    }
                }

        }
        DrawTextureRec(jogador->skin, (Rectangle){TAMANHO * (jogador->contador / 8), TAMANHO * jogador->animacao, TAMANHO * jogador->direcao, TAMANHO}, (Vector2){jogador->x, jogador->y}, WHITE);
        jogador->contador++;
        if(IsKeyPressed(KEY_ESCAPE))
        {
            Config(musica);
        }
        else if(IsKeyDown(KEY_LEFT) || IsKeyDown(KEY_A))
        {
            jogador->x -= 4;
            jogador->direcao = -1;
            jogador->animacao = 1;
        }
        else if(IsKeyDown(KEY_RIGHT) || IsKeyDown(KEY_D))
        {
            jogador->x += 4;
            jogador->direcao = 1;
            jogador->animacao = 1;
        }
        else if(IsKeyDown(KEY_UP) || IsKeyDown(KEY_W))
        {
            jogador->y -= 4;
            jogador->animacao = 1;
        }
        else if(IsKeyDown(KEY_DOWN) || IsKeyDown(KEY_S))
        {
            jogador->y += 4;
            jogador->animacao = 1;
        }
        else
        {
            jogador->animacao = 0;
        }

        EndDrawing();
        if(jogador->x < -16)
        {
            jogador->x = 1568;
            jogador->y = 448;
            jogador->sala[0] -= 1;
            break;
        }
        else if(jogador->y < -16)
        {
            jogador->x = 800;
            jogador->y = 864;
            jogador->sala[1] -= 1;
            break;
        }
        else if(jogador->x > 1584)
        {
            jogador->x = 0;
            jogador->y = 448;
            jogador->sala[0] += 1;
            break;
        }
        else if(jogador->y > 880)
        {
            jogador->x = 800;
            jogador->y = 0;
            jogador->sala[1] += 1;
            break;
        }
    }
}

void inicializar(int *musica, char* skin_atual)
{
    JOGADOR personagem;
    personagem.x = X_INICIAL;
    personagem.y = Y_INICIAL;
    personagem.velocidade = VELOCIDADE_PADRAO;
    personagem.contador  = 0;
    personagem.animacao = 0;
    personagem.direcao = 1;
    personagem.sala[0] = 5;
    personagem.sala[1] = 5;
    personagem.nao_escapou = 1;
    personagem.skin = LoadTexture(skin_atual);
    while(personagem.nao_escapou)
    {
        mapa_core(&personagem, musica);
    }
}
