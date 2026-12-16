#ifndef INTERFACE_H
#define INTERFACE_H

#include "jogo.h"

#define WINDOW_WIDTH 1280
#define WINDOW_HEIGHT 720

/* Recebe o endereço do jogo e inicializa a interface, criando a janela e iniciando o jogo */
int interface_inicializar(Jogo *jogo); 
void interface_finalizar(Jogo *jogo);
void loop_jogo(Jogo *jogo);

#endif