#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define MAX_NOME 30
#define MAX_COR 10
#define MAX_MISSAO 100
#define NUM_MISSOES 5

// Struct Territorio
typedef struct {
    char nome[MAX_NOME];
    char cor[MAX_COR];
    int tropas;
} Territorio;

// Struct Jogador
typedef struct {
    char nome[MAX_NOME];
    char cor[MAX_COR];
    char* missao;  // Missão alocada dinamicamente
    int territorios_conquistados;
} Jogador;

// Protótipos das funções
Territorio* alocarTerritorios(int quantidade);
Jogador* alocarJogadores(int quantidade);
void cadastrarTerritorios(Territorio* territorios, int quantidade);
void cadastrarJogadores(Jogador* jogadores, int quantidade);
void exibirTerritorios(Territorio* territorios, int quantidade);
void exibirJogadores(Jogador* jogadores, int quantidade);
void atribuirMissao(char** destino, char* missoes[], int totalMissoes);
int verificarMissao(Jogador* jogador, Territorio* mapa, int tamanhoMapa);
void atacar(Territorio* atacante, Territorio* defensor, Jogador* jogadorAtacante);
void liberarMemoria(Territorio* mapa, Jogador* jogadores, int numJogadores);
void menuPrincipal(Territorio* territorios, int numTerritorios, Jogador* jogadores, int numJogadores);

// Vetor de missões pré-definidas
char* missoesPredefinidas[NUM_MISSOES] = {
    "Conquistar 3 territorios de cores diferentes",
    "Eliminar todas as tropas da cor vermelha",
    "Ter pelo menos 15 tropas no total",
    "Conquistar 2 territorios consecutivos",
    "Controlar metade de todos os territorios"
};

// Função para alocar territórios dinamicamente
Territorio* alocarTerritorios(int quantidade) {
    Territorio* territorios = (Territorio*)calloc(quantidade, sizeof(Territorio));
    if (territorios == NULL) {
        printf("❌ ERRO: Falha na alocação de memória para territórios!\n");
        exit(1);
    }
    printf("✅ Memória alocada para %d territórios!\n", quantidade);
    return territorios;
}

// Função para alocar jogadores dinamicamente
Jogador* alocarJogadores(int quantidade) {
    Jogador* jogadores = (Jogador*)calloc(quantidade, sizeof(Jogador));
    if (jogadores == NULL) {
        printf("❌ ERRO: Falha na alocação de memória para jogadores!\n");
        exit(1);
    }
    
    // Inicializar missões como NULL
    for (int i = 0; i < quantidade; i++) {
        jogadores[i].missao = NULL;
        jogadores[i].territorios_conquistados = 0;
    }
    
    printf("✅ Memória alocada para %d jogadores!\n", quantidade);
    return jogadores;
}

// Função para cadastrar territórios
void cadastrarTerritorios(Territorio* territorios, int quantidade) {
    printf("\n🎯 === CADASTRO DE TERRITORIOS === 🎯\n");
    
    for(int i = 0; i < quantidade; i++) {
        printf("\n--- Territorio %d ---\n", i + 1);
        
        printf("Nome: ");
        scanf("%s", territorios[i].nome);
        
        printf("Cor do exercito: ");
        scanf("%s", territorios[i].cor);
        
        printf("Quantidade de tropas: ");
        scanf("%d", &territorios[i].tropas);
        
        if(territorios[i].tropas < 1) {
            printf("⚠️  Ajustando tropas para 1 (mínimo)\n");
            territorios[i].tropas = 1;
        }
    }
}

// Função para cadastrar jogadores
void cadastrarJogadores(Jogador* jogadores, int quantidade) {
    printf("\n👤 === CADASTRO DE JOGADORES === 👤\n");
    
    for(int i = 0; i < quantidade; i++) {
        printf("\n--- Jogador %d ---\n", i + 1);
        
        printf("Nome: ");
        scanf("%s", jogadores[i].nome);
        
        printf("Cor do exercito: ");
        scanf("%s", jogadores[i].cor);
    }
}

// Função para atribuir missão a um jogador
void atribuirMissao(char** destino, char* missoes[], int totalMissoes) {
    // Liberar missão anterior se existir
    if (*destino != NULL) {
        free(*destino);
    }
    
    // Sortear missão aleatória
    int indiceMissao = rand() % totalMissoes;
    
    // Alocar memória para a missão
    *destino = (char*)malloc(strlen(missoes[indiceMissao]) + 1);
    if (*destino == NULL) {
        printf("❌ ERRO: Falha ao alocar memória para missão!\n");
        exit(1);
    }
    
    // Copiar missão
    strcpy(*destino, missoes[indiceMissao]);
}

// Função para verificar se missão foi cumprida
int verificarMissao(Jogador* jogador, Territorio* mapa, int tamanhoMapa) {
    if (jogador->missao == NULL) return 0;
    
    // Missão 1: Conquistar 3 territórios de cores diferentes
    if (strstr(jogador->missao, "3 territorios de cores diferentes")) {
        return (jogador->territorios_conquistados >= 3);
    }
    
    // Missão 2: Eliminar todas as tropas da cor vermelha
    if (strstr(jogador->missao, "cor vermelha")) {
        for (int i = 0; i < tamanhoMapa; i++) {
            if (strcmp(mapa[i].cor, "vermelho") == 0 && mapa[i].tropas > 0) {
                return 0; // Ainda existe território vermelho com tropas
            }
        }
        return 1; // Todos os territórios vermelhos foram eliminados
    }
    
    // Missão 3: Ter pelo menos 15 tropas no total
    if (strstr(jogador->missao, "15 tropas")) {
        int totalTropas = 0;
        for (int i = 0; i < tamanhoMapa; i++) {
            if (strcmp(mapa[i].cor, jogador->cor) == 0) {
                totalTropas += mapa[i].tropas;
            }
        }
        return (totalTropas >= 15);
    }
    
    // Missão 4: Conquistar 2 territórios consecutivos
    if (strstr(jogador->missao, "2 territorios consecutivos")) {
        return (jogador->territorios_conquistados >= 2);
    }
    
    // Missão 5: Controlar metade de todos os territórios
    if (strstr(jogador->missao, "metade de todos os territorios")) {
        int territoriosControlados = 0;
        for (int i = 0; i < tamanhoMapa; i++) {
            if (strcmp(mapa[i].cor, jogador->cor) == 0) {
                territoriosControlados++;
            }
        }
        return (territoriosControlados >= tamanhoMapa / 2);
    }
    
    return 0;
}

// Função de ataque atualizada
void atacar(Territorio* atacante, Territorio* defensor, Jogador* jogadorAtacante) {
    printf("\n⚔️  === INICIANDO ATAQUE === ⚔️\n");
    printf("🎯 %s (%s) → %s (%s)\n", 
           atacante->nome, atacante->cor,
           defensor->nome, defensor->cor);
    
    // Verificações
    if (strcmp(atacante->cor, defensor->cor) == 0) {
        printf("❌ ERRO: Não pode atacar território da mesma cor!\n");
        return;
    }
    
    if (atacante->tropas < 2) {
        printf("❌ ERRO: Atacante precisa de pelo menos 2 tropas!\n");
        return;
    }
    
    // Rolagem de dados
    int dado_atacante = rand() % 6 + 1;
    int dado_defensor = rand() % 6 + 1;
    
    printf("\n🎲 ROLAGEM DE DADOS:\n");
    printf("📊 Atacante (%s): %d\n", atacante->nome, dado_atacante);
    printf("📊 Defensor (%s): %d\n", defensor->nome, dado_defensor);
    
    // Determinar vencedor
    if (dado_atacante > dado_defensor) {
        printf("\n🎉 VITÓRIA DO ATACANTE!\n");
        
        // Verificar se é uma nova conquista
        int eraConquistado = (strcmp(defensor->cor, jogadorAtacante->cor) == 0);
        
        // Conquistar território
        strcpy(defensor->cor, jogadorAtacante->cor);
        
        // Transferir tropas
        int tropas_conquistadas = (defensor->tropas / 2) + 1;
        defensor->tropas = tropas_conquistadas;
        atacante->tropas -= 1;
        
        // Atualizar contador de conquistas se for nova conquista
        if (!eraConquistado) {
            jogadorAtacante->territorios_conquistados++;
            printf("⭐ NOVA CONQUISTA! +1 para missão\n");
        }
        
        printf("🪖 %d tropas transferidas para %s\n", tropas_conquistadas, defensor->nome);
        
    } else if (dado_atacante < dado_defensor) {
        printf("\n💔 DERROTA DO ATACANTE!\n");
        atacante->tropas -= 1;
        printf("💔 %s perde 1 tropa\n", atacante->nome);
        
    } else {
        printf("\n🤝 EMPATE!\n");
        atacante->tropas -= 1;
        defensor->tropas -= 1;
        printf("💔 Ambos perdem 1 tropa\n");
    }
    
    // Garantir mínimo de tropas
    if (atacante->tropas < 1) atacante->tropas = 1;
    if (defensor->tropas < 1) defensor->tropas = 1;
}

// Exibir informações dos jogadores
void exibirJogadores(Jogador* jogadores, int quantidade) {
    printf("\n👥 === INFORMACOES DOS JOGADORES === 👥\n");
    for(int i = 0; i < quantidade; i++) {
        printf("\n--- %s (%s) ---\n", jogadores[i].nome, jogadores[i].cor);
        if (jogadores[i].missao != NULL) {
            printf("🎯 Missão: %s\n", jogadores[i].missao);
        } else {
            printf("🎯 Missão: Não atribuída\n");
        }
        printf("🏆 Territórios conquistados: %d\n", jogadores[i].territorios_conquistados);
    }
}

// Exibir territórios
void exibirTerritorios(Territorio* territorios, int quantidade) {
    printf("\n🗺️  === MAPA DE TERRITORIOS === 🗺️\n");
    printf("%-3s %-20s %-15s %-10s\n", "#", "NOME", "COR", "TROPAS");
    printf("------------------------------------------------\n");
    
    for(int i = 0; i < quantidade; i++) {
        printf("%-3d %-20s %-15s %-10d\n", 
               i + 1, 
               territorios[i].nome, 
               territorios[i].cor, 
               territorios[i].tropas);
    }
}

// Menu principal do jogo
void menuPrincipal(Territorio* territorios, int numTerritorios, Jogador* jogadores, int numJogadores) {
    int opcao;
    int turno = 1;
    
    do {
        printf("\n🔄 === TURNO %d === 🔄\n", turno);
        printf("1. 🗺️  Ver mapa\n");
        printf("2. 👥 Ver jogadores e missões\n");
        printf("3. ⚔️  Realizar ataque\n");
        printf("4. 🏁 Verificar vitória\n");
        printf("5. ❌ Sair do jogo\n");
        printf("Escolha: ");
        scanf("%d", &opcao);
        
        switch(opcao) {
            case 1:
                exibirTerritorios(territorios, numTerritorios);
                break;
                
            case 2:
                exibirJogadores(jogadores, numJogadores);
                break;
                
            case 3:
                if (numTerritorios < 2 || numJogadores < 2) {
                    printf("❌ Necessário pelo menos 2 territórios e 2 jogadores!\n");
                    break;
                }
                
                int jogador_idx, atacante_idx, defensor_idx;
                
                printf("\nSelecionar JOGADOR ATACANTE (1-%d): ", numJogadores);
                scanf("%d", &jogador_idx);
                printf("Selecionar TERRITÓRIO ATACANTE (1-%d): ", numTerritorios);
                scanf("%d", &atacante_idx);
                printf("Selecionar TERRITÓRIO DEFENSOR (1-%d): ", numTerritorios);
                scanf("%d", &defensor_idx);
                
                // Validações
                if (jogador_idx < 1 || jogador_idx > numJogadores ||
                    atacante_idx < 1 || atacante_idx > numTerritorios ||
                    defensor_idx < 1 || defensor_idx > numTerritorios) {
                    printf("❌ Índices inválidos!\n");
                    break;
                }
                
                // Ajustar índices
                jogador_idx--; atacante_idx--; defensor_idx--;
                
                // Verificar se o território atacante pertence ao jogador
                if (strcmp(territorios[atacante_idx].cor, jogadores[jogador_idx].cor) != 0) {
                    printf("❌ Território atacante não pertence a este jogador!\n");
                    break;
                }
                
                atacar(&territorios[atacante_idx], &territorios[defensor_idx], &jogadores[jogador_idx]);
                break;
                
            case 4:
                printf("\n🏆 === VERIFICANDO VITÓRIA === 🏆\n");
                for (int i = 0; i < numJogadores; i++) {
                    if (verificarMissao(&jogadores[i], territorios, numTerritorios)) {
                        printf("\n🎉 🎉 🎉 VITÓRIA! 🎉 🎉 🎉\n");
                        printf("👑 %s (%s) venceu o jogo!\n", jogadores[i].nome, jogadores[i].cor);
                        printf("✅ Missão cumprida: %s\n", jogadores[i].missao);
                        return; // Encerra o jogo
                    }
                }
                printf("📊 Nenhum jogador cumpriu a missão ainda...\n");
                turno++; // Avança turno apenas quando verifica vitória
                break;
                
            case 5:
                printf("👋 Encerrando jogo...\n");
                break;
                
            default:
                printf("❌ Opção inválida!\n");
        }
    } while(opcao != 5);
}

// Liberação de memória
void liberarMemoria(Territorio* mapa, Jogador* jogadores, int numJogadores) {
    // Liberar territórios
    if (mapa != NULL) {
        free(mapa);
        printf("✅ Memória dos territórios liberada!\n");
    }
    
    // Liberar missões dos jogadores
    if (jogadores != NULL) {
        for (int i = 0; i < numJogadores; i++) {
            if (jogadores[i].missao != NULL) {
                free(jogadores[i].missao);
            }
        }
        free(jogadores);
        printf("✅ Memória dos jogadores liberada!\n");
    }
}

// PROGRAMA PRINCIPAL
int main() {
    srand(time(NULL));
    
    printf("🎮 === SISTEMA WAR - MISSÕES ESTRATÉGICAS === 🎮\n");
    printf("            Versão Final Completa\n\n");
    
    int num_territorios, num_jogadores;
    
    // Configuração do jogo
    printf("Quantos territórios deseja cadastrar? ");
    scanf("%d", &num_territorios);
    
    printf("Quantos jogadores irão jogar? ");
    scanf("%d", &num_jogadores);
    
    if (num_territorios < 2 || num_jogadores < 2) {
        printf("❌ Mínimo de 2 territórios e 2 jogadores!\n");
        return 1;
    }
    
    // Alocação dinâmica
    Territorio* territorios = alocarTerritorios(num_territorios);
    Jogador* jogadores = alocarJogadores(num_jogadores);
    
    // Cadastro
    cadastrarTerritorios(territorios, num_territorios);
    cadastrarJogadores(jogadores, num_jogadores);
    
    // Atribuir missões
    printf("\n🎯 === ATRIBUINDO MISSÕES === 🎯\n");
    for (int i = 0; i < num_jogadores; i++) {
        atribuirMissao(&jogadores[i].missao, missoesPredefinidas, NUM_MISSOES);
        printf("✅ %s recebeu: %s\n", jogadores[i].nome, jogadores[i].missao);
    }
    
    // Exibir situação inicial
    exibirTerritorios(territorios, num_territorios);
    exibirJogadores(jogadores, num_jogadores);
    
    // Iniciar jogo
    menuPrincipal(territorios, num_territorios, jogadores, num_jogadores);
    
    // Liberação de memória
    liberarMemoria(territorios, jogadores, num_jogadores);
    
    printf("\n🎉 === JOGO ENCERRADO === 🎉\n");
    return 0;
}