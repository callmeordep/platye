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
struct Fase
{
    char mapa[LINHAS][COLUNAS_BUFFER];
    int level;
    int moedas, total_moedas;
};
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
    struct Personagem personagem;
    char nome[21];
};
struct Config
{
    Camera2D camera;
    float volume;
};
struct Tempo
{
    float delta;
    float tempo_total;
};
void aplicarConfig(struct Config *ajustes, FILE *config, FILE *save);
void desenhaJogador(struct Jogador jogador);
void atualizaJogador(struct Jogador *jogador, struct Tempo *tempo, struct Fase *fase);
void verificarJanela(Rectangle *destino);
int abrirMapa(struct Fase *fase, struct Jogador *jogador);
void lerMapa(char mapa[][COLUNAS_BUFFER]);
bool verificaLimite(float posX, float posY, struct Fase *fase);
bool verificaPonto(float posX, float posY, struct Fase *fase);
bool verificaMorreu(float posY);

#endif