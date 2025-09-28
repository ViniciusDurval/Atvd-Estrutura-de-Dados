#include <stdio.h>
#include <string.h>
#include <locale.h>

#define MAX_PEDIDOS 100

typedef struct {
    int id;
    char cliente[255];
} Pedido;

Pedido pedidos[MAX_PEDIDOS];
int total_pedidos = 0;

void adicionar(int id, char cliente[]) {
    for (int i = 0; i < total_pedidos; i++) {
        if (pedidos[i].id == id) {
            printf("ID %d já existe!\n", id);
            return;
        }
    }

    pedidos[total_pedidos].id = id;
    strcpy(pedidos[total_pedidos].cliente, cliente);
    total_pedidos++;
}

void entregar(int id) {
    for (int i = 0; i < total_pedidos; i++) {
        if (pedidos[i].id == id) {
            for (int j = i; j < total_pedidos - 1; j++) {
                pedidos[j] = pedidos[j + 1];
            }
            total_pedidos--;
            return;
        }
    }
    printf("Pedido com ID %d não encontrado!\n", id);
}

void listar() {
    printf("Pedidos pendentes:\n");
    for (int i = 0; i < total_pedidos; i++) {
        printf("%d: %s\n", pedidos[i].id, pedidos[i].cliente);
    }
}

int main() {
    char comando[10];
    int id;
    char cliente[255];
    setlocale(LC_ALL, "Portuguese");
    printf("Sistema de Gerenciamento de Entregas\n");

    while (1) {
        printf("\nDigite um comando (ADD id nome, ENTREGAR id, LIST, SAIR):\n");
        scanf("%s", comando);

        if (strcmp(comando, "ADD") == 0) {
            scanf("%d %s", &id, cliente);
            adicionar(id, cliente);
        } else if (strcmp(comando, "ENTREGAR") == 0) {
            scanf("%d", &id);
            entregar(id);
        } else if (strcmp(comando, "LIST") == 0) {
            listar();
        } else if (strcmp(comando, "SAIR") == 0) {
            break;
        } else {
            printf("Comando inválido!\n");
        }
    }
    printf("Encerrando o programa.\n");
    return 0;
}