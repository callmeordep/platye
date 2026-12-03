#include "platye.h"

int abrirMapa(int level, char mapa[][COLUNAS_BUFFER])
{
    int i;
    FILE *arq;
    switch (level)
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
        if (fgets(mapa[i], sizeof(mapa[i]), arq) == NULL)
        {
            printf("Erro: o arquivo tem menos de %d linhas.\n", LINHAS);
            fclose(arq);
            return 0;
        }
        mapa[i][strcspn(mapa[i], "\r\n")] = '\0';
    }
    fclose(arq);
    return 1;
}
bool verificaColisaoMapa(struct Jogador *jogador, struct Fase fase)
{
    int coluna, linha;
    Vector2 pos;
    pos.x = jogador->personagem.obj.x;
    pos.y = jogador->personagem.obj.y;
    if (pos.x < 0 || pos.x >= COLUNAS * TAMANHO_BLOCO || pos.y < 0 || pos.y >= LINHAS * TAMANHO_BLOCO)
        return true;
    coluna = pos.x / TAMANHO_BLOCO;
    linha = pos.y / TAMANHO_BLOCO;
    if (fase.mapa[linha][coluna] == '#')
        return true;
    else
        return false;
}