#include "jogo.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

/* Leva 1, leva 2 e chefe. */
static const int inimigos_por_combate[NUM_COMBATES] = {3, 2, 1};
static const int vida_por_combate[NUM_COMBATES] = {30, 45, 90};

static Personagem* encontrar_alvo_aleatorio_jogador(Batalha* b) {
    Personagem* vivos[MAX_JOGADORES];
    int qtd_vivos = 0;

    for (int i = 0; i < b->quantidade_jogadores; i++) {
        if (b->jogadores[i].vivo) {
            vivos[qtd_vivos++] = &b->jogadores[i];
        }
    }

    if (qtd_vivos == 0) return NULL;
    return vivos[rand() % qtd_vivos];
}

static void pular_personagens_mortos(Jogo* jogo) {
    if (!jogo || jogo->batalha.turno.quantidade_personagens <= 0) return;

    int total = jogo->batalha.turno.quantidade_personagens;
    for (int i = 0; i < total; i++) {
        Personagem* atual = personagem_atual(&jogo->batalha.turno);
        if (atual && atual->vivo) return;
        avancar_turno(&jogo->batalha.turno);
    }
}

static void atualizar_estado_apos_acao(Jogo* jogo) {
    EstadoBatalha fim = verificar_fim_batalha(&jogo->batalha);
    if (fim == DERROTA) {
        jogo->estado = JOGO_DERROTA;
        jogo_registrar_log(jogo, "DERROTA!");
    } else if (fim == VITORIA) {
        if (jogo->combate_atual >= NUM_COMBATES) {
            jogo->estado = JOGO_VITORIA;
            jogo_registrar_log(jogo, "VITORIA FINAL!");
        } else {
            char msg[JOGO_TAM_LOG];
            jogo->estado = JOGO_VITORIA_COMBATE;
            snprintf(msg, sizeof msg, "VITORIA NO COMBATE %d!", jogo->combate_atual);
            jogo_registrar_log(jogo, msg);
        }
    } else {
        jogo->estado = JOGO_EM_ANDAMENTO;
        avancar_turno(&jogo->batalha.turno);
        pular_personagens_mortos(jogo);
    }
}

void jogo_registrar_log(Jogo* jogo, const char* mensagem) {
    if (!jogo || !mensagem) return;

    if (jogo->qtd_log < JOGO_MAX_LOG) {
        snprintf(jogo->log[jogo->qtd_log], JOGO_TAM_LOG, "%s", mensagem);
        jogo->qtd_log++;
    } else {
        for (int i = 1; i < JOGO_MAX_LOG; i++) {
            memcpy(jogo->log[i - 1], jogo->log[i], JOGO_TAM_LOG);
        }
        snprintf(jogo->log[JOGO_MAX_LOG - 1], JOGO_TAM_LOG, "%s", mensagem);
    }

    if (jogo->novos_logs < JOGO_MAX_LOG) {
        jogo->novos_logs++;
    }
}

int jogo_inicializar(Jogo* jogo) {
    if (!jogo) return 0;

    memset(jogo, 0, sizeof(*jogo));
    srand((unsigned int)time(NULL));

    jogo->cartas[0] = criar_carta("Espadada", "Ataque no primeiro inimigo vivo", 'A', 0, 12);
    jogo->cartas[1] = criar_carta("Curativo", "Cura o proprio personagem", 'C', 0, 10);
    jogo->cartas[2] = criar_carta("Terremoto", "Dano em todos os inimigos vivos", 'A', 1, 7);
    jogo->cartas[3] = criar_carta("Investida", "Ataque forte no primeiro inimigo", 'A', 0, 15);
    jogo->cartas[4] = criar_carta("Bandagem", "Cura leve no proprio personagem", 'C', 0, 6);
    jogo->carta_inimigo = criar_carta("Soco", "Ataque inimigo", 'A', 0, 10);

    jogo->batalha.quantidade_jogadores = MAX_JOGADORES;
    jogo->batalha.jogadores[0] = criar_personagem("Ana", 60, 60, 12, 1, 0);
    jogo->batalha.jogadores[1] = criar_personagem("Bruno", 60, 60, 10, 1, 1);
    jogo->batalha.jogadores[2] = criar_personagem("Carla", 60, 60, 8, 1, 2);

    for (int i = 0; i < MAX_JOGADORES; i++) {
        jogo->baralhos[i] = criarBaralho();
        if (!jogo->baralhos[i]) {
            jogo_finalizar(jogo);
            return 0;
        }
        for (int id = 0; id < NUM_CARTAS; id++) {
            inserirCarta(jogo->baralhos[i], id);
        }
    }

    return jogo_iniciar_combate(jogo, 1);
}

void jogo_finalizar(Jogo* jogo) {
    if (!jogo) return;

    for (int i = 0; i < MAX_JOGADORES; i++) {
        if (jogo->baralhos[i]) {
            liberarBaralho(jogo->baralhos[i]);
            jogo->baralhos[i] = NULL;
        }
    }
}

int jogo_iniciar_combate(Jogo* jogo, int numero_combate) {
    if (!jogo || numero_combate < 1 || numero_combate > NUM_COMBATES) {
        return 0;
    }

    jogo->combate_atual = numero_combate;
    jogo->novos_logs = 0;

    int chefe = (numero_combate == NUM_COMBATES);
    int qtd_inimigos = inimigos_por_combate[numero_combate - 1];
    int vida = vida_por_combate[numero_combate - 1];

    jogo->batalha.quantidade_inimigos = qtd_inimigos;
    for (int i = 0; i < qtd_inimigos; i++) {
        char nome[30];
        snprintf(nome, sizeof nome, "Inimigo %d", i + 1);
        jogo->batalha.inimigos[i] = criar_personagem(chefe ? "Chefe" : nome, vida, vida, 9, 0, 0);
    }

    /* Referencias para os personagens dentro de jogo->batalha. */
    Personagem* participantes[MAX_JOGADORES + MAX_INIMIGOS];
    int n = 0;
    for (int i = 0; i < jogo->batalha.quantidade_jogadores; i++) {
        participantes[n++] = &jogo->batalha.jogadores[i];
    }
    for (int i = 0; i < jogo->batalha.quantidade_inimigos; i++) {
        participantes[n++] = &jogo->batalha.inimigos[i];
    }

    jogo->batalha.turno = criar_turno(participantes, n);

    EstadoBatalha fim = verificar_fim_batalha(&jogo->batalha);
    if (fim == DERROTA) {
        jogo->estado = JOGO_DERROTA;
    } else if (fim == VITORIA) {
        jogo->estado = chefe ? JOGO_VITORIA : JOGO_VITORIA_COMBATE;
    } else {
        jogo->estado = JOGO_EM_ANDAMENTO;
        pular_personagens_mortos(jogo);
    }

    char msg[JOGO_TAM_LOG];
    snprintf(msg, sizeof msg, "=== COMBATE %d: %d participantes ===", numero_combate, n);
    jogo_registrar_log(jogo, msg);

    return 1;
}

int jogo_proximo_combate(Jogo* jogo) {
    if (!jogo || jogo->estado != JOGO_VITORIA_COMBATE || jogo->combate_atual >= NUM_COMBATES) {
        return 0;
    }
    return jogo_iniciar_combate(jogo, jogo->combate_atual + 1);
}

Personagem* jogo_personagem_atual(Jogo* jogo) {
    if (!jogo || jogo->estado != JOGO_EM_ANDAMENTO) return NULL;

    pular_personagens_mortos(jogo);
    Personagem* atual = personagem_atual(&jogo->batalha.turno);
    if (!atual || !atual->vivo) return NULL;
    return atual;
}

Baralho* jogo_baralho_atual(Jogo* jogo) {
    Personagem* ator = jogo_personagem_atual(jogo);
    if (!ator || !ator->jogavel) return NULL;
    if (ator->numero_baralho < 0 || ator->numero_baralho >= MAX_JOGADORES) return NULL;
    return jogo->baralhos[ator->numero_baralho];
}

int jogo_obter_mao_atual(const Jogo* jogo, int ids_cartas[CARTAS_MAO]) {
    if (!jogo || !ids_cartas || jogo->estado != JOGO_EM_ANDAMENTO) return 0;

    Personagem* ator = personagem_atual(&jogo->batalha.turno);
    if (!ator || !ator->vivo || !ator->jogavel) return 0;
    if (ator->numero_baralho < 0 || ator->numero_baralho >= MAX_JOGADORES) return 0;

    Baralho* deck = jogo->baralhos[ator->numero_baralho];
    if (!deck) return 0;

    int qtd = deck->qtd < CARTAS_MAO ? deck->qtd : CARTAS_MAO;
    for (int i = 0; i < qtd; i++) {
        ids_cartas[i] = cartaNaPosicao(deck, i + 1);
    }
    return qtd;
}

Carta jogo_obter_carta(const Jogo* jogo, int id_carta) {
    Carta vazia = {0};
    if (!jogo || id_carta < 0 || id_carta >= NUM_CARTAS) return vazia;
    return jogo->cartas[id_carta];
}

int jogo_eh_turno_jogador(Jogo* jogo) {
    Personagem* ator = jogo_personagem_atual(jogo);
    return ator != NULL && ator->jogavel != 0;
}

int jogo_eh_chefe(const Jogo* jogo) {
    return jogo != NULL && jogo->combate_atual == NUM_COMBATES;
}

EstadoJogo jogo_obter_estado(const Jogo* jogo) {
    if (!jogo) return JOGO_DERROTA;
    return jogo->estado;
}

int jogo_obter_combate_atual(const Jogo* jogo) {
    if (!jogo) return 0;
    return jogo->combate_atual;
}

int jogo_obter_quantidade_jogadores(const Jogo* jogo) {
    if (!jogo) return 0;
    return jogo->batalha.quantidade_jogadores;
}

int jogo_obter_quantidade_inimigos(const Jogo* jogo) {
    if (!jogo) return 0;
    return jogo->batalha.quantidade_inimigos;
}

const Personagem* jogo_obter_jogador(const Jogo* jogo, int indice) {
    if (!jogo || indice < 0 || indice >= jogo->batalha.quantidade_jogadores) return NULL;
    return &jogo->batalha.jogadores[indice];
}

const Personagem* jogo_obter_inimigo(const Jogo* jogo, int indice) {
    if (!jogo || indice < 0 || indice >= jogo->batalha.quantidade_inimigos) return NULL;
    return &jogo->batalha.inimigos[indice];
}

void jogo_aplicar_carta(Jogo* jogo, Personagem* ator, Carta carta) {
    if (!jogo || !ator) return;

    char msg[JOGO_TAM_LOG];
    snprintf(msg, sizeof msg, "%s usa %s.", ator->nome, carta.nome);
    jogo_registrar_log(jogo, msg);

    if (carta.tipo == 'C') {
        curar(ator, carta.efeito, ator->vivo, ator->vida_max);
        snprintf(msg, sizeof msg, "%s: %d de vida", ator->nome, ator->vida);
        jogo_registrar_log(jogo, msg);
    } else if (carta.area) {
        Personagem* alvos = ator->jogavel ? jogo->batalha.inimigos : jogo->batalha.jogadores;
        int n = ator->jogavel ? jogo->batalha.quantidade_inimigos : jogo->batalha.quantidade_jogadores;
        for (int i = 0; i < n; i++) {
            if (!alvos[i].vivo) continue;
            tomar_dano(&alvos[i], carta.efeito, alvos[i].vivo);
            snprintf(msg, sizeof msg, "%s recebe %d de dano: vida %d",
                     alvos[i].nome, carta.efeito, alvos[i].vida);
            jogo_registrar_log(jogo, msg);
        }
    } else {
        Personagem* alvo = ator->jogavel
            ? encontrar_alvo(&jogo->batalha, ator->jogavel)
            : encontrar_alvo_aleatorio_jogador(&jogo->batalha);
        if (alvo) {
            tomar_dano(alvo, carta.efeito, alvo->vivo);
            snprintf(msg, sizeof msg, "%s recebe %d de dano: vida %d",
                     alvo->nome, carta.efeito, alvo->vida);
            jogo_registrar_log(jogo, msg);
        }
    }
}

int jogo_usar_carta(Jogo* jogo, int pos_mao) {
    if (!jogo || jogo->estado != JOGO_EM_ANDAMENTO) return 0;

    Personagem* ator = jogo_personagem_atual(jogo);
    if (!ator || !ator->jogavel) return 0;

    Baralho* deck = jogo_baralho_atual(jogo);
    if (!deck) return 0;

    int id = usarCarta(deck, pos_mao);
    if (id < 0 || id >= NUM_CARTAS) return 0;

    jogo->novos_logs = 0;
    jogo_aplicar_carta(jogo, ator, jogo->cartas[id]);
    atualizar_estado_apos_acao(jogo);
    return 1;
}

int jogo_rotacionar_baralho(Jogo* jogo) {
    if (!jogo || jogo->estado != JOGO_EM_ANDAMENTO) return 0;

    Personagem* ator = jogo_personagem_atual(jogo);
    if (!ator || !ator->jogavel) return 0;

    Baralho* deck = jogo_baralho_atual(jogo);
    if (!deck || baralhoVazio(deck)) return 0;

    jogo->novos_logs = 0;
    rotacionarCarta(deck);

    char msg[JOGO_TAM_LOG];
    snprintf(msg, sizeof msg, "%s rotaciona o baralho.", ator->nome);
    jogo_registrar_log(jogo, msg);

    atualizar_estado_apos_acao(jogo);
    return 1;
}

int jogo_executar_turno_inimigo(Jogo* jogo) {
    if (!jogo || jogo->estado != JOGO_EM_ANDAMENTO) return 0;

    Personagem* ator = jogo_personagem_atual(jogo);
    if (!ator || ator->jogavel) return 0;

    jogo->novos_logs = 0;
    jogo_aplicar_carta(jogo, ator, jogo->carta_inimigo);
    atualizar_estado_apos_acao(jogo);
    return 1;
}

int jogo_escolher_acao_automatica(const Jogo* jogo) {
    int mao[CARTAS_MAO];
    int qtd = jogo_obter_mao_atual(jogo, mao);
    if (qtd == 0) return 0;

    for (int i = 0; i < qtd; i++) {
        Carta c = jogo_obter_carta(jogo, mao[i]);
        if (c.tipo == 'A') return i + 1;
    }
    return ACAO_ROTACIONAR;
}
