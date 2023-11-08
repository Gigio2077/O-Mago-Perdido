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
    Texture2D textura;
    //TODO:
    //adicionar outros atributos, bloco com interação, etc

} BLOCO;

typedef struct mapa{
    char matriz[LINHAS][COLUNAS];
    BLOCO blocos[LINHAS][COLUNAS];

}MAPA;

typedef struct LSE_colidiveis
{
    BLOCO bloco;
    char tipo;
    struct LSE_colidiveis* prox;
} COLIDIVEIS;

void draw_grid(){
    //void DrawLine(int startPosX, int startPosY, int endPosX, int endPosY, Color color);

    for(int i = 0; i<LINHAS; i++){ // 28 pois 896/32 = 28
            //horizontal
    DrawLine(0, i*32, 1600, i*32, RED);
    }
    for(int j = 0; j<COLUNAS; j++){  //50 pois 1600/32 = 50
            //vertical
    DrawLine(j*32, 0, j*32, 896, RED);
    }

}

typedef struct Jogador //Caracteristicas do jogador
{
    int x; //Posição x do jogador
    int y; //Posição y do jogador
	int velocidade; //Distancia que o jogador move por frame
	int contador; //Contagem para animacoes
	int animacao; //Animacao a ser utilizada baseado no que o jogador esta fazendo
	int direcao; //Pode ser -1 ou 1, se o jogador está virado pra esquerda ou direita
	char direcaoaux; //Pode ser n s l o
    int sala[2]; //Numeros que representam coordenada da sala
    int nao_escapou; //Indica se o jogador venceu o jogo
    int runa; //Indica o efeito de runa ativo
    Texture skin; //Textura de Jogador
} JOGADOR;

COLIDIVEIS* atualiza_colidiveis(COLIDIVEIS* colidiveis, char tipo, BLOCO bloco)
{
    COLIDIVEIS* novo;
    COLIDIVEIS* aux = colidiveis;
    novo = (COLIDIVEIS*)malloc(sizeof(struct LSE_colidiveis));
    novo->prox = NULL;
    novo->bloco = bloco;
    novo->tipo = tipo;
    if(aux != NULL)
    {
        while(aux->prox != NULL)
        {
            aux = aux->prox;
        }
        aux->prox = novo;

    }
    else
    {
        colidiveis = novo;
    }
    return colidiveis;
}

//Função chamada uma única vez, lê o mapa.txt e assinala nas estruturas correspondentes
COLIDIVEIS* mapa_load(char mapa_nome[], MAPA *mapa_atual, COLIDIVEIS* colidiveis)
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
    Texture2D wall[9];
        for(int i = 0; i<9; i++){
            sprintf(path, "images/wall%d.png", i);
            wall[i] = LoadTexture(path);
     }
    Texture2D box = LoadTexture("images/box.png");
    FILE* arquivo_mapa;
    arquivo_mapa = fopen(mapa_nome, "r");


    colidiveis = NULL;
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
                            }
                            else if(mapa_atual->matriz[j][k] == '+')
                            {
                                mapa_atual->blocos[j][k].textura = ground[GetRandomValue(0, 9)];
                            }
                else
                {
                            if(mapa_atual->matriz[j][k] == 'E')
                            {
                                mapa_atual->blocos[j][k].textura = box;
                                mapa_atual->blocos[j][k].tamanho = (Rectangle){k*TAMANHO,j*TAMANHO,TAMANHO,TAMANHO};
                            }
                            else if(mapa_atual->matriz[j][k] == '=')
                            {
                                mapa_atual->blocos[j][k].textura = wall[GetRandomValue(0, 2)];
                                mapa_atual->blocos[j][k].tamanho = (Rectangle){k*TAMANHO,j*TAMANHO,TAMANHO*2,TAMANHO*2};

                            }
                            else if(mapa_atual->matriz[j][k] == '<')
                            {
                                mapa_atual->blocos[j][k].textura = wall[3];
                                mapa_atual->blocos[j][k].tamanho = (Rectangle){k*TAMANHO,j*TAMANHO,TAMANHO*2,TAMANHO*2};

                            }
                            else if(mapa_atual->matriz[j][k] == '>')
                            {
                                mapa_atual->blocos[j][k].textura = wall[4];
                                mapa_atual->blocos[j][k].tamanho = (Rectangle){k*TAMANHO,j*TAMANHO,TAMANHO*2,TAMANHO*2};
                            }
                            //esquerda
                            else if(mapa_atual->matriz[j][k] == ']')
                            {
                                mapa_atual->blocos[j][k].textura = wall[5];
                                mapa_atual->blocos[j][k].tamanho = (Rectangle){k*TAMANHO,j*TAMANHO,TAMANHO/4,TAMANHO};

                            }
                            else if(mapa_atual->matriz[j][k] == '[')
                            {
                                mapa_atual->blocos[j][k].textura = wall[6];
                                mapa_atual->blocos[j][k].tamanho = (Rectangle){(k*TAMANHO)+56,j*TAMANHO,TAMANHO/4,TAMANHO};

                            }
                              else if(mapa_atual->matriz[j][k] == '}')
                            {
                                mapa_atual->blocos[j][k].textura = wall[7];
                                mapa_atual->blocos[j][k].tamanho = (Rectangle){k*TAMANHO,j*TAMANHO,TAMANHO*2,TAMANHO*2};

                            }  else if(mapa_atual->matriz[j][k] == '{')
                            {
                                mapa_atual->blocos[j][k].textura = wall[8];
                                mapa_atual->blocos[j][k].tamanho = (Rectangle){k*TAMANHO,j*TAMANHO,TAMANHO*2,TAMANHO*2};

                            }
                    colidiveis = atualiza_colidiveis(colidiveis, mapa_atual->matriz[j][k], mapa_atual->blocos[j][k]);
                }
            }
        }
    }
    return colidiveis;
}


int podemover(JOGADOR jogador, COLIDIVEIS* colidiveis)
{
    COLIDIVEIS* aux;
    switch(jogador.direcaoaux)
    {
        case 'n':
            for(aux = colidiveis; aux != NULL; aux = aux->prox)
            {
                if(CheckCollisionRecs((Rectangle){jogador.x, jogador.y - 1, TAMANHO, 1}, aux->bloco.tamanho))
                {
                    if(aux->bloco.tamanho.x < jogador.x)
                    {
                        return 0;
                    }
                }
            }
            break;
        case 's':
            for(aux = colidiveis; aux != NULL; aux = aux->prox)
            {
                if(CheckCollisionRecs((Rectangle){jogador.x, jogador.y + TAMANHO, TAMANHO, 1}, aux->bloco.tamanho))
                {
                    if(aux->bloco.tamanho.x > jogador.x)
                    {
                        return 0;
                    }
                }
            }
            break;
        case 'l':
            for(aux = colidiveis; aux != NULL; aux = aux->prox)
            {
                if(CheckCollisionRecs((Rectangle){jogador.x + TAMANHO, jogador.y, 1, TAMANHO}, aux->bloco.tamanho))
                {
                    if(aux->bloco.tamanho.x > jogador.y)
                    {
                        return 0;
                    }
                }
            }
            break;
        case 'o':
            for(aux = colidiveis; aux != NULL; aux = aux->prox)
            {
                if(CheckCollisionRecs((Rectangle){jogador.x - 1, jogador.y, 1, TAMANHO}, aux->bloco.tamanho))
                {
                    if(aux->bloco.tamanho.x < jogador.y)
                    {
                        return 0;
                    }
                }
            }
            break;
    }
    return 1;
}


void mapa_core(JOGADOR* jogador, int *musica, int* drawgrid)
{
    Music crumbling_castle = LoadMusicStream("./music/crumbling_castle.mp3");
    int j, k;
    MAPA mapa_atual;
    char mapa_nome[15];
    Texture2D grass = LoadTexture("images/grass0.png");
    COLIDIVEIS* colidiveis, aux;
    sprintf(mapa_nome, "sala%d%d.txt", jogador->sala[0], jogador->sala[1]);
    colidiveis = mapa_load(mapa_nome, &mapa_atual, colidiveis);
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
                    else
                    {
                        DrawTexture(grass, TAMANHO * k, TAMANHO * j, RAYWHITE);
                    }
                }

        }

        for(j = 0; j < LINHAS; j++){
                for(k = 0; k < COLUNAS; k++)
                {
                    if(mapa_atual.matriz[j][k] == 'E' ||
                       mapa_atual.matriz[j][k] == '=' ||
                        mapa_atual.matriz[j][k] == '>' ||
                         mapa_atual.matriz[j][k] == '<' ||
                          mapa_atual.matriz[j][k] == ']'||
                           mapa_atual.matriz[j][k] == '['||
                            mapa_atual.matriz[j][k] == '{'||
                             mapa_atual.matriz[j][k] == '}'
                          )
                    {
                        DrawTexture(mapa_atual.blocos[j][k].textura, TAMANHO * k, TAMANHO * j, RAYWHITE);
                    }
                }

        }
        DrawTextureRec(jogador->skin, (Rectangle){TAMANHO * (jogador->contador / 8), TAMANHO * jogador->animacao, TAMANHO * jogador->direcao, TAMANHO}, (Vector2){jogador->x, jogador->y}, WHITE);
        jogador->contador++;
        if(IsKeyPressed(KEY_ESCAPE))
        {
            Config(musica, drawgrid);
        }
        else if(IsKeyDown(KEY_LEFT) || IsKeyDown(KEY_A))
        {
            jogador->direcao = -1;
            jogador->direcaoaux = 'o';
            jogador->animacao = 1;
            if(podemover(*jogador, colidiveis))
            {
                jogador->x -= 4;
            }
        }
        else if(IsKeyDown(KEY_RIGHT) || IsKeyDown(KEY_D))
        {
            jogador->direcao = 1;
            jogador->direcaoaux = 'l';
            jogador->animacao = 1;
            if(podemover(*jogador, colidiveis))
            {
                jogador->x += 4;
            }
        }
        else if(IsKeyDown(KEY_UP) || IsKeyDown(KEY_W))
        {
            jogador->direcaoaux = 'n';
            jogador->animacao = 1;
            if(podemover(*jogador, colidiveis))
            {
                jogador->y -= 4;
            }
        }
        else if(IsKeyDown(KEY_DOWN) || IsKeyDown(KEY_S))
        {
            jogador->direcaoaux = 's';
            jogador->animacao = 1;
            if(podemover(*jogador, colidiveis))
            {
                jogador->y += 4;
            }
        }
        else
        {
            jogador->animacao = 0;
        }

        if(IsKeyPressed(KEY_SPACE) && jogador->runa == 1)
        {
            int empurrar[2];
            if((empurrar[0] == 32 || empurrar[0] == -32) && (empurrar[1] == 32 || empurrar[1] == -32))
            {
                ;
            }
            else
            {
                switch(jogador->direcaoaux)
                {
                    case 'l':
                        for(;;)
                        {
                            empurrar[0] = jogador->x - 1;
                            empurrar[1] = jogador->y - 1;
                        }
                        break;
                    case 'o':
                        break;
                    case 'n':
                        break;
                    case 's':
                        break;
                }
            }

        }
        if(*drawgrid == 1)
        {
            draw_grid();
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

void inicializar(int *musica, char* skin_atual, int* drawgrid)
{
    JOGADOR personagem;
    personagem.x = X_INICIAL;
    personagem.y = Y_INICIAL;
    personagem.velocidade = VELOCIDADE_PADRAO;
    personagem.contador  = 0;
    personagem.animacao = 0;
    personagem.direcao = 1;
    personagem.direcaoaux = 'l';
    personagem.sala[0] = 5;
    personagem.sala[1] = 5;
    personagem.nao_escapou = 1;
    personagem.runa = 0;
    personagem.skin = LoadTexture(skin_atual);
    while(personagem.nao_escapou)
    {
        mapa_core(&personagem, musica, drawgrid);
    }
}
