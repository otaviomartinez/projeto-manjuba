#ifndef INTERFACE_H
#define INTERFACE_H

#include <raylib.h>
#include "jogo.h"

typedef struct {
    Texture2D background;
    Texture2D herois[MAX_JOGADORES];
    Texture2D inimigo;
    Texture2D chefe;
    Texture2D cartas[NUM_CARTAS];
} Sprites;


#define WINDOW_WIDTH 1280
#define WINDOW_HEIGHT 720

/* Recebe o endereço do jogo e inicializa a interface, criando a janela e iniciando o jogo */
int interface_inicializar(Jogo *jogo); 
void interface_finalizar(Jogo *jogo);
void loop_jogo(Jogo *jogo);

#endif