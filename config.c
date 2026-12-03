#include "platye.h"

void alterarCamera(struct Config *ajustes, struct Jogador jogador)
{
    ajustes->camera.zoom = 1;
    ajustes->camera.offset.x = TELA_LARGURA / 2;
    ajustes->camera.offset.y = TELA_ALTURA / 2;
    ajustes->camera.rotation = 0;
    ajustes->camera.target.x = (int)(jogador.personagem.obj.x + JOGADOR_LARGURA / 2);
    ajustes->camera.target.y = (int)(TELA_ALTURA / 2);
    if (ajustes->camera.target.x < TELA_LARGURA / 2)
        ajustes->camera.target.x = TELA_LARGURA / 2;
    if (ajustes->camera.target.x > COLUNAS * TAMANHO_BLOCO - TELA_LARGURA / 2)
        ajustes->camera.target.x = COLUNAS * TAMANHO_BLOCO - TELA_LARGURA / 2;
}
