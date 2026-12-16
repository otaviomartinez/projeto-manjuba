#include <assert.h>
#include <stdio.h>
#include <string.h>
#include "../src/batalha.h"

static void testar_alvos_e_estados_basicos(void) {
    Batalha b = {0};

    b.jogadores[0] = criar_personagem("Felipe", 30, 30, 5, 1, 0);
    b.jogadores[1] = criar_personagem("Rhedy", 30, 30, 4, 1, 1);
    b.quantidade_jogadores = 2;

    b.inimigos[0] = criar_personagem("Culpa", 20, 20, 3, 0, 0);
    b.inimigos[1] = criar_personagem("Mentira", 20, 20, 2, 0, 0);
    b.quantidade_inimigos = 2;

    /* Todos vivos */
    Personagem* alvo_inimigo = encontrar_alvo(&b, 1);
    Personagem* alvo_jogador = encontrar_alvo(&b, 0);
    assert(alvo_inimigo == &b.inimigos[0]);
    assert(strcmp(alvo_inimigo->nome, "Culpa") == 0);
    assert(alvo_jogador == &b.jogadores[0]);
    assert(strcmp(alvo_jogador->nome, "Felipe") == 0);
    assert(verificar_fim_batalha(&b) == EM_ANDAMENTO);
    assert(b.estado == EM_ANDAMENTO);

    /* Primeiro inimigo derrotado -> alvo passa a ser o proximo vivo */
    tomar_dano(&b.inimigos[0], 20, b.inimigos[0].vivo);
    assert(b.inimigos[0].vivo == 0);
    assert(encontrar_alvo(&b, 1) == &b.inimigos[1]);
    assert(verificar_fim_batalha(&b) == EM_ANDAMENTO);

    /* Primeiro jogador derrotado -> inimigo mira no proximo aliado vivo */
    tomar_dano(&b.jogadores[0], 30, b.jogadores[0].vivo);
    assert(b.jogadores[0].vivo == 0);
    assert(encontrar_alvo(&b, 0) == &b.jogadores[1]);
    assert(verificar_fim_batalha(&b) == EM_ANDAMENTO);

    /* Todos os inimigos derrotados -> VITORIA */
    tomar_dano(&b.inimigos[1], 25, b.inimigos[1].vivo);
    assert(encontrar_alvo(&b, 1) == NULL);
    assert(verificar_fim_batalha(&b) == VITORIA);
    assert(b.estado == VITORIA);

    /* Inimigo vivo e todos os jogadores mortos -> DERROTA */
    b.inimigos[0].vivo = 1;
    b.inimigos[0].vida = 10;
    tomar_dano(&b.jogadores[1], 30, b.jogadores[1].vivo);
    assert(encontrar_alvo(&b, 0) == NULL);
    assert(verificar_fim_batalha(&b) == DERROTA);
    assert(b.estado == DERROTA);

    printf("[OK] selecao de alvos, vitoria e derrota\n");
}

static void testar_equipe_completa_e_empate_morte(void) {
    Batalha b = {0};

    b.jogadores[0] = criar_personagem("Ana", 60, 60, 12, 1, 0);
    b.jogadores[1] = criar_personagem("Bruno", 60, 60, 10, 1, 1);
    b.jogadores[2] = criar_personagem("Carla", 60, 60, 8, 1, 2);
    b.quantidade_jogadores = MAX_JOGADORES;

    b.inimigos[0] = criar_personagem("Inimigo 1", 30, 30, 9, 0, 0);
    b.inimigos[1] = criar_personagem("Inimigo 2", 30, 30, 9, 0, 0);
    b.inimigos[2] = criar_personagem("Inimigo 3", 30, 30, 9, 0, 0);
    b.quantidade_inimigos = MAX_INIMIGOS;

    /* Se o segundo inimigo morre, o alvo continua sendo o primeiro vivo */
    tomar_dano(&b.inimigos[1], 30, b.inimigos[1].vivo);
    assert(encontrar_alvo(&b, 1) == &b.inimigos[0]);

    /* Quando o primeiro tambem morre, pula o segundo morto e encontra o terceiro */
    tomar_dano(&b.inimigos[0], 30, b.inimigos[0].vivo);
    assert(encontrar_alvo(&b, 1) == &b.inimigos[2]);
    assert(verificar_fim_batalha(&b) == EM_ANDAMENTO);

    /* Todos de ambos os lados mortos -> prioridade e DERROTA */
    tomar_dano(&b.inimigos[2], 30, b.inimigos[2].vivo);
    for (int i = 0; i < MAX_JOGADORES; i++) {
        tomar_dano(&b.jogadores[i], 60, b.jogadores[i].vivo);
    }
    assert(encontrar_alvo(&b, 1) == NULL);
    assert(encontrar_alvo(&b, 0) == NULL);
    assert(verificar_fim_batalha(&b) == DERROTA);

    printf("[OK] busca pulando mortos em 3x3 e caso todos derrotados\n");
}

int main(void) {
    printf("=== Testes do TAD Batalha ===\n");
    testar_alvos_e_estados_basicos();
    testar_equipe_completa_e_empate_morte();
    printf("Todos os testes de Batalha passaram!\n");
    return 0;
}
