
#include "platye.h"
int main(void)
{
    struct Config ajustes;
    FILE *save, *config;
    EstadoJogo estado, estado_anterior;
    estado_anterior = 0;
    estado = ESTADO_CONFIG;
    save = fopen("config/saves.txt", "a+");
    if (save == NULL)
        return 1;
    config = fopen("config/config.txt", "a+");
    if (config == NULL)
        return 1;
    InitWindow((TELA_LARGURA * TELA_ESCALA), (TELA_ALTURA * TELA_ESCALA), "platye desenvolvimento");
    SetTargetFPS(FPSTARGET);
    aplicarConfig(&ajustes, config, save);

    while (!WindowShouldClose())
    {
        if (estado != estado_anterior)
        {
            switch (estado)
            {
            case ESTADO_CONFIG:
                break;
            case ESTADO_MENU:
                break;
            case ESTADO_JOGANDO:
                break;
            case ESTADO_DERROTA:
                break;
            default:
                break;
            }
            estado_anterior = estado;
        }
        BeginDrawing();
        BeginMode2D(ajustes.camera);
        ClearBackground(RAYWHITE);
        switch (estado)
        {
        case ESTADO_CONFIG:
            aplicarConfig(&ajustes, config, save);
            estado = ESTADO_JOGANDO;
            break;
        case ESTADO_MENU:
            break;
        case ESTADO_JOGANDO:
            DrawRectangle(TELA_LARGURA / 2, TELA_ALTURA / 2, JOGADOR_LARGURA, JOGADOR_ALTURA, BLUE);
            break;
        case ESTADO_DERROTA:
            break;
        default:
            break;
        }
        EndMode2D();
        EndDrawing();
    }
    CloseWindow();
    fclose(save);
    fclose(config);
    return 0;
}