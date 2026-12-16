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

/*ESTÁ DESENHANDO COMO RETÂNGULOS COM NOMES DEVE SER ALTERADO PARA OS SPRITES FUTURAMENTE*/
static void desenhar_personagem(const Personagem* p, int x, int y, int eh_vez, Color cor_equipe) {
    int largura = 260;
    int altura = 90;
    
    Color fundo = p->vivo ? (Color){40, 44, 52, 255} : (Color){30, 30, 35, 255};
    Color borda = eh_vez ? GOLD : (p->vivo ? cor_equipe : DARKGRAY);
    
    DrawRectangle(x, y, largura, altura, fundo);
    DrawRectangleLinesEx((Rectangle){(float)x, (float)y, (float)largura, (float)altura}, eh_vez ? 3.0f : 1.5f, borda);
    
    DrawText(p->nome, x + 12, y + 10, 20, p->vivo ? RAYWHITE : GRAY);
    
    //DEFINE POSICAO E TAMANHO DA BARRA DE VIDA
    int bx = x + 12;
    int by = y + 44;
    int blarg = largura - 24;
    int balt = 18;
    //DEFINE A PROPORCAO DA BARRA COM BASE NA VIDA DO PERSONAGEM
    float proporcao = p->vida_max > 0 ? (float)p->vida / (float)p->vida_max : 0.0f;
    if (proporcao < 0.0f) proporcao = 0.0f;
    
    //DESENHA O FUNDO DA BARRA (PARTE QUE APARECE QUANDO PERDE VIDA)
    DrawRectangle(bx, by, blarg, balt, (Color){80, 25, 25, 255});
    //DESENHA A BARRA VERDE
    DrawRectangle(bx, by, (int)(blarg * proporcao), balt, p->vivo ? GREEN : DARKGRAY);
    //DESENHA O CONTORNO DA BARRA
    DrawRectangleLines(bx, by, blarg, balt, RAYWHITE);
    
    char texto_vida[32];
    snprintf(texto_vida, sizeof(texto_vida), "%d / %d", p->vida, p->vida_max);
    DrawText(texto_vida, bx + 6, by + 1, 16, RAYWHITE);
}

static void desenhar_cartas(Jogo *jogo){
    int xc = 308;
    int yc = 460;
    int largc = 200;
    int altc = 250;
    Color fundo = jogo_eh_turno_jogador(jogo) ? (Color){40, 44, 52, 255} : (Color){30, 30, 35, 255};
    Color borda = jogo_eh_turno_jogador(jogo) ? GOLD : DARKGRAY;

    int cartas_ids[CARTAS_MAO];
    int qtd = jogo_obter_mao_atual(jogo, cartas_ids);

    for(int i = 0; i < qtd; i++){
        Carta c = jogo_obter_carta(jogo, cartas_ids[i]);
        int x = xc + i * 235;
        Color cor_tipo = (c.tipo == 'C') ? GREEN : RED;

        Rectangle carta = (Rectangle){(float)x, (float)yc, (float)largc, (float)altc};

        DrawRectangle(x, yc, largc, altc, fundo);
        DrawRectangleLinesEx(carta, 1.0f, borda);
        DrawText(c.nome, x + 12, yc + 12, 20, RAYWHITE);
        DrawText(c.tipo == 'C' ? "CURA" : "ATAQUE", x + 12, yc + 42, 16, cor_tipo);
        DrawText(TextFormat("%s: %d", c.tipo == 'C' ? "Cura" : "Dano", c.efeito), x + 12, yc + 70, 18, LIGHTGRAY);

        if(CheckCollisionPointRec(GetMousePosition(), carta)){
            if(IsMouseButtonPressed(MOUSE_BUTTON_LEFT)){
                jogo_usar_carta(jogo, i+1);
                break;
            }
        }
    }
}

static void desenhar_arena(Jogo* jogo) {
    Personagem* atual = jogo_personagem_atual(jogo);

    DrawText(TextFormat("COMBATE %d / %d", jogo_obter_combate_atual(jogo), NUM_COMBATES), 24, 16, 24, RAYWHITE);

    /* Aliados na esquerda */
    DrawText("HEROIS", 60, 80, 20, BLUE);
    int qtd_jogadores = jogo_obter_quantidade_jogadores(jogo);
    for (int i = 0; i < qtd_jogadores; i++) {
        const Personagem* p = jogo_obter_jogador(jogo, i);
        desenhar_personagem(p, 60, 115 + i * 110, (p == atual), BLUE);
    }

    /* Inimigos na direita */
    DrawText("INIMIGOS", WINDOW_WIDTH - 155, 80, 20, RED);
    int qtd_inimigos = jogo_obter_quantidade_inimigos(jogo);
    for (int i = 0; i < qtd_inimigos; i++) {
        const Personagem* p = jogo_obter_inimigo(jogo, i);
        desenhar_personagem(p, WINDOW_WIDTH - 320, 115 + i * 110, (p == atual), RED);
    }

    desenhar_cartas(jogo);
}


void loop_jogo(Jogo *jogo){
    float timer = 0;
    Color background = (Color){18, 20, 26, 255};
    while (!WindowShouldClose()){
        BeginDrawing();

        ClearBackground(background);
        
        EstadoJogo estado = jogo_obter_estado(jogo);

        if(estado == JOGO_EM_ANDAMENTO){
            if(!jogo_eh_turno_jogador(jogo)){
                if (timer >= 0.8f){
                    jogo_executar_turno_inimigo(jogo);
                    timer = 0;
                }
                timer += GetFrameTime();
            } else {
                timer = 0;
            }
            desenhar_arena(jogo);
        }

        if(estado == JOGO_DERROTA){
            Rectangle menu = (Rectangle){0, 0, 1280, 720};
            DrawRectangleRec(menu, RAYWHITE);
            DrawText("Você perdeu o combate!", 400, 360, 40, DARKGRAY);
            if(CheckCollisionPointRec(GetMousePosition(), menu)){
                if(IsMouseButtonPressed(MOUSE_BUTTON_LEFT)){
                    jogo_finalizar(jogo);
                    jogo_inicializar(jogo);
                }
            }
        }
        
        if(estado == JOGO_VITORIA_COMBATE){
            Rectangle menu = (Rectangle){0, 0, 1280, 720};
            DrawRectangleRec(menu, RAYWHITE);
            DrawText("Você venceu o combate!", 400, 360, 40, DARKGRAY);
            if(CheckCollisionPointRec(GetMousePosition(), menu)){
                if(IsMouseButtonPressed(MOUSE_BUTTON_LEFT)){
                    jogo_proximo_combate(jogo);
                }
            }
        }

        if(estado == JOGO_VITORIA){
            Rectangle menu = (Rectangle){0, 0, 1280, 720};
            DrawRectangleRec(menu, RAYWHITE);
            DrawText("Você venceu o jogo, parabéns!", 350, 360, 40, DARKGRAY);
            if(CheckCollisionPointRec(GetMousePosition(), menu)){
                if(IsMouseButtonPressed(MOUSE_BUTTON_LEFT)){
                    EndDrawing();
                    break;
                }
            }
        }
        
        
        EndDrawing();
    }
    return;
}