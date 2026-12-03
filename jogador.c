#include "platye.h"

void atualizaJogador(struct Jogador *jogador, struct Tempo *tempo, struct Fase *fase)
{
    float dx = 0;
    float x_anterior = jogador->personagem.obj.x;
    float y_anterior = jogador->personagem.obj.y;
    if (IsKeyDown(KEY_A))
        dx -= 1;
    if (IsKeyDown(KEY_D))
        dx += 1;
    if (IsKeyDown(KEY_LEFT_SHIFT))
        jogador->personagem.obj.x += dx * (jogador->personagem.obj.vx + JOGADOR_BOOST) * tempo->delta;
    else
        jogador->personagem.obj.x += dx * jogador->personagem.obj.vx * tempo->delta;
    float x = jogador->personagem.obj.x;
    float y = jogador->personagem.obj.y;
    if ((verificaLimite(x, y, fase)) || (verificaLimite(x + JOGADOR_LARGURA, y, fase)))
        jogador->personagem.obj.x = x_anterior;
    if ((verificaLimite(x, y + JOGADOR_ALTURA - 1, fase)) || (verificaLimite(x + JOGADOR_LARGURA, y + JOGADOR_ALTURA - 1, fase)))
        jogador->personagem.obj.x = x_anterior;
    x = jogador->personagem.obj.x;
    if ((verificaLimite(x, y + JOGADOR_ALTURA + 1, fase)) || (verificaLimite(x + JOGADOR_LARGURA - 1, y + JOGADOR_ALTURA + 1, fase)))
        jogador->personagem.obj.chao = true;
    else
        jogador->personagem.obj.chao = false;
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
    jogador->personagem.obj.vy += GRAVIDADE * tempo->delta;
    if (jogador->personagem.obj.vy > QUEDA_VELOCIDADE_MAX)
        jogador->personagem.obj.vy = QUEDA_VELOCIDADE_MAX;
    jogador->personagem.obj.y += jogador->personagem.obj.vy * tempo->delta;
    x = jogador->personagem.obj.x;
    y = jogador->personagem.obj.y;
    if ((verificaLimite(x, y, fase)) || (verificaLimite(x + JOGADOR_LARGURA, y, fase)))
    {
        jogador->personagem.obj.vy = 0;
        jogador->personagem.obj.y = y_anterior;
        jogador->personagem.obj.chao = true;
    }
    if ((verificaLimite(x, y + JOGADOR_ALTURA - 1, fase)) || (verificaLimite(x + JOGADOR_LARGURA, y + JOGADOR_ALTURA - 1, fase)))
    {
        jogador->personagem.obj.vy = 0;
        jogador->personagem.obj.y = y_anterior;
        jogador->personagem.obj.chao = true;
    }
    if ((verificaMorreu(jogador->personagem.obj.y)))
        abrirMapa(fase, jogador);

    verificaPonto(jogador->personagem.obj.x + JOGADOR_LARGURA / 2, jogador->personagem.obj.y + JOGADOR_ALTURA / 2, fase);
}
