#include "platye.h"

void lerMapa(char mapa[][COLUNAS_BUFFER])
{
    int i, j;
    Vector2 coord, bloco;
    Color cor;
    bloco.x = TAMANHO_BLOCO;
    bloco.y = TAMANHO_BLOCO;
    for (i = 0; i < LINHAS; i++)
    {
        for (j = 0; j < COLUNAS; j++)
        {
            coord.x = j * TAMANHO_BLOCO;
            coord.y = i * TAMANHO_BLOCO;
            if (mapa[i][j] == '#')
                cor = GREEN;
            else if (mapa[i][j] == '.')
                cor = BLUE;
            else if (mapa[i][j] == 'K')
                cor = YELLOW;
            else if (mapa[i][j] == 'S')
                cor = BROWN;
            else if (mapa[i][j] != 'P')
                cor = BLACK;
            DrawRectangleV(coord, bloco, cor);
        }
    }
};
void desenhaJogador(struct Jogador jogador)
{
    Vector2 posJogador, hitbox;
    posJogador.x = jogador.personagem.obj.x;
    posJogador.y = jogador.personagem.obj.y;
    hitbox.x = JOGADOR_LARGURA;
    hitbox.y = JOGADOR_ALTURA;
    DrawRectangleV(posJogador, hitbox, GRAY);
}
void verificarJanela(Rectangle *destino)
{
    if (IsKeyPressed(KEY_F11))
        ToggleFullscreen();
    int escala;
    int largura = GetScreenWidth();
    int altura = GetScreenHeight();
    if (largura / TELA_LARGURA > altura / TELA_ALTURA)
        escala = altura / TELA_ALTURA;
    else
        escala = largura / TELA_LARGURA;
    Rectangle destino_atual = {(largura - TELA_LARGURA * escala) / 2, (altura - TELA_ALTURA * escala) / 2, TELA_LARGURA * escala, TELA_ALTURA * escala};
    *destino = destino_atual;
}