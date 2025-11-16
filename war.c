#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define MAX_TERRITORIOS 5
#define MAX_NOME 30
#define MAX_COR 10

// Definição da struct Territorio
typedef struct {
    char nome[MAX_NOME];
    char cor[MAX_COR];
    int tropas;
} Territorio;

// Nova struct para representar jogadores
typedef struct {
    char nome[MAX_NOME];
    char cor[MAX_COR];
    Territorio** territorios; // Ponteiro para vetor de ponteiros
    int num_territorios;
    int tropas_disponiveis;
} Jogador;

// Struct para missões
typedef struct {
    char descricao[100];
    int (*verificarVitoria)(Jogador*, Territorio**, int);
    int concluida;
} Missao;

// FUNÇÕES DA FASE 1 - CADASTRO
void cadastrarTerritorios(Territorio territorios[], int quantidade) {
    printf("=== CADASTRO DE TERRITORIOS ===\n");
    
    for(int i = 0; i < quantidade; i++) {
        printf("\n--- Territorio %d ---\n", i + 1);
        
        printf("Digite o nome do territorio: ");
        scanf("%s", territorios[i].nome);
        
        printf("Digite a cor do exercito: ");
        scanf("%s", territorios[i].cor);
        
        printf("Digite a quantidade de tropas: ");
        scanf("%d", &territorios[i].tropas);
        
        if(territorios[i].tropas < 0) {
            printf("Quantidade de tropas negativa! Ajustando para 0.\n");
            territorios[i].tropas = 0;
        }
    }
}

void exibirTerritorios(Territorio territorios[], int quantidade) {
    printf("\n=== TERRITORIOS CADASTRADOS ===\n");
    printf("%-20s %-15s %-10s\n", "NOME", "COR", "TROPAS");
    printf("------------------------------------------------\n");
    
    for(int i = 0; i < quantidade; i++) {
        printf("%-20s %-15s %-10d\n", 
               territorios[i].nome, 
               territorios[i].cor, 
               territorios[i].tropas);
    }
}

// FUNÇÕES DA FASE 2 - ATAQUES
int rolarDado() {
    return rand() % 6 + 1;
}

int realizarAtaque(Territorio* atacante, Territorio* defensor) {
    printf("\n=== SIMULACAO DE ATAQUE ===\n");
    printf("%s (%s) ataca %s (%s)\n", 
           atacante->nome, atacante->cor,
           defensor->nome, defensor->cor);
    
    if(atacante->tropas < 2) {
        printf("ERRO: Atacante precisa de pelo menos 2 tropas!\n");
        return 0;
    }
    
    int dado_atacante = rolarDado();
    int dado_defensor = rolarDado();
    
    printf("Dado do atacante: %d\n", dado_atacante);
    printf("Dado do defensor: %d\n", dado_defensor);
    
    if(dado_atacante > dado_defensor) {
        printf("Atacante venceu! %s perde 1 tropa.\n", defensor->nome);
        defensor->tropas--;
        return 1;
    } else {
        printf("Defensor venceu! %s perde 1 tropa.\n", atacante->nome);
        atacante->tropas--;
        return -1;
    }
}

Jogador* criarJogador(const char* nome, const char* cor) {
    Jogador* novo_jogador = (Jogador*)malloc(sizeof(Jogador));
    
    if(novo_jogador == NULL) {
        printf("ERRO: Memoria insuficiente!\n");
        return NULL;
    }
    
    strcpy(novo_jogador->nome, nome);
    strcpy(novo_jogador->cor, cor);
    novo_jogador->num_territorios = 0;
    novo_jogador->tropas_disponiveis = 10;
    novo_jogador->territorios = NULL;
    
    return novo_jogador;
}

void adicionarTerritorio(Jogador* jogador, Territorio* territorio) {
    Territorio** novo_vetor = (Territorio**)realloc(
        jogador->territorios, 
        (jogador->num_territorios + 1) * sizeof(Territorio*)
    );
    
    if(novo_vetor == NULL) {
        printf("ERRO: Falha ao alocar memoria!\n");
        return;
    }
    
    jogador->territorios = novo_vetor;
    jogador->territorios[jogador->num_territorios] = territorio;
    jogador->num_territorios++;
    
    printf("Territorio %s adicionado ao jogador %s\n", 
           territorio->nome, jogador->nome);
}

// FUNÇÕES DA FASE 3 - MISSÕES
int verificarMissaoTerritorios(Jogador* jogador, Territorio** todos_territorios, int total_territorios) {
    return (jogador->num_territorios >= 3);
}

int verificarMissaoTropas(Jogador* jogador, Territorio** todos_territorios, int total_territorios) {
    int total_tropas = 0;
    for(int i = 0; i < jogador->num_territorios; i++) {
        total_tropas += jogador->territorios[i]->tropas;
    }
    return (total_tropas >= 15);
}

void verificarCondicoesVitoria(Jogador* jogador, Missao missoes[], int num_missoes, 
                              Territorio** todos_territorios, int total_territorios) {
    printf("\n=== VERIFICACAO DE MISSOES ===\n");
    
    for(int i = 0; i < num_missoes; i++) {
        if(!missoes[i].concluida) {
            int resultado = missoes[i].verificarVitoria(jogador, todos_territorios, total_territorios);
            
            if(resultado) {
                missoes[i].concluida = 1;
                printf("✓ MISSAO CONCLUIDA: %s\n", missoes[i].descricao);
            } else {
                printf("✗ MISSAO PENDENTE: %s\n", missoes[i].descricao);
            }
        } else {
            printf("✓ MISSAO CONCLUIDA: %s\n", missoes[i].descricao);
        }
    }
    
    int todas_missoes_concluidas = 1;
    for(int i = 0; i < num_missoes; i++) {
        if(!missoes[i].concluida) {
            todas_missoes_concluidas = 0;
            break;
        }
    }
    
    if(todas_missoes_concluidas) {
        printf("\n🎉 PARABENS! VOCE VENCEU O JOGO! 🎉\n");
    }
}

// PROGRAMA PRINCIPAL
int main() {
    srand(time(NULL));
    
    printf("=== SISTEMA WAR - JOGO COMPLETO ===\n");
    
    // FASE 1: Cadastro básico de territórios
    Territorio territorios[MAX_TERRITORIOS];
    cadastrarTerritorios(territorios, MAX_TERRITORIOS);
    exibirTerritorios(territorios, MAX_TERRITORIOS);
    
    // FASE 2: Sistema de jogadores e ataques
    Jogador* jogador1 = criarJogador("Jogador1", "Azul");
    Jogador* jogador2 = criarJogador("Jogador2", "Vermelho");
    
    if(jogador1 == NULL || jogador2 == NULL) {
        printf("Erro ao criar jogadores!\n");
        return 1;
    }
    
    // Adicionar territórios aos jogadores
    adicionarTerritorio(jogador1, &territorios[0]);
    adicionarTerritorio(jogador1, &territorios[1]);
    adicionarTerritorio(jogador2, &territorios[2]);
    adicionarTerritorio(jogador2, &territorios[3]);
    adicionarTerritorio(jogador1, &territorios[4]); // Jogador1 ganha mais um território
    
    // Simular ataques
    printf("\n");
    realizarAtaque(&territorios[0], &territorios[2]);
    realizarAtaque(&territorios[1], &territorios[3]);
    
    // FASE 3: Sistema de missões
    Missao missoes[2] = {
        {"Conquistar 3 territorios", verificarMissaoTerritorios, 0},
        {"Ter pelo menos 15 tropas no total", verificarMissaoTropas, 0}
    };
    
    // Criar vetor de ponteiros para todos os territórios
    Territorio** todos_territorios = (Territorio**)malloc(MAX_TERRITORIOS * sizeof(Territorio*));
    for(int i = 0; i < MAX_TERRITORIOS; i++) {
        todos_territorios[i] = &territorios[i];
    }
    
    // Verificar missões
    verificarCondicoesVitoria(jogador1, missoes, 2, todos_territorios, MAX_TERRITORIOS);
    
    // Liberar memória alocada
    free(jogador1->territorios);
    free(jogador1);
    free(jogador2->territorios);
    free(jogador2);
    free(todos_territorios);
    
    printf("\n=== JOGO ENCERRADO ===\n");
    return 0;
}