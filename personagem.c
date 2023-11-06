//DrawTextureRec(jogador.skin, (Rectangle){QUADRADO * (jogador.contador / 5), QUADRADO, jogador.corpo.width * jogador.direcao, jogador.corpo.height}, (Vector2){jogador.corpo.x, jogador.corpo.y}, WHITE);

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

void Inicializar_Jogador()
