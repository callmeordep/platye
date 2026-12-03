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
bool verificaColisaoMapa(float posX, float posY, struct Fase fase)
{
    int coluna, linha;
    if (posX < 0 || posX >= COLUNAS * TAMANHO_BLOCO || posY < 0 || posY >= LINHAS * TAMANHO_BLOCO)
        return true;
    coluna = posX / TAMANHO_BLOCO;
    linha = posY / TAMANHO_BLOCO;
    if (fase.mapa[linha][coluna] == '#')
        return true;
    else
        return false;
}