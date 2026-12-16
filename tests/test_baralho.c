#include <stdio.h>
#include "../src/baralho.h"

int falhas = 0;

void resultado(int ok, char *nome) {
    if (ok) {
        printf("%s: OK\n", nome);
    } else {
        printf("%s: FALHOU\n", nome);
        falhas++;
    }
}

// casos normais

void teste_inserir() {
    Baralho *b = criarBaralho();
    inserirCarta(b, 10);
    inserirCarta(b, 20);
    inserirCarta(b, 30);

    resultado(b->qtd == 3 && obterProximaCarta(b) == 10, "inserir 3 cartas");
    liberarBaralho(b);
}

void teste_rotacionar() {
    Baralho *b = criarBaralho();
    inserirCarta(b, 10);
    inserirCarta(b, 20);
    inserirCarta(b, 30);

    rotacionarCarta(b);

    int ok = 1;
    if (cartaNaPosicao(b, 1) != 20) ok = 0;
    if (cartaNaPosicao(b, 2) != 30) ok = 0;
    if (cartaNaPosicao(b, 3) != 10) ok = 0;

    resultado(ok, "rotacionar carta");
    liberarBaralho(b);
}

void teste_usar_carta() {
    Baralho *b = criarBaralho();
    int i;
    for (i = 1; i <= 5; i++) {
        inserirCarta(b, i * 10);
    }

    int usada = usarCarta(b, 3);

    int ok = 1;
    if (usada != 30) ok = 0;
    if (cartaNaPosicao(b, 1) != 10) ok = 0;
    if (cartaNaPosicao(b, 2) != 20) ok = 0;
    if (cartaNaPosicao(b, 3) != 40) ok = 0;
    if (cartaNaPosicao(b, 4) != 50) ok = 0;
    if (cartaNaPosicao(b, 5) != 30) ok = 0;

    resultado(ok, "usar a terceira carta");
    liberarBaralho(b);
}

// casos limite

void teste_baralho_cheio() {
    Baralho *b = criarBaralho();
    int i;
    for (i = 0; i < MAX_CARTAS; i++) {
        inserirCarta(b, i);
    }

    resultado(inserirCarta(b, 99) == 0, "inserir com baralho cheio");
    liberarBaralho(b);
}

void teste_volta_vetor() {
    Baralho *b = criarBaralho();
    int i;
    for (i = 0; i < MAX_CARTAS; i++) {
        inserirCarta(b, i);
    }

    // joga mais vezes do que o tamanho do vetor pra testar a volta do indice
    for (i = 0; i < 15; i++) {
        usarCarta(b, 2);
    }

    resultado(b->qtd == MAX_CARTAS, "varias jogadas sem perder carta");
    liberarBaralho(b);
}

void teste_uma_carta() {
    Baralho *b = criarBaralho();
    inserirCarta(b, 10);

    int usada = usarCarta(b, 1);

    resultado(usada == 10 && b->qtd == 1, "baralho com uma carta");
    liberarBaralho(b);
}

// casos de erro

void teste_baralho_vazio() {
    Baralho *b = criarBaralho();

    rotacionarCarta(b);

    int ok = 1;
    if (obterProximaCarta(b) != -1) ok = 0;
    if (usarCarta(b, 1) != -1) ok = 0;
    if (b->qtd != 0) ok = 0;

    resultado(ok, "baralho vazio");
    liberarBaralho(b);
}

void teste_posicao_invalida() {
    Baralho *b = criarBaralho();
    inserirCarta(b, 10);
    inserirCarta(b, 20);
    inserirCarta(b, 30);

    int ok = 1;
    if (usarCarta(b, 0) != -1) ok = 0;
    if (usarCarta(b, 4) != -1) ok = 0;
    if (cartaNaPosicao(b, 9) != -1) ok = 0;
    if (cartaNaPosicao(b, 1) != 10) ok = 0;   // nao pode ter mexido na fila

    resultado(ok, "posicao invalida");
    liberarBaralho(b);
}

int main() {
    printf("casos normais\n");
    teste_inserir();
    teste_rotacionar();
    teste_usar_carta();

    printf("\ncasos limite\n");
    teste_baralho_cheio();
    teste_volta_vetor();
    teste_uma_carta();

    printf("\ncasos de erro\n");
    teste_baralho_vazio();
    teste_posicao_invalida();

    printf("\nfalhas: %d\n", falhas);
    return 0;
}
