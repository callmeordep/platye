#include "platye.h"

int abrirMapa(struct Fase *fase, struct Jogador *jogador)
{
    int i, j;
    FILE *arq;
    fase->total_moedas = 0;
    switch (fase->level)
    {
    case 1:
        arq = fopen("fases/fase_teste.txt", "r");
        if (arq == NULL)
        {
            perror("Erro ao abrir o arquivo");
            return 0;
        }
    default:
        break;
    }
    for (i = 0; i < LINHAS; i++)
    {
        if (fgets(fase->mapa[i], sizeof(fase->mapa[i]), arq) == NULL)
        {
            printf("Erro: o arquivo tem menos de %d linhas.\n", LINHAS);
            fclose(arq);
            return 0;
        }
        fase->mapa[i][strcspn(fase->mapa[i], "\r\n")] = '\0';
        for (j = 0; j < COLUNAS; j++)
        {
            if (fase->mapa[i][j] == 'K')
                fase->total_moedas++;
            if (fase->mapa[i][j] == 'P')
            {
                jogador->personagem.obj.x = j * TAMANHO_BLOCO;
                jogador->personagem.obj.y = i * TAMANHO_BLOCO;
            }
        }
    }
    jogador->personagem.obj.vx = 80;
    jogador->personagem.obj.vy = 0;
    jogador->personagem.obj.chao = false;
    fase->moedas = 0;
    fclose(arq);
    return 1;
}
bool verificaLimite(float posX, float posY, struct Fase *fase)
{
    int coluna, linha;
    if (posX < 0 || posX >= COLUNAS * TAMANHO_BLOCO || posY < 0 || posY >= LINHAS * TAMANHO_BLOCO)
        return true;
    coluna = posX / TAMANHO_BLOCO;
    linha = posY / TAMANHO_BLOCO;
    if (fase->mapa[linha][coluna] == '#')
        return true;
    else
        return false;
}
bool verificaPonto(float posX, float posY, struct Fase *fase)
{
    int coluna, linha;
    coluna = posX / TAMANHO_BLOCO;
    linha = posY / TAMANHO_BLOCO;
    if (fase->mapa[linha][coluna] == 'K')
    {
        fase->mapa[linha][coluna] = '.';
        fase->moedas++;
    }
    if (fase->mapa[linha][coluna] == 'S')
    {
        if (fase->moedas >= fase->total_moedas)
            return true;
        else
            return false;
    }
    else
        return false;
}
bool verificaMorreu(float posY)
{
    if (posY + JOGADOR_ALTURA >= LINHAS * TAMANHO_BLOCO)
        return true;
    else
        return false;
}