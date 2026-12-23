#include "raylib.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
#include <math.h>


#define LARGURA 1600 //Largura da tela
#define ALTURA 896 //Altura da tela
#define TEMPO_AVISO 600 //Tempo que representa os segundos (divido por 60) entre cada aviso na tela de Controles

//Tela virtual: o jogo sempre desenha em LARGURA x ALTURA, e essa imagem é escalada para caber na janela,
//com faixas pretas quando a janela tem outro formato. Assim a janela pode ser redimensionada e cabe em telas menores.
void IniciaDesenho(void);
void TerminaDesenho(void);
#define BeginDrawing() IniciaDesenho()
#define EndDrawing() TerminaDesenho()

int idioma = 0; //Idioma do jogo: 0 português, 1 inglês. Salvo em idioma.txt

//Protótipos de funções definidas mais abaixo ou em jogo.c, para que possam ser chamadas antes da definição
void SelecionadorMenus(int *opcao, int opcaoMax);
void inicializar(int *musica, char* skin_atual, int* drawgrid, int* desbloqueada);

//Função IniciaDesenho:
//Começa um quadro, desenhando na tela virtual
static RenderTexture2D telaVirtual;
static int desenhando = 0; //1 entre um BeginDrawing e o EndDrawing correspondente
void IniciaDesenho(void)
{
    if(desenhando)
        return;
    (BeginDrawing)(); //Entre parênteses chama a função da raylib, e não a macro acima
    BeginTextureMode(telaVirtual);
    desenhando = 1;
}

//Função DesenhaTelaVirtual:
//Desenha a tela virtual escalada para caber na janela, centralizada
static void DesenhaTelaVirtual(void)
{
    float escala = fminf((float)GetScreenWidth() / LARGURA, (float)GetScreenHeight() / ALTURA);
    Rectangle destino = {(GetScreenWidth() - LARGURA * escala) / 2, (GetScreenHeight() - ALTURA * escala) / 2, LARGURA * escala, ALTURA * escala};
    ClearBackground(BLACK);
    DrawTexturePro(telaVirtual.texture, (Rectangle){0, 0, LARGURA, -ALTURA}, destino, (Vector2){0, 0}, 0, WHITE); //Altura negativa: a textura fica de cabeça para baixo
}

//Função TerminaDesenho:
//Termina o quadro, mostrando a tela virtual na janela
void TerminaDesenho(void)
{
    if(desenhando)
    {
        EndTextureMode();
        DesenhaTelaVirtual();
        desenhando = 0;
    }
    else //EndDrawing extra, usado no jogo para descartar teclas já lidas: mostra de novo o último quadro
    {
        (BeginDrawing)();
        DesenhaTelaVirtual();
    }
    (EndDrawing)();
}

//Função AjustaJanela:
//Torna a janela redimensionável e a diminui, mantendo o formato, caso a tela seja menor que ela
void AjustaJanela(void)
{
    int monitor = GetCurrentMonitor();
    Vector2 posicao = GetMonitorPosition(monitor);
    float escala = fminf(GetMonitorWidth(monitor) * 0.9f / LARGURA, GetMonitorHeight(monitor) * 0.85f / ALTURA);
    if(escala < 1)
    {
        SetWindowSize(LARGURA * escala, ALTURA * escala);
        SetWindowPosition(posicao.x + (GetMonitorWidth(monitor) - LARGURA * escala) / 2, posicao.y + (GetMonitorHeight(monitor) - ALTURA * escala) / 2);
    }
    SetWindowMinSize(LARGURA / 4, ALTURA / 4);
    telaVirtual = LoadRenderTexture(LARGURA, ALTURA);
    SetTextureFilter(telaVirtual.texture, TEXTURE_FILTER_BILINEAR);
}

//Função Texto:
//Retorna o texto no idioma escolhido
const char* Texto(const char* pt, const char* en)
{
    if(idioma == 1)
        return en;
    return pt;
}

//Funções SalvaIdioma e CarregaIdioma:
//Guardam o idioma escolhido em idioma.txt, para que ele continue escolhido ao abrir o jogo de novo
void SalvaIdioma(void)
{
    FILE* arquivo = fopen("idioma.txt", "w");
    if(arquivo != NULL)
    {
        fprintf(arquivo, "%d\n", idioma);
        fclose(arquivo);
    }
}
void CarregaIdioma(void)
{
    FILE* arquivo = fopen("idioma.txt", "r");
    if(arquivo != NULL)
    {
        if(fscanf(arquivo, "%d", &idioma) != 1 || (idioma != 0 && idioma != 1))
            idioma = 0;
        fclose(arquivo);
    }
}

//Funções SalvaSkins e CarregaSkins:
//Guardam em skins.txt se a Skin Deus foi desbloqueada e qual skin está escolhida
void SalvaSkins(int desbloqueada, char* skin)
{
    FILE* arquivo = fopen("skins.txt", "w");
    if(arquivo != NULL)
    {
        fprintf(arquivo, "%d %s\n", desbloqueada, skin);
        fclose(arquivo);
    }
}
void CarregaSkins(int* desbloqueada, char* skin)
{
    int lido;
    char skinLida[40];
    FILE* arquivo = fopen("skins.txt", "r");
    if(arquivo != NULL)
    {
        if(fscanf(arquivo, "%d %39s", &lido, skinLida) == 2 && lido == 1)
        {
            *desbloqueada = 1;
            if(strcmp(skinLida, "deus") == 0)
                strcpy(skin, "deus");
        }
        fclose(arquivo);
    }
}

//Função Musica:
//Dados uma musica e uma variavel que representa se o jogo está mutado, toca música caso o jogo não esteja mutado
void Musica(Music som, int musica)
{
    if(musica == 1)//Caso a música não esteja mutada
    {
        PlayMusicStream(som);
        UpdateMusicStream(som);
    }
}

//Função FecharJanela
//Fecha o jogo caso o botão de fechar da janela seja clicado
void FecharJanela(void)
{
    if(WindowShouldClose())
    {
        CloseAudioDevice();
        CloseWindow();
        exit(0);
    }
}

char* Skins(int* musica, int desbloqueada)
{
    static Sound selecionar; //Carregados uma única vez, e não a cada vez que o menu é aberto
    static Music som;
    static int carregou = 0;
    int config = 1, opcaoConfig = 1;
    if(carregou == 0)
    {
        selecionar = LoadSound("./sfx/selecionar.mp3");
        som = LoadMusicStream("./music/intrasport.mp3");
        carregou = 1;
    }
    EndDrawing();
    while(config == 1)
    {
        FecharJanela();
        BeginDrawing();
        Musica(som, *musica);
        ClearBackground(BLACK);
		//Desenho dos retângulos das opções
        DrawRectangle(LARGURA / 8, ALTURA * 1 / 10, LARGURA * 6 / 8, ALTURA / 12, LIME);
        DrawRectangle(LARGURA / 8 , ALTURA * 2.5 / 10, LARGURA * 6 / 8, ALTURA / 12, LIME);
          switch(opcaoConfig)
        {//Para cada opção selecionada, é desenhado um retângulo por cima do primeiro mostrando qual está selecionada
            case 1: //Opção voltar
                DrawRectangle(LARGURA / 8, ALTURA * 1 / 10, LARGURA * 6 / 8, ALTURA / 12, DARKGREEN);
                if(IsKeyPressed(KEY_ENTER))
                {
                    PlaySound(selecionar);
                    return "personagem";
                }
                break;
            case 2://Opção controles
                DrawRectangle(LARGURA / 8 , ALTURA * 2.5 / 10, LARGURA * 6 / 8, ALTURA / 12, DARKGREEN);
                if(IsKeyPressed(KEY_ENTER) && desbloqueada == 1)
                {
                    PlaySound(selecionar);
                    return "deus";
                }
                break;
        }
		//Textos das opções
        DrawText(Texto("Skin Padrao", "Default Skin"), LARGURA / 2 - (MeasureText(Texto("Skin Padrao", "Default Skin"), 60) / 2), ALTURA * 1 / 10, 60, WHITE);
        if(desbloqueada == 1)
            DrawText(Texto("Skin Deus", "God Skin"), LARGURA / 2 - (MeasureText(Texto("Skin Deus", "God Skin"), 60) / 2), ALTURA * 2.5 / 10, 60, WHITE);

        if(IsKeyPressed(KEY_ESCAPE))
        {
            config = 0; //Quebra o laço ao apertar esc
        }
        SelecionadorMenus(&opcaoConfig, 2); //Permite a seleção das opções com WASD ou as setas
        EndDrawing();
    }
    return NULL; //Esc sai sem escolher uma skin
}
//Função Controles:
//Mostra ao jogador a tela dos controles, enquanto toca um aviso para que o jogo continue a cada 10 segundos. Caso uma tecla seja apertada, retorna 1, avisando que a função já foi exibida uma vez
int Controles(Music som, int musica, Sound selecionar)
{
    static Sound introducao; //Carregados uma única vez, e não a cada vez que a tela é aberta
    static Texture textura, texturaIngles;
    static int carregou = 0;
    if(carregou == 0)
    {
        introducao = LoadSound("./sfx/introducao.mp3");
        textura = LoadTexture("./images/controles.png");
        texturaIngles = LoadTexture("./images/controlesIngles.png"); //Tela de controles em inglês
        carregou = 1;
    }
    int k = TEMPO_AVISO;//Começa em 600 para que  o audio seja tocado imeditamente
    while(!(IsKeyPressed(KEY_W) || IsKeyPressed(KEY_A) || IsKeyPressed(KEY_S) || IsKeyPressed(KEY_D) || IsKeyPressed(KEY_LEFT) || IsKeyPressed(KEY_RIGHT) || IsKeyPressed(KEY_UP) || IsKeyPressed(KEY_DOWN) || IsKeyPressed(KEY_SPACE) || IsKeyPressed(KEY_ENTER) || IsKeyPressed(KEY_Z) || IsKeyPressed(KEY_R)|| IsKeyPressed(KEY_C) || IsKeyPressed(KEY_X) || IsKeyPressed(KEY_ESCAPE)))
    {//Caso qualquer tecla dentre os controles seja pressionada sai do loop
        FecharJanela();
        if(k == TEMPO_AVISO) //Constante que vale 600 e representa que se passaram 60 segundos
        {
            PlaySound(introducao);
            k = 0; //Reinicia o contador
        }
        k++; //Vai aumentando e contando o tempo da repetição
        BeginDrawing();
        Musica(som, musica);
        if(idioma == 1)
            DrawTexture(texturaIngles, 0, 0, RAYWHITE); //Desenha a imagem com os controles
        else
            DrawTexture(textura, 0, 0, RAYWHITE); //Desenha a imagem com os controles
        EndDrawing();
    }
    PlaySound(selecionar);
    EndDrawing();
    return 1; //Retorna 1 para evitar que a tela de opções seja exibida mais de uma vez
}

//Função SelecionadorMenus
//Serve para navegar um menu, alterando o valor de uma variável de opção baseado na tecla clicada com um limite maximo e começando por 1
void SelecionadorMenus(int *opcao, int opcaoMax)
{
    if((IsKeyPressed(KEY_UP) || IsKeyPressed(KEY_W)) && *opcao > 1)
    {
        (*opcao)--;
    }
    else if((IsKeyPressed(KEY_DOWN) || IsKeyPressed(KEY_S)) && *opcao < opcaoMax)
    {
        (*opcao)++;
    }
}

//Função config
//Abre o menu de configurações
int Config(int *musica, int* drawgrid)
{
    static Sound voltar, selecionar; //Carregados uma única vez, e não a cada vez que o menu é aberto
    static Music som;
    static int carregou = 0;
    int config = 1, opcaoConfig = 1;
    if(carregou == 0)
    {
        voltar = LoadSound("./sfx/voltar.mp3");
        selecionar = LoadSound("./sfx/selecionar.mp3");
        som = LoadMusicStream("./music/intrasport.mp3");
        carregou = 1;
    }
    EndDrawing();
    while(config == 1)
    {
        FecharJanela();
        BeginDrawing();
        Musica(som, *musica);
        ClearBackground(BLACK);
		//Desenho dos retângulos das opções
        DrawRectangle(LARGURA / 8, ALTURA * 0.75 / 10, LARGURA * 6 / 8, ALTURA / 12, LIME);
        DrawRectangle(LARGURA / 8 , ALTURA * 2 / 10, LARGURA * 6 / 8, ALTURA / 12, LIME);
        DrawRectangle(LARGURA / 8, ALTURA * 3.25 / 10, LARGURA * 6 / 8, ALTURA / 12, LIME);
        DrawRectangle(LARGURA / 8, ALTURA * 4.5 / 10, LARGURA * 6 / 8, ALTURA / 12, LIME);
        DrawRectangle(LARGURA / 8, ALTURA * 5.75 / 10, LARGURA * 6 / 8, ALTURA / 12, LIME);
        DrawRectangle(LARGURA / 8, ALTURA * 7 / 10, LARGURA * 6 / 8, ALTURA / 12, LIME);
        DrawRectangle(LARGURA / 8, ALTURA * 8.25 / 10, LARGURA * 6 / 8, ALTURA / 12, LIME);
        switch(opcaoConfig)
        {//Para cada opção selecionada, é desenhado um retângulo por cima do primeiro mostrando qual está selecionada
            case 1: //Opção voltar
                DrawRectangle(LARGURA / 8, ALTURA * 0.75 / 10, LARGURA * 6 / 8, ALTURA / 12, DARKGREEN);
                if(IsKeyPressed(KEY_ENTER))
                {
                    PlaySound(selecionar);
                    PlaySound(voltar);
                    config = 0; //Quebra o laço e sai das configurações
                }
                break;
            case 2://Opção controles
                DrawRectangle(LARGURA / 8 , ALTURA * 2 / 10, LARGURA * 6 / 8, ALTURA / 12, DARKGREEN);
                if(IsKeyPressed(KEY_ENTER))
                {
                    if(IsKeyPressed(KEY_ENTER))
                    {
                        PlaySound(selecionar);
                        EndDrawing();
                        Controles(som, *musica, selecionar); //Abre a tela de controles
                    }
                }
                break;
            case 3://Draw Grid
                DrawRectangle(LARGURA / 8, ALTURA * 3.25 / 10, LARGURA * 6 / 8, ALTURA / 12, DARKGREEN);
                if(IsKeyPressed(KEY_ENTER))
                {
                    PlaySound(selecionar);
                    if(*drawgrid)
                    {
                        *drawgrid = 0;
                    }
                    else
                    {
                        *drawgrid = 1;
                    }
                }
                break;
            case 4://Opção mutar/desmutar musica
                DrawRectangle(LARGURA / 8, ALTURA * 4.5 / 10, LARGURA * 6 / 8, ALTURA / 12, DARKGREEN);
                if(IsKeyPressed(KEY_ENTER))
                {
                    PlaySound(selecionar);
                    if(*musica == 1) //Caso o jogo esteja desmutado
                    {
                        *musica = 0; //Muta o jogo
                    }
                    else if(*musica == 0) //Caso o jogo esteja mutado
                    {
                        *musica = 1; //Desmuta o jogo
                    }
                }
                break;
            case 5: //Formatar Jogo
                DrawRectangle(LARGURA / 8, ALTURA * 5.75 / 10, LARGURA * 6 / 8, ALTURA / 12, DARKGREEN);
                if(IsKeyPressed(KEY_ENTER))
                {
                    PlaySound(selecionar);
                    return 0;
                }
                break;

            case 6: //Sair do Jogo
                DrawRectangle(LARGURA / 8, ALTURA * 7 / 10, LARGURA * 6 / 8, ALTURA / 12, DARKGREEN);
                if(IsKeyPressed(KEY_ENTER))
                {
                    PlaySound(selecionar);
                    exit(0);
                }
                break;

            case 7: //Idioma
                DrawRectangle(LARGURA / 8, ALTURA * 8.25 / 10, LARGURA * 6 / 8, ALTURA / 12, DARKGREEN);
                if(IsKeyPressed(KEY_ENTER))
                {
                    PlaySound(selecionar);
                    idioma = !idioma; //Alterna entre português e inglês
                    SalvaIdioma();
                }
                break;

        }
		//Textos das opções
        DrawText(Texto("Voltar", "Back"), LARGURA / 2 - (MeasureText(Texto("Voltar", "Back"), 60) / 2), ALTURA * 0.75 / 10, 60, WHITE);
        DrawText(Texto("Controles", "Controls"), LARGURA / 2 - (MeasureText(Texto("Controles", "Controls"), 60) / 2), ALTURA * 2 / 10, 60, WHITE);
        DrawText("Draw Grid", LARGURA / 2 - (MeasureText("Draw Grid", 60) / 2), ALTURA * 3.25 / 10, 60, WHITE);
        DrawText(Texto("Mutar/Desmutar Musica", "Mute/Unmute Music"), LARGURA / 2 - (MeasureText(Texto("Mutar/Desmutar Musica", "Mute/Unmute Music"), 60) / 2), ALTURA * 4.5 / 10, 60, WHITE);
        DrawText(Texto("Formatar Jogo", "Reset Game"), LARGURA / 2 - (MeasureText(Texto("Formatar Jogo", "Reset Game"), 60) / 2), ALTURA * 5.75 / 10, 60, WHITE);
        DrawText(Texto("Sair do Jogo", "Quit Game"), LARGURA / 2 - (MeasureText(Texto("Sair do Jogo", "Quit Game"), 60) / 2), ALTURA * 7 / 10, 60, WHITE);
        DrawText(Texto("Idioma: Portugues", "Language: English"), LARGURA / 2 - (MeasureText(Texto("Idioma: Portugues", "Language: English"), 60) / 2), ALTURA * 8.25 / 10, 60, WHITE);

        if(IsKeyPressed(KEY_ESCAPE))
        {
            config = 0; //Quebra o laço ao apertar esc
        }
        SelecionadorMenus(&opcaoConfig, 7); //Permite a seleção das opções com WASD ou as setas
        EndDrawing();
    }
    return 1;
}

void Menu()
{
    int desbloqueada = 0;
    int drawgrid = 0;
    int fechar = 0, musica = 1, opcao = 1, iniciou = 0;
    char nomeDoJogo[40] = {"O Mago Perdido"};
    char skinPadrao[40] = {"personagem"};
    char* skinEscolhida; //Skin retornada pelo menu de skins
    SetConfigFlags(FLAG_WINDOW_RESIZABLE); //Janela redimensionável: a imagem é escalada para caber
    InitWindow(LARGURA, ALTURA, nomeDoJogo);//Inicializa janela, com certo tamanho e título
    AjustaJanela(); //Diminui a janela caso a tela seja menor e cria a tela virtual
    InitAudioDevice();//Inicia dispostivi de som
    SetTargetFPS(60);// Ajusta a execução do jogo para 60 frames por segundo
	//Carregando musicas
    Music intrasport = LoadMusicStream("./music/intrasport.mp3");
	//Carregando efeitos sonoros
    Sound selecionar = LoadSound("./sfx/selecionar.mp3");
    Sound novoJogo = LoadSound("./sfx/novoJogo.mp3");
    Sound config = LoadSound("./sfx/config.mp3");
    Sound skins = LoadSound("./sfx/skins.mp3");
    Sound sair = LoadSound("./sfx/sair.mp3");

    SetRandomSeed(time(NULL));
    SetExitKey(KEY_NULL);
    CarregaIdioma(); //Idioma e skins escolhidos da última vez
    CarregaSkins(&desbloqueada, skinPadrao);
    while (fechar == 0)
{
        FecharJanela();

        if(iniciou == 0) //Tela de controles, exibida uma única vez ao iniciar o jogo
        {
            iniciou = Controles(intrasport, musica, selecionar);
        }
        BeginDrawing();
        ClearBackground(BLACK);
		//Titulo
        DrawRectangle(LARGURA / 2 - (MeasureText(nomeDoJogo, 80) / 2), ALTURA * 0.25 / 10, MeasureText(nomeDoJogo, 80), ALTURA / 10, BLUE);
        DrawText(nomeDoJogo, (LARGURA / 2) - (MeasureText(nomeDoJogo, 80) / 2), ALTURA * 0.25 / 10 , 80, WHITE);
        //Retangulos das opções
        DrawRectangle(LARGURA / 4, ALTURA * 1.75 / 10, LARGURA / 2, ALTURA / 12, RED);
        DrawRectangle(LARGURA / 4 , ALTURA * 3.25 / 10, LARGURA / 2, ALTURA / 12, RED);
        DrawRectangle(LARGURA / 4, ALTURA * 4.75 / 10, LARGURA / 2, ALTURA / 12, RED);
        DrawRectangle(LARGURA / 4, ALTURA * 6.25 / 10, LARGURA / 2, ALTURA / 12, RED);
        DrawRectangle(LARGURA / 4, ALTURA * 7.75 / 10, LARGURA / 2, ALTURA / 12, RED);
        DrawRectangle(LARGURA / 4, ALTURA * 9.25 / 10, LARGURA / 2, ALTURA / 12, RED);


        //--------------------------------------------------------------------------------------
        //Opcções do Menu Principal
        //--------------------------------------------------------------------------------------
        switch(opcao) //Retangulos são desenhados por cima dos originais pra mostrar a opção selecionada
        {
            //--------------------------------------------------------------------------------------
            //Jogar
            //--------------------------------------------------------------------------------------
            case 1:
                DrawRectangle(LARGURA / 4, ALTURA * 1.75 / 10, LARGURA / 2, ALTURA / 12, (Color){80, 3, 6, 255});
                if(IsKeyPressed(KEY_ENTER))
                {
                    if(desbloqueada == 0)
                    {
                        strcpy(skinPadrao, "personagem");
                    }
                    PlaySound(selecionar);
                    PlaySound(novoJogo);
                    inicializar(&musica, skinPadrao, &drawgrid, &desbloqueada);
                    SalvaSkins(desbloqueada, skinPadrao); //Guarda o desbloqueio ao terminar o jogo, ou o bloqueio ao formatar
                }
                break;
             //--------------------------------------------------------------------------------------
             //Configurações
             //--------------------------------------------------------------------------------------
            case 2:
                DrawRectangle(LARGURA / 4, ALTURA * 3.25 / 10, LARGURA / 2, ALTURA / 12, (Color){80, 3, 6, 255});
                if(IsKeyPressed(KEY_ENTER))
                {
                    PlaySound(selecionar);
                    PlaySound(config);
                    if(Config(&musica, &drawgrid) == 0) //Abre o menu de configurações
                    {
                        desbloqueada = 0;
                        SalvaSkins(desbloqueada, skinPadrao);
                    }
                }
                break;
			//--------------------------------------------------------------------------------------
            //Selecionar Skin
            //--------------------------------------------------------------------------------------
            case 3:
                DrawRectangle(LARGURA / 4, ALTURA * 4.75 / 10, LARGURA / 2, ALTURA / 12, (Color){80, 3, 6, 255});
                if(IsKeyPressed(KEY_ENTER))
                {
                    PlaySound(selecionar);
                    PlaySound(skins);
                    skinEscolhida = Skins(&musica, desbloqueada);
                    if(skinEscolhida != NULL) //NULL quando o jogador sai com Esc sem escolher
                    {
                        strcpy(skinPadrao, skinEscolhida);
                        SalvaSkins(desbloqueada, skinPadrao);
                    }
                }
                break;
			//--------------------------------------------------------------------------------------
            //Formatar Jogo
            //--------------------------------------------------------------------------------------
            case 4:
                DrawRectangle(LARGURA / 4, ALTURA * 6.25 / 10, LARGURA / 2, ALTURA / 12, (Color){80, 3, 6, 255});
                if(IsKeyPressed(KEY_ENTER))
                {
                    PlaySound(selecionar);
                    desbloqueada = 0;
                    SalvaSkins(desbloqueada, skinPadrao);
                }
                break;
			//--------------------------------------------------------------------------------------
            //Draw Grid
            //--------------------------------------------------------------------------------------
            case 5:
                DrawRectangle(LARGURA / 4, ALTURA * 7.75 / 10, LARGURA / 2, ALTURA / 12, (Color){80, 3, 6, 255});
                if(IsKeyPressed(KEY_ENTER))
                {
                    PlaySound(selecionar);
                    if(drawgrid)
                    {
                        drawgrid = 0;
                    }
                    else
                    {
                        drawgrid = 1;
                    }
                }
                break;
			//--------------------------------------------------------------------------------------
            //Sair
            //--------------------------------------------------------------------------------------
            case 6:
                DrawRectangle(LARGURA / 4, ALTURA * 9.25 / 10, LARGURA / 2, ALTURA / 12, (Color){80, 3, 6, 255});
                if(IsKeyPressed(KEY_ENTER))
                {
                    PlaySound(sair);
                    PlaySound(selecionar);
                    WaitTime(2); //Tempo para mensagem de despedida ser tocado
                    fechar = 1; //Faz o loop principal ser quebrado e o jogo se fechar
                }
                break;
            default:
                break;

        }

        //Textos das opções do menu principal
        DrawText(Texto("Jogar", "Play"), LARGURA / 2 - (MeasureText(Texto("Jogar", "Play"), 60) / 2), ALTURA * 1.75 / 10, 60, WHITE);
        DrawText(Texto("Config", "Settings"), LARGURA / 2 - (MeasureText(Texto("Config", "Settings"), 60) / 2), ALTURA * 3.25 / 10, 60, WHITE);
        DrawText("Skins", LARGURA / 2 - (MeasureText("Skins", 60) / 2), ALTURA * 4.75 / 10, 60, WHITE);
        DrawText(Texto("Formatar Jogo", "Reset Game"), LARGURA / 2 - (MeasureText(Texto("Formatar Jogo", "Reset Game"), 60) / 2), ALTURA * 6.25 / 10, 60, WHITE);
        DrawText("Draw Grid", LARGURA / 2 - (MeasureText("Draw Grid", 60) / 2), ALTURA * 7.75 / 10, 60, WHITE);
        DrawText(Texto("Sair", "Quit"), LARGURA / 2 - (MeasureText(Texto("Sair", "Quit"), 60) / 2), ALTURA * 9.25 / 10, 60, WHITE);
        //Mudar opção marcada
        SelecionadorMenus(&opcao, 6);
        Musica(intrasport, musica);
        EndDrawing();
    }
    CloseAudioDevice();
    CloseWindow();
    return;
}
