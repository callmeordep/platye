#include "platye.h"

void aplicarConfig(struct Config *ajustes, FILE *config, FILE *save)
{
    ajustes->camera.zoom = 1;
    ajustes->camera.offset.x = 0;
    ajustes->camera.offset.y = 0;
    ajustes->camera.rotation = 0;
    ajustes->camera.target.x = 0;
    ajustes->camera.target.y = 0;
}
int abrirMapa(int level, char mapa[][COLUNAS])
{
    int i;
    char matriz[LINHAS][COLUNAS + 3];
    FILE *arq;
    switch (level)
    {
    case 1:
        arq = fopen("fases/fase_teste.txt", "r");
        if (arq == NULL)
        {
            perror("Erro ao abrir o arquivo");
            return 1;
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
        }
        // Remove o '\n' e '\r' do final da linha, se existirem
        mapa[i][strcspn(mapa[i], "\r\n")] = '\0';
    }
    fclose(arq);
    return 0;
}
