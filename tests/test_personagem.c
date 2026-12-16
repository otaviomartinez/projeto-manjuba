#include <assert.h>
#include <stdio.h>
#include <string.h>
#include "../src/personagem.h"

static void testar_criacao(void) {
    Personagem aliado = criar_personagem("Ana", 60, 60, 12, 1, 0);
    assert(strcmp(aliado.nome, "Ana") == 0);
    assert(aliado.vida == 60);
    assert(aliado.vida_max == 60);
    assert(aliado.iniciativa == 12);
    assert(aliado.jogavel == 1);
    assert(aliado.numero_baralho == 0);
    assert(aliado.vivo == 1);

    Personagem inimigo = criar_personagem("Chefe", 90, 90, 9, 0, 0);
    assert(strcmp(inimigo.nome, "Chefe") == 0);
    assert(inimigo.vida == 90);
    assert(inimigo.vida_max == 90);
    assert(inimigo.iniciativa == 9);
    assert(inimigo.jogavel == 0);
    assert(inimigo.numero_baralho == 0);
    assert(inimigo.vivo == 1);

    printf("[OK] criar_personagem\n");
}

static void testar_tomar_dano(void) {
    Personagem p = criar_personagem("Bruno", 60, 60, 10, 1, 1);

    /* Dano parcial nao mata o personagem */
    tomar_dano(&p, 15, p.vivo);
    assert(p.vida == 45);
    assert(p.vivo == 1);

    /* Dano exato zera a vida e marca como derrotado */
    tomar_dano(&p, 45, p.vivo);
    assert(p.vida == 0);
    assert(p.vivo == 0);

    /* Dano adicional em personagem derrotado nao altera vida nem estado */
    tomar_dano(&p, 20, p.vivo);
    assert(p.vida == 0);
    assert(p.vivo == 0);

    /* Dano maior que a vida restante nao deixa a vida negativa */
    Personagem inimigo = criar_personagem("Inimigo 1", 30, 30, 9, 0, 0);
    tomar_dano(&inimigo, 100, inimigo.vivo);
    assert(inimigo.vida == 0);
    assert(inimigo.vivo == 0);

    printf("[OK] tomar_dano\n");
}

static void testar_curar(void) {
    Personagem p = criar_personagem("Carla", 60, 60, 8, 1, 2);

    /* Cura parcial apos dano */
    tomar_dano(&p, 35, p.vivo);
    assert(p.vida == 25);
    curar(&p, 10, p.vivo, p.vida_max);
    assert(p.vida == 35);
    assert(p.vivo == 1);

    /* Cura excedente respeita o limite vida_max */
    curar(&p, 100, p.vivo, p.vida_max);
    assert(p.vida == 60);
    assert(p.vivo == 1);

    /* Personagem derrotado nao pode ser curado */
    tomar_dano(&p, 60, p.vivo);
    assert(p.vida == 0);
    assert(p.vivo == 0);
    curar(&p, 20, p.vivo, p.vida_max);
    assert(p.vida == 0);
    assert(p.vivo == 0);

    printf("[OK] curar\n");
}

int main(void) {
    printf("=== Testes do TAD Personagem ===\n");
    testar_criacao();
    testar_tomar_dano();
    testar_curar();
    printf("Todos os testes de Personagem passaram!\n");
    return 0;
}
