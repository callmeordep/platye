
#include "platye.h"
int main(void)
{
    struct Config ajustes;
    struct Jogador jogador;
    struct Tempo tempo;
    struct Fase fase;
    FILE *save, *config;
    EstadoJogo estado, estado_anterior;
    estado_anterior = 0;
    estado = ESTADO_JOGANDO;
    fase.level = 1;
    save = fopen("config/saves.txt", "a+");
    if (save == NULL)
        return 1;
    config = fopen("config/config.txt", "a+");
    if (config == NULL)
        return 1;
    SetConfigFlags(FLAG_VSYNC_HINT | FLAG_WINDOW_RESIZABLE);
    InitWindow((TELA_LARGURA * TELA_ESCALA), (TELA_ALTURA * TELA_ESCALA), "platye desenvolvimento");
    SetWindowMinSize(TELA_LARGURA, TELA_ALTURA);
    RenderTexture2D alvo = LoadRenderTexture(TELA_LARGURA, TELA_ALTURA);
    SetTextureFilter(alvo.texture, TEXTURE_FILTER_POINT);
    SetTargetFPS(GetMonitorRefreshRate(GetCurrentMonitor()));
    Rectangle origem = {0, 0, TELA_LARGURA, -TELA_ALTURA};
    Rectangle destino;
    aplicarConfig(&ajustes, config, save);
    while (!WindowShouldClose())
    {
        tempo.delta = GetFrameTime();
        verificarJanela(&destino);
        if (estado != estado_anterior)
        {
            switch (estado)
            {
            case ESTADO_CONFIG:
                break;
            case ESTADO_MENU:
                break;
            case ESTADO_JOGANDO:
                if (!abrirMapa(fase.level, fase.mapa))
                    return 1;
                jogador.personagem.obj.x = TELA_LARGURA / 2;
                jogador.personagem.obj.y = TELA_ALTURA - JOGADOR_ALTURA;
                jogador.personagem.obj.vx = 100;
                jogador.personagem.obj.vy = 0;
                jogador.personagem.obj.chao = true;
                break;
            case ESTADO_DERROTA:
                break;
            default:
                break;
            }
            estado_anterior = estado;
        }
        //------ CAMPO PARA ATUALIZAR VARIAVEIS E LÓGICA DO JOGO --------//
        switch (estado)
        {
        case ESTADO_MENU:
            break;
        case ESTADO_JOGANDO:
            atualizaJogador(&jogador, &tempo);
            break;
        case ESTADO_DERROTA:
            break;
        default:
            break;
        }
        //----------------------------------------------------------------*
        //------------CAMPOS PARA DESENHAR NA TELA-----------------------//
        BeginTextureMode(alvo);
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
            lerMapa(fase.mapa);
            desenhaJogador(jogador);
            break;
        case ESTADO_DERROTA:
            break;
        default:
            break;
        }
        EndMode2D();
        EndTextureMode();
        BeginDrawing();
        ClearBackground(BLACK);
        DrawTexturePro(alvo.texture, origem, destino, (Vector2){0, 0}, 0, WHITE);
        EndDrawing();
        //-----------------------------------------------------------------*
    }
    UnloadRenderTexture(alvo);
    CloseWindow();
    fclose(save);
    fclose(config);
    return 0;
}