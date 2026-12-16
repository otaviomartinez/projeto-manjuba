#include <assert.h>
#include <stdio.h>
#include <string.h>
#include "../src/turno.h"

static void testar_ordenacao_iniciativa(void) {
    Personagem p1 = criar_personagem("Carla", 60, 60, 8, 1, 2);
    Personagem p2 = criar_personagem("Ana", 60, 60, 12, 1, 0);
    Personagem p3 = criar_personagem("Inimigo 1", 30, 30, 9, 0, 0);
    Personagem p4 = criar_personagem("Bruno", 60, 60, 10, 1, 1);

    Personagem* lista[] = {&p1, &p2, &p3, &p4};
    Turno t = criar_turno(lista, 4);

    assert(t.quantidade_personagens == 4);
    assert(t.proximo == 0);
    assert(t.personagem[0] == &p2); /* 12 */
    assert(t.personagem[1] == &p4); /* 10 */
    assert(t.personagem[2] == &p3); /* 9 */
    assert(t.personagem[3] == &p1); /* 8 */

    printf("[OK] criar_turno ordena por iniciativa decrescente\n");
}

static void testar_empate_e_reordenacao(void) {
    Personagem e1 = criar_personagem("Inimigo 1", 30, 30, 9, 0, 0);
    Personagem e2 = criar_personagem("Inimigo 2", 30, 30, 9, 0, 0);
    Personagem e3 = criar_personagem("Inimigo 3", 30, 30, 9, 0, 0);

    Personagem* lista[] = {&e1, &e2, &e3};
    Turno t = criar_turno(lista, 3);

    /* Bubble sort com '<' preserva a ordem relativa em caso de empate */
    assert(t.personagem[0] == &e1);
    assert(t.personagem[1] == &e2);
    assert(t.personagem[2] == &e3);

    /* Alterar iniciativa e reordenar explicitamente */
    e3.iniciativa = 20;
    ordenar_por_iniciativa(&t);
    assert(t.personagem[0] == &e3);
    assert(t.personagem[1] == &e1);
    assert(t.personagem[2] == &e2);

    printf("[OK] estabilidade em empates e ordenar_por_iniciativa\n");
}

static void testar_avanco_circular(void) {
    Personagem a = criar_personagem("Ana", 60, 60, 12, 1, 0);
    Personagem b = criar_personagem("Bruno", 60, 60, 10, 1, 1);
    Personagem c = criar_personagem("Carla", 60, 60, 8, 1, 2);

    Personagem* lista[] = {&c, &a, &b};
    Turno t = criar_turno(lista, 3);

    assert(personagem_atual(&t) == &a);
    avancar_turno(&t);
    assert(personagem_atual(&t) == &b);
    avancar_turno(&t);
    assert(personagem_atual(&t) == &c);

    /* Volta para o primeiro personagem apos o ultimo */
    avancar_turno(&t);
    assert(personagem_atual(&t) == &a);
    assert(t.proximo == 0);

    /* Modificacao via ponteiro retornado reflete no personagem original */
    tomar_dano(personagem_atual(&t), 10, personagem_atual(&t)->vivo);
    assert(a.vida == 50);

    printf("[OK] personagem_atual e avancar_turno circular\n");
}

static void testar_casos_limite(void) {
    /* Turno vazio */
    Turno vazio = criar_turno(NULL, 0);
    assert(vazio.quantidade_personagens == 0);
    assert(personagem_atual(&vazio) == NULL);
    avancar_turno(&vazio);
    assert(vazio.proximo == 0);
    assert(personagem_atual(&vazio) == NULL);

    /* Quantidades invalidas (< 0 e > 6) */
    Turno negativo = criar_turno(NULL, -1);
    assert(negativo.quantidade_personagens == 0);
    assert(personagem_atual(&negativo) == NULL);

    Personagem ps[7];
    Personagem* ptrs[7];
    for (int i = 0; i < 7; i++) {
        ps[i] = criar_personagem("P", 10, 10, i, 1, 0);
        ptrs[i] = &ps[i];
    }
    Turno excedente = criar_turno(ptrs, 7);
    assert(excedente.quantidade_personagens == 0);
    assert(personagem_atual(&excedente) == NULL);

    /* Capacidade maxima (6 participantes) */
    Turno cheio = criar_turno(ptrs, 6);
    assert(cheio.quantidade_personagens == 6);
    assert(personagem_atual(&cheio) == &ps[5]); /* maior iniciativa (5) */
    for (int i = 0; i < 6; i++) {
        assert(personagem_atual(&cheio) == &ps[5 - i]);
        avancar_turno(&cheio);
    }
    assert(personagem_atual(&cheio) == &ps[5]);

    /* Apenas 1 participante */
    Turno unico = criar_turno(ptrs, 1);
    assert(personagem_atual(&unico) == &ps[0]);
    avancar_turno(&unico);
    assert(personagem_atual(&unico) == &ps[0]);

    printf("[OK] casos limite (vazio, invalido, 1 e 6 participantes)\n");
}

int main(void) {
    printf("=== Testes do TAD Turno ===\n");
    testar_ordenacao_iniciativa();
    testar_empate_e_reordenacao();
    testar_avanco_circular();
    testar_casos_limite();
    printf("Todos os testes de Turno passaram!\n");
    return 0;
}
