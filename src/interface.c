#include "interface.h"
#include <raylib.h>
#include <stdio.h>
#include <string.h>

static Sprites sprites;

static void carregar_sprites(void) {
    Image bg = LoadImage("assets/background.png");
    ImageBlurGaussian(&bg, 4);
    sprites.background = LoadTextureFromImage(bg);
    UnloadImage(bg);

    sprites.herois[0] = LoadTexture("assets/heroi1.png");
    sprites.herois[1] = LoadTexture("assets/heroi2.png");
    sprites.herois[2] = LoadTexture("assets/heroi3.png");

    sprites.inimigo = LoadTexture("assets/inimigo.png");
    sprites.chefe = LoadTexture("assets/chefe.png");

    sprites.cartas[0] = LoadTexture("assets/carta_espadada.png");
    sprites.cartas[1] = LoadTexture("assets/carta_cura.png");
    sprites.cartas[2] = LoadTexture("assets/carta_terremoto.png");
    sprites.cartas[3] = LoadTexture("assets/carta_investida.png");
    sprites.cartas[4] = LoadTexture("assets/carta_bandagem.png");
}

static void descarregar_sprites(void) {
    UnloadTexture(sprites.background);
    for (int i = 0; i < MAX_JOGADORES; i++) {
        UnloadTexture(sprites.herois[i]);
    }
    UnloadTexture(sprites.inimigo);
    UnloadTexture(sprites.chefe);
    for (int i = 0; i < NUM_CARTAS; i++) {
        UnloadTexture(sprites.cartas[i]);
    }
}

static void desenhar_textura_em(Texture2D tex, Rectangle destino, Color tint) {
    if (tex.id == 0) return;
    Rectangle origem = {0.0f, 0.0f, (float)tex.width, (float)tex.height};
    DrawTexturePro(tex, origem, destino, (Vector2){0.0f, 0.0f}, 0.0f, tint);
}

int interface_inicializar(Jogo *jogo){
    int iniciou = jogo_inicializar(jogo);
    if(iniciou == 0){
        return 0;
    } 
    InitWindow(WINDOW_WIDTH, WINDOW_HEIGHT, "Game Window");
    SetTargetFPS(60);
    carregar_sprites();
    return 1;
}

void interface_finalizar(Jogo *jogo){
    descarregar_sprites();
    jogo_finalizar(jogo);
    CloseWindow();
    return;
}

static void desenhar_personagem(const Personagem* p, Texture2D sprite, int x, int y, int tamanho_sprite, int eh_vez, Color cor_equipe) {
    Color tint = p->vivo ? WHITE : (Color){90, 90, 90, 180};
    Rectangle area_sprite = {(float)x, (float)y, (float)tamanho_sprite, (float)tamanho_sprite};

    desenhar_textura_em(sprite, area_sprite, tint);

    int info_x = x + tamanho_sprite + 12;
    int info_y = y + (tamanho_sprite / 2) - 24;
    int blarg = 150;
    int balt = 16;

    Color borda = (eh_vez && p->vivo) ? GOLD : (p->vivo ? cor_equipe : DARKGRAY);
    float espessura = (eh_vez && p->vivo) ? 3.0f : 1.5f;

    DrawRectangle(info_x - 6, info_y - 6, blarg + 12, 54, (Color){18, 20, 26, 200});
    DrawRectangleLinesEx((Rectangle){(float)(info_x - 6), (float)(info_y - 6), (float)(blarg + 12), 54.0f}, espessura, borda);

    DrawText(p->nome, info_x, info_y, 18, p->vivo ? RAYWHITE : GRAY);

    float proporcao = p->vida_max > 0 ? (float)p->vida / (float)p->vida_max : 0.0f;
    if (proporcao < 0.0f) proporcao = 0.0f;

    int by = info_y + 24;
    DrawRectangle(info_x, by, blarg, balt, (Color){80, 25, 25, 255});
    DrawRectangle(info_x, by, (int)(blarg * proporcao), balt, p->vivo ? GREEN : DARKGRAY);
    DrawRectangleLines(info_x, by, blarg, balt, RAYWHITE);

    char texto_vida[32];
    snprintf(texto_vida, sizeof(texto_vida), "%d / %d", p->vida, p->vida_max);
    DrawText(texto_vida, info_x + 6, by + 1, 14, RAYWHITE);
}

static void desenhar_cartas(Jogo *jogo){
    int largc = 108;
    int altc = 168;
    int espaco = 28;
    int total_larg = CARTAS_MAO * largc + (CARTAS_MAO - 1) * espaco;
    int xc = (WINDOW_WIDTH - total_larg) / 2;
    int yc = WINDOW_HEIGHT - altc - 34;

    int cartas_ids[CARTAS_MAO];
    int qtd = jogo_obter_mao_atual(jogo, cartas_ids);
    Vector2 mouse = GetMousePosition();

    for(int i = 0; i < qtd; i++){
        int id = cartas_ids[i];
        Carta c = jogo_obter_carta(jogo, id);
        int x = xc + i * (largc + espaco);
        Rectangle carta = (Rectangle){(float)x, (float)yc, (float)largc, (float)altc};
        bool em_cima = CheckCollisionPointRec(mouse, carta);

        if (em_cima) {
            carta.y -= 10.0f;
        }

        desenhar_textura_em(sprites.cartas[id], carta, WHITE);

        const char* resumo = c.tipo == 'C' ? TextFormat("Cura: +%d", c.efeito) : (c.area ? TextFormat("Area: %d dano", c.efeito) : TextFormat("Dano: %d", c.efeito));
        int larg_texto = MeasureText(resumo, 14);
        int lx = x + (largc - larg_texto) / 2;
        int ly = yc + altc + 6;

        DrawRectangle(x, ly - 2, largc, 20, (Color){18, 20, 26, 210});
        DrawText(resumo, lx, ly, 14, c.tipo == 'C' ? GREEN : RAYWHITE);

        if (em_cima) {
            //DrawRectangleLinesEx(carta, 3.0f, RAYWHITE);

            if(IsMouseButtonPressed(MOUSE_BUTTON_LEFT)){
                jogo_usar_carta(jogo, i + 1);
                break;
            }
        }
    }
}

static void desenhar_arena(Jogo* jogo) {
    Personagem* atual = jogo_personagem_atual(jogo);
    int eh_chefe = jogo_eh_chefe(jogo);

    desenhar_textura_em(sprites.background, (Rectangle){0.0f, 0.0f, (float)WINDOW_WIDTH, (float)WINDOW_HEIGHT}, WHITE);

    DrawRectangle(16, 12, 230, 38, (Color){18, 20, 26, 200});
    DrawText(TextFormat("COMBATE %d / %d", jogo_obter_combate_atual(jogo), NUM_COMBATES), 26, 19, 22, RAYWHITE);

    /* Aliados na esquerda */
    int qtd_jogadores = jogo_obter_quantidade_jogadores(jogo);
    for (int i = 0; i < qtd_jogadores; i++) {
        const Personagem* p = jogo_obter_jogador(jogo, i);
        desenhar_personagem(p, sprites.herois[i], 60, 68 + i * 145, 132, (p == atual), BLUE);
    }

    /* Inimigos na direita */
    int qtd_inimigos = jogo_obter_quantidade_inimigos(jogo);
    for (int i = 0; i < qtd_inimigos; i++) {
        const Personagem* p = jogo_obter_inimigo(jogo, i);
        if (eh_chefe) {
            desenhar_personagem(p, sprites.chefe, WINDOW_WIDTH - 470, 115, 240, (p == atual), RED);
        } else {
            desenhar_personagem(p, sprites.inimigo, WINDOW_WIDTH - 375, 68 + i * 145, 132, (p == atual), RED);
        }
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