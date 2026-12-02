#include "platye.h"

void aplicarConfig(struct Config *ajustes, FILE *config, FILE *save)
{
    ajustes->camera.zoom = TELA_ESCALA;
    ajustes->camera.offset.x = 0;
    ajustes->camera.offset.y = 0;
    ajustes->camera.rotation = 0;
    ajustes->camera.target.x = 0;
    ajustes->camera.target.y = 0;
}
