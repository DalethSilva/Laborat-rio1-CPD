#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define MAX_TAREFAS 100
#define MAX_NOME 50

typedef struct {
    char nome[MAX_NOME];
    int prioridade;
    time_t criacao;
} tarefa_t;

tarefa_t tarefas[MAX_TAREFAS];
int total_tarefas = 0;

void nova_tarefa(int prioridade, char *nome) {
    if (total_tarefas >= MAX_TAREFAS) {
        printf("ERRO: Lista de tarefas cheia!\n");
        return;
    }
    
    // Verifica se já existe tarefa com mesmo nome
    for (int i = 0; i < total_tarefas; i++) {
        if (strcmp(tarefas[i].nome, nome) == 0) {
            printf("ERRO: Já existe uma tarefa com esse nome!\n");
            return;
        }
    }
    
    // Cria nova tarefa
    strcpy(tarefas[total_tarefas].nome, nome);
    tarefas[total_tarefas].prioridade = prioridade;
    tarefas[total_tarefas].criacao = time(NULL);
    total_tarefas++;
    
    printf("Tarefa '%s' criada com prioridade %d\n", nome, prioridade);
}

void listar_tarefas(int min_prioridade) {
    printf("\n=== TAREFAS (prioridade >= %d) ===\n", min_prioridade);
    
    int encontrou = 0;
    for (int i = 0; i < total_tarefas; i++) {
        if (tarefas[i].prioridade >= min_prioridade) {
            char tempo[100];
            strcpy(tempo, ctime(&tarefas[i].criacao));
            tempo[strlen(tempo)-1] = '\0';  // remove \n
            
            printf("[%d] %s - Pri:%d - %s\n", 
                   i+1, 
                   tarefas[i].nome, 
                   tarefas[i].prioridade,
                   tempo);
            encontrou = 1;
        }
    }
    
    if (!encontrou) {
        printf("Nenhuma tarefa encontrada\n");
    }
}

void completar_tarefa(char *nome) {
    for (int i = 0; i < total_tarefas; i++) {
        if (strcmp(tarefas[i].nome, nome) == 0) {
            // Remove a tarefa (desloca as seguintes para trás)
            for (int j = i; j < total_tarefas - 1; j++) {
                tarefas[j] = tarefas[j + 1];
            }
            total_tarefas--;
            printf("Tarefa '%s' concluída e removida\n", nome);
            return;
        }
    }
    
    printf("TAREFA INEXISTENTE\n");
}

void mostrar_ajuda() {
    printf("\nCOMANDOS:\n");
    printf("  new <prioridade> <nome>  - criar nova tarefa\n");
    printf("  list <prioridade>        - listar tarefas (prioridade >= valor)\n");
    printf("  complete <nome>           - remover tarefa\n");
    printf("  help                      - mostrar esta ajuda\n");
    printf("  exit                       - sair\n");
}

int main() {
    char comando[100];
    char nome[50];
    int prioridade;
    
    printf("=== GESTOR DE TAREFAS SIMPLES ===\n");
    mostrar_ajuda();
    
    while (1) {
        printf("\n> ");
        fflush(stdout);
        
        // Lê o comando
        if (fgets(comando, sizeof(comando), stdin) == NULL) {
            break;
        }
        
        // Processa o comando
        if (strncmp(comando, "new", 3) == 0) {
            if (sscanf(comando, "new %d %s", &prioridade, nome) == 2) {
                if (prioridade >= 0 && prioridade <= 5) {
                    nova_tarefa(prioridade, nome);
                } else {
                    printf("Prioridade deve ser entre 0 e 5\n");
                }
            } else {
                printf("Uso: new <prioridade> <nome>\n");
            }
        }
        else if (strncmp(comando, "list", 4) == 0) {
            if (sscanf(comando, "list %d", &prioridade) == 1) {
                listar_tarefas(prioridade);
            } else {
                listar_tarefas(0);  // lista todas se não especificar
            }
        }
        else if (strncmp(comando, "complete", 8) == 0) {
            if (sscanf(comando, "complete %s", nome) == 1) {
                completar_tarefa(nome);
            } else {
                printf("Uso: complete <nome>\n");
            }
        }
        else if (strncmp(comando, "help", 4) == 0) {
            mostrar_ajuda();
        }
        else if (strncmp(comando, "exit", 4) == 0) {
            break;
        }
        else {
            printf("Comando desconhecido. Digite 'help'\n");
        }
    }
    
    printf("Até logo!\n");
    return 0;
}