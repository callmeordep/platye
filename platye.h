#ifndef PLATYE_H
#define PLATYE_H

#include <raylib.h>
#include <stdio.h>
#include <math.h>
#include <string.h>
#include "constantes.h"

typedef enum
{
    ESTADO_MENU,
    ESTADO_CONFIG,
    ESTADO_JOGANDO,
    ESTADO_DERROTA
} EstadoJogo;

struct Objeto
{
    float x, y;
    float vx, vy;
    float dx, dy;
    float larg, altura;
    Sound andando, golpe, sofrer_dano, morte;
    bool chao;
};
struct Personagem
{
    float ataque, vida, vida_max;
    struct Objeto obj;
};
struct Menu
{
    Music menu;
    Sound digitando, clique;
    bool som;
};
struct Jogador
{
    struct Personagem;
    char nome[21];
};
struct Config
{
    Camera2D camera;
    float volume;
};

void aplicarConfig(struct Config *ajustes, FILE *config, FILE *save);

#endif