#include "interface.h"
#include <raylib.h>
#include <stdio.h>
#include <string.h>

int interface_inicializar(Jogo *jogo){
    int iniciou = jogo_inicializar(jogo);
    if(iniciou == 0){
        return 0;
    } 
    InitWindow(WINDOW_WIDTH, WINDOW_HEIGHT, "Game Window");
    SetTargetFPS(60); 
    return 1;
}

void interface_finalizar(Jogo *jogo){
    jogo_finalizar(jogo);
    CloseWindow();
    return;
}

void loop_jogo(Jogo *jogo){
    while (!WindowShouldClose()){
        BeginDrawing();

        ClearBackground(BLACK);
        DrawText("O jogo inicializou!", 640, 360, 20, GRAY);

        EndDrawing();
    }
    return;
}