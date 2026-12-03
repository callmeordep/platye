#include "platye.h"

void atualizaJogador(struct Jogador *jogador, struct Tempo *tempo)
{
    float dx = 0;
    if (IsKeyDown(KEY_A))
        dx -= 1;
    if (IsKeyDown(KEY_D))
        dx += 1;
    if (IsKeyDown(KEY_LEFT_SHIFT))
        jogador->personagem.obj.x += dx * (jogador->personagem.obj.vx + JOGADOR_BOOST) * tempo->delta;
    else
        jogador->personagem.obj.x += dx * jogador->personagem.obj.vx * tempo->delta;
    if (IsKeyPressed(KEY_SPACE) && jogador->personagem.obj.chao)
    {
        jogador->personagem.obj.vy = PULO_VELOCIDADE;
        jogador->personagem.obj.chao = false;
    }
    if (IsKeyUp(KEY_SPACE) && !jogador->personagem.obj.chao)
    {
        if (jogador->personagem.obj.vy < PULO_VELOCIDADE_MIN)
            jogador->personagem.obj.vy = PULO_VELOCIDADE_MIN;
    }
    if (!jogador->personagem.obj.chao)
    {
        jogador->personagem.obj.vy += GRAVIDADE * tempo->delta;
        if (jogador->personagem.obj.vy > QUEDA_VELOCIDADE_MAX)
            jogador->personagem.obj.vy = QUEDA_VELOCIDADE_MAX;
        jogador->personagem.obj.y += jogador->personagem.obj.vy * tempo->delta;
    }
    if (jogador->personagem.obj.x < 0)
        jogador->personagem.obj.x = 0;
    if (jogador->personagem.obj.x > TELA_LARGURA - JOGADOR_LARGURA)
        jogador->personagem.obj.x = TELA_LARGURA - JOGADOR_LARGURA;
    if (jogador->personagem.obj.y > TELA_ALTURA - JOGADOR_ALTURA)
    {
        jogador->personagem.obj.y = TELA_ALTURA - JOGADOR_ALTURA;
        jogador->personagem.obj.vy = 0;
        jogador->personagem.obj.chao = true;
    }
}
