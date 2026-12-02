#include "platye.h"

void desenhaJogador(struct Jogador jogador)
{
    Vector2 posJogador, hitbox;
    posJogador.x = jogador.personagem.obj.x;
    posJogador.y = jogador.personagem.obj.y;
    hitbox.x = JOGADOR_LARGURA;
    hitbox.y = JOGADOR_ALTURA;
    DrawRectangleV(posJogador, hitbox, BLUE);
}