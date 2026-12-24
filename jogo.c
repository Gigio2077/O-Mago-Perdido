#include "raylib.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
#include <math.h>

#define LINHAS 28
#define COLUNAS 50
#define VELOCIDADE_PADRAO 2
#define TAMANHO 32

//Protótipos de funções definidas em menu.c
void Musica(Music som, int musica);
int Config(int *musica, int* drawgrid);
void FecharJanela(void);
const char* Texto(const char* pt, const char* en);

//Tela virtual (definida em menu.c): o jogo desenha em 1600x896 e a imagem é escalada para caber na janela
void IniciaDesenho(void);
void TerminaDesenho(void);
#define BeginDrawing() IniciaDesenho()
#define EndDrawing() TerminaDesenho()

typedef struct bloco {
    Rectangle tamanho; //Rectangle(double x, double y, double width, double height)
    Texture2D textura;
    int transicao;  //1 comecou, 8 passos de 4 =32; 9 acabou, 0 nao anda
    char transicaosentido; // n,s,l,o

} BLOCO;

typedef struct mapa{
    char matriz[LINHAS][COLUNAS];
    BLOCO blocos[LINHAS][COLUNAS];
    int botoes_restantes;
}MAPA;

typedef struct LSE_colidiveis
{
    BLOCO* bloco;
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
	int sala; //Sala atual
	char direcaoaux; //Pode ser n s l o
    int nao_escapou; //Indica se o jogador venceu o jogo
    int poder; //Poder atual do jogador
    Texture skin; //Textura de Jogador
    Music musica; //Musica associada ao personagem
} JOGADOR;

void intro(int* musica)
{
    EndDrawing();
    static Texture maga; //Carregados uma única vez, e não a cada novo jogo
    static Sound falamaga;
    static Music musicaintro;
    static int carregou = 0;
    if(carregou == 0)
    {
        maga = LoadTexture("images/intro.png");
        falamaga = LoadSound("sfx/falamaga.mp3");
        musicaintro = LoadMusicStream("music/cutscene.mp3");
        carregou = 1;
    }
    int x = 0;
    while(!(IsKeyPressed(KEY_W) || IsKeyPressed(KEY_A) || IsKeyPressed(KEY_S) || IsKeyPressed(KEY_D) || IsKeyPressed(KEY_LEFT) || IsKeyPressed(KEY_RIGHT) || IsKeyPressed(KEY_UP) || IsKeyPressed(KEY_DOWN) || IsKeyPressed(KEY_SPACE) || IsKeyPressed(KEY_ENTER) || IsKeyPressed(KEY_Z) || IsKeyPressed(KEY_R)|| IsKeyPressed(KEY_C) || IsKeyPressed(KEY_X) || IsKeyPressed(KEY_ESCAPE)))
    {
        FecharJanela();
        BeginDrawing();
        ClearBackground(BLACK);
        Musica(musicaintro, *musica);
        DrawTexture(maga, 0, 0, WHITE);
        if(x == 0)
        {
            PlaySound(falamaga);
            x = 1;
        }
        DrawText(Texto("Pressione qualquer tecla dos controles para sair", "Press any control key to continue"), 800 - (MeasureText(Texto("Pressione qualquer tecla dos controles para sair", "Press any control key to continue"), 50) / 2),800, 50, WHITE);
        EndDrawing();
    }
    StopSound(falamaga); //Pular a cena corta a fala e a musica
    StopMusicStream(musicaintro);
}

void atualiza_colidiveis(COLIDIVEIS** colidiveis, char tipo, BLOCO* bloco)
{
    COLIDIVEIS* novo;
    COLIDIVEIS *aux = *colidiveis;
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
        *colidiveis = novo;
    }
    return;
}

void ending(int *musica)
{
    int animacao = 0, x, z;
    char y[30];
    static Texture illuminati, magofinal[33]; //Carregados uma única vez, e não a cada vez que o jogo é terminado
    static Sound falamago;
    static Music musicafinal;
    static int carregou = 0;
    if(carregou == 0)
    {
        illuminati = LoadTexture("images/illuminati.png");
        for(x = 0; x < 33; x++)
        {
            sprintf(y, "images/mago%d.png", x);
            magofinal[x] = LoadTexture(y);
        }
        falamago = LoadSound("sfx/falamago.mp3");
        musicafinal = LoadMusicStream("music/cutscene.mp3");
        carregou = 1;
    }
    x = z = 0;
    EndDrawing();
    while(!(IsKeyPressed(KEY_W) || IsKeyPressed(KEY_A) || IsKeyPressed(KEY_S) || IsKeyPressed(KEY_D) || IsKeyPressed(KEY_LEFT) || IsKeyPressed(KEY_RIGHT) || IsKeyPressed(KEY_UP) || IsKeyPressed(KEY_DOWN) || IsKeyPressed(KEY_SPACE) || IsKeyPressed(KEY_ENTER) || IsKeyPressed(KEY_Z) || IsKeyPressed(KEY_R)|| IsKeyPressed(KEY_C) || IsKeyPressed(KEY_X) || IsKeyPressed(KEY_ESCAPE)))
    {
        FecharJanela();
        BeginDrawing();
        Musica(musicafinal, *musica);
        ClearBackground(BLACK);
        if(z == 0)
        {
            PlaySound(falamago);
            z = 1;
        }
        DrawTexturePro(magofinal[x], (Rectangle){540 * animacao, 0, 540, 540}, (Rectangle){352,0, 896, 896},(Vector2){0,0},0, WHITE);
        DrawTexture(illuminati, 0, 0, WHITE);
        DrawTexture(illuminati, 0, 531, WHITE);
        DrawTexture(illuminati, 1249, 0, WHITE);
        DrawTexture(illuminati, 1249, 531, WHITE);
        animacao++;
        if(animacao == 3)
        {
            animacao = 0;
            x++;
            if(x == 33)
            {
                x = 0;
            }
        }
        DrawText(Texto("Pressione qualquer tecla dos controles para sair", "Press any control key to continue"), 800 - (MeasureText(Texto("Pressione qualquer tecla dos controles para sair", "Press any control key to continue"), 50) / 2),800, 50, WHITE);
        EndDrawing();
    }
    StopSound(falamago); //Pular a cena corta a fala e a musica
    StopMusicStream(musicafinal);
}

//Função chamada uma única vez, lê o mapa.txt e assinala nas estruturas correspondentes
void mapa_load(char mapa_nome[], MAPA *mapa_atual, COLIDIVEIS** colidiveis, COLIDIVEIS** empurraveis, COLIDIVEIS** portais, COLIDIVEIS** gelo, COLIDIVEIS** bau, JOGADOR* jogador, int* musica , int* desbloqueada)
{
    COLIDIVEIS *empurravel, *colidivel, *portales, *gelos, *baus;
    baus = *bau;
    empurravel = *empurraveis;
    colidivel = *colidiveis;
    portales = *portais;
    gelos = *gelo;
    SetRandomSeed(time(NULL));
    char path[256];
    static Texture2D grass[10], ground[10], wall[9], portal[4], box, botao, cubo, baul; //Carregadas uma única vez, e não a cada sala ou reinício
    static int carregou = 0;
    if(carregou == 0)
    {
        for(int i = 0; i<10; i++){
            sprintf(path, "images/grass%d.png", i);
            grass[i] = LoadTexture(path);
        }
        for(int i = 0; i<10; i++){
            sprintf(path, "images/ground%d.png", i);
            ground[i] = LoadTexture(path);
        }
        for(int i = 0; i<9; i++){
            sprintf(path, "images/wall%d.png", i);
            wall[i] = LoadTexture(path);
        }
        for(int i = 0; i<4; i++){
            sprintf(path, "images/portal%d.png", i);
            portal[i] = LoadTexture(path);
        }
        box = LoadTexture("images/box.png");
        botao = LoadTexture("images/marca_chao.png");
        cubo =  LoadTexture("images/icecube.png");
        baul =  LoadTexture("images/firechest.png");
        carregou = 1;
    }
    FILE* arquivo_mapa;
    arquivo_mapa = fopen(mapa_nome, "r");


    if(arquivo_mapa == NULL)
    {
        jogador->nao_escapou = 0;
        ending(musica);
        *desbloqueada = 1;
        return;
    }
    else
    {
        int j,k;
        char linha[70]; //Linha do arquivo: as COLUNAS posições do mapa mais o fim de linha
        //laço que pega caracteres
        for(int i = 0; i<LINHAS; i++)
        {
            fgets(linha, 70, arquivo_mapa); //Lê em um buffer do tamanho da linha, e não direto na matriz, que só tem COLUNAS posições
            memcpy(mapa_atual->matriz[i], linha, COLUNAS);
        }
        fclose(arquivo_mapa);
        mapa_atual->botoes_restantes = 0;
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
                else if(mapa_atual->matriz[j][k] == '0')
                {
                    mapa_atual->blocos[j][k].textura = botao;
                    mapa_atual->blocos[j][k].tamanho = (Rectangle){k*TAMANHO,j*TAMANHO,TAMANHO,TAMANHO};
                    mapa_atual->botoes_restantes++;
                }
                else if(mapa_atual->matriz[j][k] == ' ' || mapa_atual->matriz[j][k] == 'I')
                {
                    ;
                }
                else if(mapa_atual->matriz[j][k] == 'W')
                {
                    mapa_atual->blocos[j][k].textura = portal[0];
                    mapa_atual->blocos[j][k].tamanho = (Rectangle){k*TAMANHO,j*TAMANHO,TAMANHO,TAMANHO};
                    atualiza_colidiveis(&portales, mapa_atual->matriz[j][k], &mapa_atual->blocos[j][k]);
                }
                else if(mapa_atual->matriz[j][k] == 'X')
                {
                    mapa_atual->blocos[j][k].textura = portal[1];
                    mapa_atual->blocos[j][k].tamanho = (Rectangle){k*TAMANHO,j*TAMANHO,TAMANHO,TAMANHO};
                    atualiza_colidiveis(&portales, mapa_atual->matriz[j][k], &mapa_atual->blocos[j][k]);
                }
                else if(mapa_atual->matriz[j][k] == 'Y')
                {
                    mapa_atual->blocos[j][k].textura = portal[2];
                    mapa_atual->blocos[j][k].tamanho = (Rectangle){k*TAMANHO,j*TAMANHO,TAMANHO,TAMANHO};
                    atualiza_colidiveis(&portales, mapa_atual->matriz[j][k], &mapa_atual->blocos[j][k]);
                }
                else if(mapa_atual->matriz[j][k] == 'Z')
                {
                    mapa_atual->blocos[j][k].textura = portal[3];
                    mapa_atual->blocos[j][k].tamanho = (Rectangle){k*TAMANHO,j*TAMANHO,TAMANHO,TAMANHO};
                    atualiza_colidiveis(&portales, mapa_atual->matriz[j][k], &mapa_atual->blocos[j][k]);
                }
                else if(mapa_atual->matriz[j][k] == 'F')
                {
                    mapa_atual->blocos[j][k].textura = baul;
                    mapa_atual->blocos[j][k].tamanho = (Rectangle){k*TAMANHO,j*TAMANHO,TAMANHO,TAMANHO};
                    mapa_atual->blocos[j][k].transicao = 0;
                    mapa_atual->blocos[j][k].transicaosentido = 'f';
                    atualiza_colidiveis(&baus, mapa_atual->matriz[j][k], &mapa_atual->blocos[j][k]);
                }
                else
                {
                    mapa_atual->blocos[j][k].transicao = 0;
                    if(mapa_atual->matriz[j][k] == 'E')
                    {
                        mapa_atual->blocos[j][k].textura = box;
                        mapa_atual->blocos[j][k].tamanho = (Rectangle){k*TAMANHO,j*TAMANHO,TAMANHO,TAMANHO};
                        atualiza_colidiveis(&empurravel, mapa_atual->matriz[j][k], &mapa_atual->blocos[j][k]);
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
                    else if(mapa_atual->matriz[j][k] == '|')
                    {
                        mapa_atual->blocos[j][k].textura = wall[5];
                        mapa_atual->blocos[j][k].tamanho = (Rectangle){k*TAMANHO,j*TAMANHO,TAMANHO,TAMANHO};

                    }
                    else if(mapa_atual->matriz[j][k] == '}')
                    {
                        mapa_atual->blocos[j][k].textura = wall[6];
                        mapa_atual->blocos[j][k].tamanho = (Rectangle){k*TAMANHO,j*TAMANHO,TAMANHO*2,TAMANHO*2};

                    }
                    else if(mapa_atual->matriz[j][k] == '{')
                    {
                        mapa_atual->blocos[j][k].textura = wall[7];
                        mapa_atual->blocos[j][k].tamanho = (Rectangle){k*TAMANHO,j*TAMANHO,TAMANHO*2,TAMANHO*2};
                    }
                    else if(mapa_atual->matriz[j][k] == '-')
                    {
                        mapa_atual->blocos[j][k].textura = wall[8];
                        mapa_atual->blocos[j][k].tamanho = (Rectangle){k*TAMANHO,j*TAMANHO,TAMANHO,TAMANHO};
                    }
                    else if(mapa_atual->matriz[j][k] == 'G')
                    {
                        mapa_atual->blocos[j][k].textura = cubo;
                        mapa_atual->blocos[j][k].tamanho = (Rectangle){k*TAMANHO,j*TAMANHO,TAMANHO,TAMANHO};
                        atualiza_colidiveis(&gelos, mapa_atual->matriz[j][k], &mapa_atual->blocos[j][k]);

                    }
                    atualiza_colidiveis(&colidivel, mapa_atual->matriz[j][k], &mapa_atual->blocos[j][k]);
                }
            }
        }
    }
    *gelo = gelos;
    *portais = portales;
    *empurraveis = empurravel;
    *colidiveis = colidivel;
    *bau = baus;
    return;
}


int podemover(JOGADOR jogador, COLIDIVEIS* colidiveis, COLIDIVEIS** empurraveis)
{
    int colidiu = 1;
    COLIDIVEIS* empurravel;
    empurravel = *empurraveis;
    COLIDIVEIS* aux;
    switch(jogador.direcaoaux)
    {
        case 'n':
            for(aux = colidiveis; aux != NULL; aux = aux->prox)
            {
                if(CheckCollisionRecs((Rectangle){jogador.x + 4, jogador.y, TAMANHO - 8, 4}, aux->bloco->tamanho))
                {
                    colidiu = 0;
                    if(aux->tipo == 'E')
                    {
                        atualiza_colidiveis(&empurravel, aux->tipo, aux->bloco);
                    }
                }
            }
            break;
        case 's':
            for(aux = colidiveis; aux != NULL; aux = aux->prox)
            {
                if(CheckCollisionRecs((Rectangle){jogador.x + 4, jogador.y + TAMANHO - 4, TAMANHO - 8, 4}, aux->bloco->tamanho))
                {
                    colidiu = 0;
                    if(aux->tipo == 'E')
                    {
                        atualiza_colidiveis(&empurravel, aux->tipo, aux->bloco);
                    }
                }
            }
            break;
        case 'l':
            for(aux = colidiveis; aux != NULL; aux = aux->prox)
            {
                if(CheckCollisionRecs((Rectangle){jogador.x + TAMANHO - 4, jogador.y + 4, 4, TAMANHO - 8}, aux->bloco->tamanho))
                {
                    colidiu = 0;
                    if(aux->tipo == 'E')
                    {
                        atualiza_colidiveis(&empurravel, aux->tipo, aux->bloco);
                    }
                }
            }
            break;
        case 'o':
            for(aux = colidiveis; aux != NULL; aux = aux->prox)
            {
                if(CheckCollisionRecs((Rectangle){jogador.x, jogador.y + 4, 4, TAMANHO - 8}, aux->bloco->tamanho))
                {
                    colidiu = 0;
                    if(aux->tipo == 'E')
                    {
                        atualiza_colidiveis(&empurravel, aux->tipo, aux->bloco);
                    }
                }
            }
            break;
    }

    *empurraveis = empurravel;
    return colidiu;
}

void testar_botao(MAPA* mapa_atual, BLOCO caixa_atual, Sound botao){

    if(mapa_atual->matriz[(int)(caixa_atual.tamanho.y / TAMANHO)][(int)(caixa_atual.tamanho.x / TAMANHO)] == '0')
    {
        PlaySound(botao);
        mapa_atual->botoes_restantes -= 1;
    }
    switch(caixa_atual.transicaosentido)
    {
        case 'n':
            if(mapa_atual->matriz[(int)((caixa_atual.tamanho.y + TAMANHO) / TAMANHO)][(int)(caixa_atual.tamanho.x / TAMANHO)] == '0')
                mapa_atual->botoes_restantes += 1;
            break;
        case 's':
            if(mapa_atual->matriz[(int)((caixa_atual.tamanho.y - TAMANHO)/ TAMANHO)][(int)(caixa_atual.tamanho.x / TAMANHO)] == '0')
                mapa_atual->botoes_restantes += 1;
            break;
        case 'l':
            if(mapa_atual->matriz[(int)(caixa_atual.tamanho.y / TAMANHO)][(int)((caixa_atual.tamanho.x - TAMANHO)/ TAMANHO)] == '0')
                mapa_atual->botoes_restantes += 1;
            break;
        case 'o':
            if(mapa_atual->matriz[(int)(caixa_atual.tamanho.y / TAMANHO)][(int)((caixa_atual.tamanho.x + TAMANHO)/ TAMANHO)] == '0')
                mapa_atual->botoes_restantes += 1;
            break;
    }
}

void empurrar(MAPA* mapa_atual, COLIDIVEIS* caixas, Sound botao)
{
    COLIDIVEIS* aux;
    for(aux = caixas; aux != NULL; aux = aux->prox)
    {

        if (aux->bloco->transicao == -1){
        }
        else if(aux->bloco->transicao != 0 )
        {
            switch(aux->bloco->transicaosentido)
            {
                case 'n':
                    aux->bloco->tamanho.y -= 4;
                    break;
                case 's':
                    aux->bloco->tamanho.y += 4;
                    break;
                case 'l':
                    aux->bloco->tamanho.x += 4;
                    break;
                case 'o':
                    aux->bloco->tamanho.x -= 4;
                    break;
            }
            aux->bloco->transicao += 1;
            if(aux->bloco->transicao == 9 )
            {
                aux->bloco->transicao = 0;
                testar_botao(mapa_atual,*(aux->bloco), botao);
            }
        }


    }
}

void teleportar(JOGADOR *jogador, COLIDIVEIS *portais, COLIDIVEIS portal, Sound teleportado, COLIDIVEIS *colidiveis)
{
    int teleportavel = 1;
    COLIDIVEIS *aux, *aux2;

    for(aux = portais; aux != NULL; aux = aux->prox)
    {
        if(portal.tipo == aux->tipo && (portal.bloco->tamanho.x != aux->bloco->tamanho.x || portal.bloco->tamanho.y != aux->bloco->tamanho.y))
        {
            for(aux2 = colidiveis; aux2 != NULL; aux2 = aux2->prox)
            {
                if(CheckCollisionRecs(aux->bloco->tamanho, aux2->bloco->tamanho) || CheckCollisionRecs(portal.bloco->tamanho, aux2->bloco->tamanho))
                {
                    teleportavel = 0;
                }
            }
            if(teleportavel)
            {
                PlaySound(teleportado);
                jogador->x = aux->bloco->tamanho.x;
                jogador->y = aux->bloco->tamanho.y;
            }
            return;
        }
    }


}

void remover(COLIDIVEIS** colidiveis, COLIDIVEIS remover)
{
    COLIDIVEIS *aux, *aux2 = NULL;
    for(aux = *colidiveis; aux != NULL; aux = aux->prox)
    {
        if(remover.tipo == aux->tipo && remover.bloco->tamanho.x == aux->bloco->tamanho.x && remover.bloco->tamanho.y == aux->bloco->tamanho.y)
        {
            if(aux2 != NULL)
                aux2->prox = aux->prox;
            else
                *colidiveis = aux->prox;
            return;
        }
        aux2 = aux;

    }

}

//Função liberar
//Libera os nós de uma lista de colidíveis (os blocos em si continuam no mapa) e deixa a lista vazia
void liberar(COLIDIVEIS** lista)
{
    COLIDIVEIS *aux, *prox;
    for(aux = *lista; aux != NULL; aux = prox)
    {
        prox = aux->prox;
        free(aux);
    }
    *lista = NULL;
}

void mapa_core(JOGADOR* jogador, int *musica, int* drawgrid, int* desbloqueada)
{
    static Texture background, fogo, grass; //Carregados uma única vez, e não a cada sala ou reinício
    static Sound empurrada, botao, salaclear, teleportado, baupego, geloderretido;
    static int carregou = 0;
    if(carregou == 0)
    {
        background = LoadTexture("./images/background.png");
        fogo = LoadTexture("./images/fogo.png");
        grass = LoadTexture("images/grass0.png");
        empurrada = LoadSound("./sfx/empurrada.mp3");
        botao = LoadSound("./sfx/botao.mp3");
        salaclear = LoadSound("./sfx/salaclear.mp3");
        teleportado = LoadSound("./sfx/teleportado.mp3");
        baupego = LoadSound("./sfx/bau.mp3");
        geloderretido = LoadSound("./sfx/gelo.mp3");
        carregou = 1;
    }
    int j, k, move, distancia, poder = 0;
    MAPA mapa_atual;
    char mapa_nome[15];
    COLIDIVEIS *colidiveis = NULL, *caixas  = NULL, *empurraveis  = NULL, *aux  = NULL, *portais = NULL, *teleportaveis = NULL, *teleportar_de = NULL, *gelo = NULL, *bau = NULL, *aux2 = NULL, *aux3 = NULL;

    sprintf(mapa_nome, "sala%d.txt", jogador->sala);
    mapa_load(mapa_nome, &mapa_atual, &colidiveis, &caixas, &portais, &gelo, &bau, jogador, musica, desbloqueada);
    if(jogador->nao_escapou == 0)
    {
        return;
    }
    while(true)
    {
        FecharJanela();
        Musica(jogador->musica, *musica);
        BeginDrawing();
        ClearBackground(WHITE);
        DrawTexture(background, 0, 0, WHITE);
        //laço principal que desenha as texturas
        for(j = 0; j < LINHAS; j++){
                for(k = 0; k < COLUNAS; k++)
                {
                    if(mapa_atual.matriz[j][k] == '*' || mapa_atual.matriz[j][k] == '+' || mapa_atual.matriz[j][k] == '0')
                    {
                        DrawTexture(mapa_atual.blocos[j][k].textura, TAMANHO * k, TAMANHO * j, RAYWHITE);
                    }
                    else if(mapa_atual.matriz[j][k] == ' ')
                    {

                    }
                    else if(mapa_atual.matriz[j][k] == 'I')
                    {
                        jogador->x = k * TAMANHO;
                        jogador->y = j * TAMANHO;
                        jogador->contador  = 0;
                        jogador->animacao = 0;
                        jogador->direcao = 1;
                        jogador->direcaoaux = 'l';
                        jogador->poder = 0;
                        mapa_atual.matriz[j][k] = '*';
                        mapa_atual.blocos[j][k].textura = grass;
                        DrawTexture(grass, TAMANHO * k, TAMANHO * j, RAYWHITE);
                    }
                    else
                    {
                        DrawTexture(grass, TAMANHO * k, TAMANHO * j, RAYWHITE);
                    }
                }

        }
        for(aux = portais; aux != NULL; aux = aux->prox)
        {
            DrawTexture(aux->bloco->textura, aux->bloco->tamanho.x, aux->bloco->tamanho.y, RAYWHITE);
        }
        for(aux = colidiveis; aux != NULL; aux = aux->prox)
        {
            DrawTexture(aux->bloco->textura, aux->bloco->tamanho.x, aux->bloco->tamanho.y, RAYWHITE);
        }
        if(bau != NULL)
        {
            if(CheckCollisionRecs((Rectangle){jogador->x + 4, jogador->y + 4, TAMANHO - 8, TAMANHO - 8},bau->bloco->tamanho))
            {
                if(bau->bloco->transicao == 0)
                {
                    PlaySound(baupego);
                }
                if(bau->bloco->transicao < 15)
                {
                    bau->bloco->transicao++;
                }
                jogador->poder = 1;
            }
            else
            {
                if(bau->bloco->transicao > 0)
                {
                    bau->bloco->transicao--;
                }
            }
            DrawTextureRec(bau->bloco->textura, (Rectangle){TAMANHO * (bau->bloco->transicao / 3), 0, TAMANHO, TAMANHO}, (Vector2){bau->bloco->tamanho.x, bau->bloco->tamanho.y}, WHITE);
        }

        DrawTextureRec(jogador->skin, (Rectangle){TAMANHO * (jogador->contador / 8), TAMANHO * jogador->animacao, TAMANHO * jogador->direcao, TAMANHO}, (Vector2){jogador->x, jogador->y}, WHITE);
        jogador->contador++;
        if(IsKeyPressed(KEY_ESCAPE))
        {
            if(Config(musica, drawgrid) == 0)
            {
                EndDrawing();
                BeginDrawing();
                EndDrawing();
                EndDrawing();
                BeginDrawing();
                EndDrawing();
                for(aux = colidiveis; aux != NULL;)
                {
                    aux2 = aux->prox;
                    free(aux);
                    aux = aux2;
                }
                *desbloqueada = 0;
                jogador->nao_escapou = 0;
                break;
            }
        }
        else if(IsKeyPressed(KEY_R))
        {
            EndDrawing();
            BeginDrawing();
            EndDrawing();
            for(aux = colidiveis; aux != NULL;)
            {
                aux2 = aux->prox;
                free(aux);
                aux = aux2;
            }
            break;
        }
        else if(IsKeyDown(KEY_LEFT) || IsKeyDown(KEY_A))
        {
            liberar(&empurraveis); //Libera a lista do quadro anterior antes de montar a nova
            jogador->direcao = -1;
            jogador->direcaoaux = 'o';
            jogador->animacao = 1;
            if(podemover(*jogador, colidiveis, &empurraveis))
            {
                jogador->x -= 4;
            }
        }
        else if(IsKeyDown(KEY_RIGHT) || IsKeyDown(KEY_D))
        {
            liberar(&empurraveis); //Libera a lista do quadro anterior antes de montar a nova
            jogador->direcao = 1;
            jogador->direcaoaux = 'l';
            jogador->animacao = 1;
            if(podemover(*jogador, colidiveis, &empurraveis))
            {
                jogador->x += 4;
            }
        }
        else if(IsKeyDown(KEY_UP) || IsKeyDown(KEY_W))
        {
            liberar(&empurraveis); //Libera a lista do quadro anterior antes de montar a nova
            jogador->direcaoaux = 'n';
            jogador->animacao = 1;
           if(podemover(*jogador, colidiveis, &empurraveis))
            {
                jogador->y -= 4;
            }
        }
        else if(IsKeyDown(KEY_DOWN) || IsKeyDown(KEY_S))
        {
            liberar(&empurraveis); //Libera a lista do quadro anterior antes de montar a nova
            jogador->direcaoaux = 's';
            jogador->animacao = 1;
            if(podemover(*jogador, colidiveis, &empurraveis))
            {
                jogador->y += 4;
            }
        }
        else
        {
            jogador->animacao = 0;
        }


        if(IsKeyPressed(KEY_SPACE))
        {

            move = 1;
            switch(jogador->direcaoaux)
            {
                case 'n':
                    if(empurraveis == NULL)
                    {
                        ;
                    }
                    else if(empurraveis->prox == NULL || empurraveis->bloco->transicao == 0)
                    {
                        if(empurraveis->bloco->transicao != -1)
                        {
                            for(aux = colidiveis; aux != NULL; aux = aux->prox)
                            {
                                if(CheckCollisionRecs(aux->bloco->tamanho, (Rectangle){empurraveis->bloco->tamanho.x, empurraveis->bloco->tamanho.y - 4, TAMANHO, 4}))
                                {
                                    move = 0;
                                }
                            }
                            if(move)
                            {
                                PlaySound(empurrada);
                                empurraveis->bloco->transicao = 1;
                                empurraveis->bloco->transicaosentido = 'n';
                            }
                        }
                    }
                    else
                    {
                        distancia = jogador->x % 32;
                        if(distancia <= 16)
                        {
                            if(empurraveis->bloco->transicao != -1)
                            {
                                for(aux = colidiveis; aux != NULL; aux = aux->prox)
                                {
                                    if(CheckCollisionRecs(aux->bloco->tamanho, (Rectangle){empurraveis->bloco->tamanho.x, empurraveis->bloco->tamanho.y - 4, TAMANHO, 4}))
                                    {
                                        move = 0;
                                    }
                                }
                                if(move)
                                {
                                    PlaySound(empurrada);
                                    empurraveis->bloco->transicao = 1;
                                    empurraveis->bloco->transicaosentido = 'n';
                                }
                            }
                        }
                        else
                        {
                            if(empurraveis->bloco->transicao != -1)
                            {
                                for(aux = colidiveis; aux != NULL; aux = aux->prox)
                                {
                                    if(CheckCollisionRecs(aux->bloco->tamanho, (Rectangle){empurraveis->prox->bloco->tamanho.x, empurraveis->prox->bloco->tamanho.y - 4, TAMANHO, 4}))
                                    {
                                        move = 0;
                                    }
                                }
                                if(move)
                                {
                                    PlaySound(empurrada);
                                    empurraveis->prox->bloco->transicao = 1;
                                    empurraveis->prox->bloco->transicaosentido = 'n';
                                }
                            }
                        }


                    }
                    break;

                case 's':
                    if(empurraveis == NULL)
                    {
                        ;
                    }
                    else if(empurraveis->prox == NULL || empurraveis->bloco->transicao == 0)
                    {
                        if(empurraveis->bloco->transicao != -1)
                        {
                            for(aux = colidiveis; aux != NULL; aux = aux->prox)
                            {
                                if(CheckCollisionRecs(aux->bloco->tamanho, (Rectangle){empurraveis->bloco->tamanho.x, empurraveis->bloco->tamanho.y + TAMANHO, TAMANHO, 4}))
                                {
                                    move = 0;
                                }
                            }
                            if(move)
                            {
                                PlaySound(empurrada);
                                empurraveis->bloco->transicao = 1;
                                empurraveis->bloco->transicaosentido = 's';
                            }
                        }
                    }
                    else
                    {
                        distancia = jogador->x % 32;
                        if(distancia <= 16)
                        {
                            if(empurraveis->bloco->transicao != -1)
                            {
                                for(aux = colidiveis; aux != NULL; aux = aux->prox)
                                {
                                    if(CheckCollisionRecs(aux->bloco->tamanho, (Rectangle){empurraveis->bloco->tamanho.x, empurraveis->bloco->tamanho.y + TAMANHO, TAMANHO, 4}))
                                    {
                                        move = 0;
                                    }
                                }
                                if(move)
                                {
                                    PlaySound(empurrada);
                                    empurraveis->bloco->transicao = 1;
                                    empurraveis->bloco->transicaosentido = 's';
                                }
                            }
                        }
                        else
                        {
                            if(empurraveis->bloco->transicao != -1)
                            {
                                for(aux = colidiveis; aux != NULL; aux = aux->prox)
                                {
                                    if(CheckCollisionRecs(aux->bloco->tamanho, (Rectangle){empurraveis->prox->bloco->tamanho.x, empurraveis->prox->bloco->tamanho.y + TAMANHO, TAMANHO, 4}))
                                    {
                                        move = 0;
                                    }
                                }
                                if(move)
                                {
                                    PlaySound(empurrada);
                                    empurraveis->prox->bloco->transicao = 1;
                                    empurraveis->prox->bloco->transicaosentido = 's';
                                }
                            }
                        }


                    }
                    break;

                case 'l':
                    if(empurraveis == NULL)
                    {
                        ;
                    }
                    else if(empurraveis->prox == NULL  || empurraveis->bloco->transicao == 0)
                    {
                        if(empurraveis->bloco->transicao != -1)
                        {
                            for(aux = colidiveis; aux != NULL; aux = aux->prox)
                            {
                                if(CheckCollisionRecs(aux->bloco->tamanho, (Rectangle){empurraveis->bloco->tamanho.x  + TAMANHO, empurraveis->bloco->tamanho.y, 4, TAMANHO}))
                                {
                                    move = 0;
                                }
                            }
                            if(move)
                            {
                                PlaySound(empurrada);
                                empurraveis->bloco->transicao = 1;
                                empurraveis->bloco->transicaosentido = 'l';
                            }
                        }
                    }
                    else
                    {
                        distancia = jogador->y % 32;
                        if(distancia <= 16)
                        {
                            if(empurraveis->bloco->transicao != -1)
                            {
                                for(aux = colidiveis; aux != NULL; aux = aux->prox)
                                {
                                    if(CheckCollisionRecs(aux->bloco->tamanho, (Rectangle){empurraveis->bloco->tamanho.x  + TAMANHO, empurraveis->bloco->tamanho.y, 4, TAMANHO}))
                                    {
                                        move = 0;
                                    }
                                }
                                if(move)
                                {
                                    PlaySound(empurrada);
                                    empurraveis->bloco->transicao = 1;
                                    empurraveis->bloco->transicaosentido = 'l';
                                }
                            }
                        }
                        else
                        {
                            if(empurraveis->bloco->transicao != -1)
                            {
                                for(aux = colidiveis; aux != NULL; aux = aux->prox)
                                {
                                    if(CheckCollisionRecs(aux->bloco->tamanho, (Rectangle){empurraveis->prox->bloco->tamanho.x  + TAMANHO, empurraveis->prox->bloco->tamanho.y, 4, TAMANHO}))
                                    {
                                        move = 0;
                                    }
                                }
                                if(move)
                                {
                                    PlaySound(empurrada);
                                    empurraveis->prox->bloco->transicao = 1;
                                    empurraveis->prox->bloco->transicaosentido = 'l';
                                }
                            }
                        }
                    }
                    break;

                case 'o':
                    if(empurraveis == NULL)
                    {
                        ;
                    }
                    else if(empurraveis->prox == NULL || empurraveis->bloco->transicao == 0)
                    {
                        if(empurraveis->bloco->transicao != -1)
                        {
                            for(aux = colidiveis; aux != NULL; aux = aux->prox)
                            {
                                if(CheckCollisionRecs(aux->bloco->tamanho, (Rectangle){empurraveis->bloco->tamanho.x  - 4, empurraveis->bloco->tamanho.y, 4, TAMANHO}))
                                {
                                    move = 0;
                                }
                            }
                            if(move)
                            {
                                PlaySound(empurrada);
                                empurraveis->bloco->transicao = 1;
                                empurraveis->bloco->transicaosentido = 'o';
                            }
                        }
                    }
                    else
                    {
                        distancia = jogador->y % 32;
                        if(distancia <= 16)
                        {
                            if(empurraveis->bloco->transicao != -1)
                            {
                                for(aux = colidiveis; aux != NULL; aux = aux->prox)
                                {
                                    if(CheckCollisionRecs(aux->bloco->tamanho, (Rectangle){empurraveis->bloco->tamanho.x  - 4, empurraveis->bloco->tamanho.y, 4, TAMANHO}))
                                    {
                                        move = 0;
                                    }
                                }
                                if(move)
                                {
                                    PlaySound(empurrada);
                                    empurraveis->bloco->transicao = 1;
                                    empurraveis->bloco->transicaosentido = 'o';
                                }
                            }
                        }
                        else
                        {
                            if(empurraveis->bloco->transicao != -1)
                            {
                                for(aux = colidiveis; aux != NULL; aux = aux->prox)
                                {
                                    if(CheckCollisionRecs(aux->bloco->tamanho, (Rectangle){empurraveis->prox->bloco->tamanho.x - 4, empurraveis->prox->bloco->tamanho.y, 4, TAMANHO}))
                                    {
                                        move = 0;
                                    }
                                }
                                if(move)
                                {
                                    PlaySound(empurrada);
                                    empurraveis->prox->bloco->transicao = 1;
                                    empurraveis->prox->bloco->transicaosentido = 'o';
                                }
                            }
                        }

                    }
                    break;
            }

        }
        if(IsKeyPressed(KEY_Z))
        {
            teleportar_de = NULL;
            liberar(&teleportaveis); //Libera a lista do último uso antes de montar a nova
            for(aux = portais; aux != NULL; aux = aux->prox)
            {
                if(CheckCollisionRecs((Rectangle){jogador->x, jogador->y, TAMANHO, TAMANHO}, aux->bloco->tamanho))
                {
                    atualiza_colidiveis(&teleportaveis, aux->tipo, aux->bloco);
                }
            }
            for(aux = teleportaveis; aux != NULL; aux = aux->prox)
            {
                if(teleportar_de == NULL)
                {
                    teleportar_de = aux;
                }
                else
                {
                    if((abs(jogador->x - aux->bloco->tamanho.x) + abs(jogador->y - aux->bloco->tamanho.y)) < (abs(jogador->x - teleportar_de->bloco->tamanho.x) + abs(jogador->y - teleportar_de->bloco->tamanho.y)))
                    {
                        teleportar_de = aux;
                    }
                }
            }
            if(teleportar_de != NULL)
            {
                teleportar(jogador, portais, *teleportar_de, teleportado, colidiveis);
            }
        }

        if(IsKeyDown(KEY_X))
        {
            switch(jogador->poder)
            {
                case 1:
                    switch(jogador->direcaoaux)
                    {
                        case 'n':
                            DrawTexturePro(fogo, (Rectangle){TAMANHO * (poder / 2), 0, TAMANHO, TAMANHO},(Rectangle){jogador->x, jogador->y - 32, TAMANHO, TAMANHO},(Vector2){0,0}, 0, WHITE);
                            poder++;
                            for(aux = gelo; aux != NULL; aux = aux->prox)
                            {
                                if(CheckCollisionRecs((Rectangle){jogador->x, jogador->y - TAMANHO, TAMANHO, TAMANHO}, aux->bloco->tamanho))
                                {
                                    PlaySound(geloderretido);
                                    remover(&colidiveis, *aux);
                                    remover(&gelo, *aux);
                                }
                            }
                            break;
                        case 's':
                            DrawTexturePro(fogo, (Rectangle){TAMANHO * (poder / 2), 0, TAMANHO, TAMANHO},(Rectangle){jogador->x + TAMANHO, jogador->y + 62, TAMANHO, TAMANHO},(Vector2){0,0}, 180, WHITE);
                            poder++;
                            for(aux = gelo; aux != NULL; aux = aux->prox)
                            {
                                if(CheckCollisionRecs((Rectangle){jogador->x, jogador->y + TAMANHO, TAMANHO, TAMANHO}, aux->bloco->tamanho))
                                {
                                    PlaySound(geloderretido);
                                    remover(&colidiveis, *aux);
                                    remover(&gelo, *aux);
                                }
                            }
                            break;
                        case 'l':
                            DrawTexturePro(fogo, (Rectangle){TAMANHO * (poder / 2), 0, TAMANHO, TAMANHO},(Rectangle){jogador->x + 56, jogador->y, TAMANHO, TAMANHO},(Vector2){0,0}, 90, WHITE);
                            poder++;
                            for(aux = gelo; aux != NULL; aux = aux->prox)
                            {
                                if(CheckCollisionRecs((Rectangle){jogador->x + TAMANHO, jogador->y, TAMANHO, TAMANHO}, aux->bloco->tamanho))
                                {
                                    PlaySound(geloderretido);
                                    remover(&colidiveis, *aux);
                                    remover(&gelo, *aux);
                                }
                            }
                            break;
                        case 'o':
                            DrawTexturePro(fogo, (Rectangle){TAMANHO * (poder / 2), 0, TAMANHO, TAMANHO},(Rectangle){jogador->x - 24, jogador->y + TAMANHO, TAMANHO, TAMANHO},(Vector2){0,0}, 270, WHITE);
                            poder++;
                            for(aux = gelo; aux != NULL; aux = aux->prox)
                            {
                                if(CheckCollisionRecs((Rectangle){jogador->x - TAMANHO, jogador->y, TAMANHO, TAMANHO}, aux->bloco->tamanho))
                                {
                                    PlaySound(geloderretido);
                                    remover(&colidiveis, *aux);
                                    remover(&gelo, *aux);
                                }
                            }
                            break;
                    }
                    break;
            }

        }

        if(*drawgrid == 1)
        {
            if(IsKeyPressed(KEY_C))
            {
                if(aux3 == NULL)
                {
                    aux3 = colidiveis;
                }
                else
                {
                    aux3 = aux3->prox;

                }
            }
            if(aux3 != NULL)
            {
                DrawRectangleRec(aux3->bloco->tamanho, WHITE);
                printf("\n%c , %lf , %lf",aux3->tipo, aux3->bloco->tamanho.x, aux3->bloco->tamanho.y);
            }
            draw_grid();
        }


        EndDrawing();
        empurrar(&mapa_atual, caixas, botao);
        if(IsKeyPressed(KEY_P))
        {
            mapa_atual.botoes_restantes = 0;
        }
        if(mapa_atual.botoes_restantes == 0)
        {
            PlaySound(salaclear);
            jogador->sala++;
            EndDrawing();
            BeginDrawing();
            EndDrawing();
            for(aux = colidiveis; aux != NULL;)
            {
                aux2 = aux->prox;
                free(aux);
                aux = aux2;
            }
            break;
        }
    }
    //Libera as listas da sala (a de colidíveis já é liberada antes de sair do laço)
    liberar(&caixas);
    liberar(&portais);
    liberar(&gelo);
    liberar(&bau);
    liberar(&empurraveis);
    liberar(&teleportaveis);
}

void inicializar(int *musica, char* skin_atual, int* drawgrid, int* desbloqueada)
{
    intro(musica);
    char aux[30];
    JOGADOR personagem;
    personagem.velocidade = VELOCIDADE_PADRAO;
    personagem.sala = 0;
    personagem.nao_escapou = 1;
    sprintf(aux, "./images/%s.png", skin_atual);
    personagem.skin = LoadTexture(aux);
    sprintf(aux, "./music/%s.mp3", skin_atual);
    personagem.musica = LoadMusicStream(aux);
    while(personagem.nao_escapou)
    {
        mapa_core(&personagem, musica, drawgrid, desbloqueada);
    }
    UnloadTexture(personagem.skin); //Libera a skin e a música carregadas para esta partida
    UnloadMusicStream(personagem.musica);
}
