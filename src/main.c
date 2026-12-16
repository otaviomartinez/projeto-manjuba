#include <stdio.h>
#include <string.h>
#include <raylib.h>
#include "jogo.h"
#include "interface.h"

static void mostrar_estado(const Batalha* b) {
    for (int equipe = 0; equipe < 2; equipe++) {
        const Personagem* p = equipe ? b->inimigos : b->jogadores;
        int n = equipe ? b->quantidade_inimigos : b->quantidade_jogadores;
        printf("\n%s\n", equipe ? "INIMIGOS" : "ALIADOS");
        for (int i = 0; i < n; i++) {
            printf("%s: %d/%d %s\n", p[i].nome, p[i].vida, p[i].vida_max,
                   p[i].vivo ? "" : "[derrotado]");
        }
    }
}

static void mostrar_ordem_turnos(const Jogo* jogo) {
    int n = jogo->batalha.turno.quantidade_personagens;
    printf("\n=== COMBATE %d: %d participantes ===\n", jogo->combate_atual, n);
    printf("Ordem: ");
    for (int i = 0; i < n; i++) {
        printf("%s%s", i ? " -> " : "", jogo->batalha.turno.personagem[i]->nome);
    }
    printf("\n");
}

static void mostrar_novos_logs(const Jogo* jogo) {
    int inicio = jogo->qtd_log - jogo->novos_logs;
    if (inicio < 0) inicio = 0;
    for (int i = inicio; i < jogo->qtd_log; i++) {
        printf("%s\n", jogo->log[i]);
    }
}

static int escolher(const Jogo* jogo, int automatico) {
    if (automatico) {
        return jogo_escolher_acao_automatica(jogo);
    }

    int mao[CARTAS_MAO];
    int qtd = jogo_obter_mao_atual(jogo, mao);
    char linha[80];

    for (;;) {
        for (int i = 0; i < qtd; i++) {
            Carta c = jogo_obter_carta(jogo, mao[i]);
            printf("%d - %s (%d)\n", i + 1, c.nome, c.efeito);
        }
        printf("Carta (1..%d; r para rotacionar; 0 para sair): ", CARTAS_MAO);
        fflush(stdout);
        if (!fgets(linha, sizeof linha, stdin)) return 0;
        if (linha[0] == 'r' || linha[0] == 'R') return ACAO_ROTACIONAR;

        int opcao;
        char extra;
        if (sscanf(linha, "%d %c", &opcao, &extra) == 1 && opcao >= 0 && opcao <= qtd) {
            return opcao;
        }
        printf("Opcao invalida.\n");
    }
}

int main(int argc, char** argv) {
    int automatico = argc > 1 && strcmp(argv[1], "--auto") == 0;
    Jogo jogo;

    
    /* Jogo no terminal, comentado pra implementação da interface
    int sair = 0;
    while (!sair) {
        mostrar_ordem_turnos(&jogo);

        while (jogo.estado == JOGO_EM_ANDAMENTO) {
            Personagem* ator = jogo_personagem_atual(&jogo);
            if (!ator) break;

            mostrar_estado(&jogo.batalha);
            printf("\nVez de %s\n", ator->nome);

            if (jogo_eh_turno_jogador(&jogo)) {
                int opcao = escolher(&jogo, automatico);
                if (!opcao) {
                    sair = 1;
                    break;
                }
                if (opcao == ACAO_ROTACIONAR) {
                    jogo_rotacionar_baralho(&jogo);
                } else {
                    jogo_usar_carta(&jogo, opcao);
                }
            } else {
                jogo_executar_turno_inimigo(&jogo);
            }
            mostrar_novos_logs(&jogo);
        }

        if (sair) break;

        mostrar_estado(&jogo.batalha);
        if (jogo.estado == JOGO_VITORIA_COMBATE) {
            jogo_proximo_combate(&jogo);
        } else {
            break;
        }
    }
    */
    if (interface_inicializar(&jogo) == 0) {
       fprintf(stderr, "Falha ao inicializar o jogo.\n");
       return 1;
    }
    loop_jogo(&jogo);
    interface_finalizar(&jogo);
    return 0;
}