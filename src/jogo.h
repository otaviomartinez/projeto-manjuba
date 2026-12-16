#ifndef JOGO_H
#define JOGO_H

#include "batalha.h"
#include "baralho.h"
#include "carta.h"

#define NUM_CARTAS 5
#define NUM_COMBATES 3
#define ACAO_ROTACIONAR 4
#define JOGO_MAX_LOG 12
#define JOGO_TAM_LOG 128

typedef enum EstadoJogo {
    JOGO_EM_ANDAMENTO,
    JOGO_VITORIA_COMBATE,
    JOGO_VITORIA,
    JOGO_DERROTA
} EstadoJogo;

typedef struct {
    Batalha batalha;
    Baralho* baralhos[MAX_JOGADORES];
    Carta cartas[NUM_CARTAS];
    Carta carta_inimigo;
    int combate_atual;
    EstadoJogo estado;
    char log[JOGO_MAX_LOG][JOGO_TAM_LOG];
    int qtd_log;
    int novos_logs;
} Jogo;

/* Inicializa cartas, aliados, baralhos e o primeiro combate.
   Recebe ponteiro para manter estaveis as referencias de Personagem no Turno.
   Retorna 1 em sucesso e 0 em caso de erro de alocacao. */
int jogo_inicializar(Jogo* jogo);

/* Libera os baralhos alocados para o jogo. */
void jogo_finalizar(Jogo* jogo);

/* Configura inimigos e ordem de turnos para o combate (1..NUM_COMBATES).
   Vida e baralhos dos aliados persistem entre combates. */
int jogo_iniciar_combate(Jogo* jogo, int numero_combate);

/* Avanca para o proximo combate quando estado == JOGO_VITORIA_COMBATE. */
int jogo_proximo_combate(Jogo* jogo);

/* Retorna o personagem vivo do turno atual, ou NULL se o combate nao esta ativo. */
Personagem* jogo_personagem_atual(Jogo* jogo);

/* Retorna o baralho do personagem atual se ele for jogavel, ou NULL caso contrario. */
Baralho* jogo_baralho_atual(Jogo* jogo);

/* Preenche ids_cartas com os IDs da mao atual (ate CARTAS_MAO) e retorna a quantidade. */
int jogo_obter_mao_atual(const Jogo* jogo, int ids_cartas[CARTAS_MAO]);

/* Retorna a carta correspondente ao id (0..NUM_CARTAS-1). */
Carta jogo_obter_carta(const Jogo* jogo, int id_carta);

/* Indica se a vez atual pertence a um personagem jogavel vivo. */
int jogo_eh_turno_jogador(Jogo* jogo);

/* Indica se o combate atual e o combate do chefe. */
int jogo_eh_chefe(const Jogo* jogo);

/* Retorna o estado atual do jogo (JOGO_EM_ANDAMENTO, JOGO_VITORIA_COMBATE, JOGO_VITORIA ou JOGO_DERROTA). */
EstadoJogo jogo_obter_estado(const Jogo* jogo);

/* Retorna o numero do combate atual (1..NUM_COMBATES). */
int jogo_obter_combate_atual(const Jogo* jogo);

/* Retorna a quantidade de jogadores e de inimigos do combate atual. */
int jogo_obter_quantidade_jogadores(const Jogo* jogo);
int jogo_obter_quantidade_inimigos(const Jogo* jogo);

/* Retorna ponteiro somente-leitura para o jogador ou inimigo no indice informado, ou NULL se invalido. */
const Personagem* jogo_obter_jogador(const Jogo* jogo, int indice);
const Personagem* jogo_obter_inimigo(const Jogo* jogo, int indice);

/* Aplica o efeito de uma carta (cura, dano em area ou dano individual) e registra no log. */
void jogo_aplicar_carta(Jogo* jogo, Personagem* ator, Carta carta);

/* Executa o uso da carta na posicao pos_mao (1..CARTAS_MAO) pelo jogador atual. */
int jogo_usar_carta(Jogo* jogo, int pos_mao);

/* Rotaciona o baralho do jogador atual e encerra o turno. */
int jogo_rotacionar_baralho(Jogo* jogo);

/* Executa a acao do inimigo atual (Soco) e encerra o turno. */
int jogo_executar_turno_inimigo(Jogo* jogo);

/* Escolhe automaticamente a primeira carta de ataque na mao ou ACAO_ROTACIONAR. */
int jogo_escolher_acao_automatica(const Jogo* jogo);

/* Registra uma mensagem no historico de log do jogo. */
void jogo_registrar_log(Jogo* jogo, const char* mensagem);

#endif
