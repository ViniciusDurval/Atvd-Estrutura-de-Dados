#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <locale.h>

#define MAX_ITENS 100

typedef struct {
    char nome[255];
    int quantidade;
} Item;

Item lista[MAX_ITENS];
int total_itens = 0;

void adicionar(char nome[], int quantidade) {
    for (int i = 0; i < total_itens; i++) {
        if (strcmp(lista[i].nome, nome) == 0) {
            lista[i].quantidade += quantidade;
            return;
        }
    }
    if (total_itens < MAX_ITENS) {
        strcpy(lista[total_itens].nome, nome);
        lista[total_itens].quantidade = quantidade;
        total_itens++;
    } else {
        printf("Lista cheia!\n");
    }
}

void remover(char nome[]) {
    for (int i = 0; i < total_itens; i++) {
        if (strcmp(lista[i].nome, nome) == 0) {
            for (int j = i; j < total_itens - 1; j++) {
                lista[j] = lista[j + 1];
            }
            total_itens--;
            return;
        }
    }
}

void listar() {
    for (int i = 0; i < total_itens; i++) {
        printf("%s: %d\n", lista[i].nome, lista[i].quantidade);
    }
}

int main() {
    setlocale(LC_ALL, "Portuguese");

    char comando[10], nome[255];
    int quantidade;
    printf("Bem-vindo à lista de compras!\n");
    printf("Comandos: ADD <nome> <quantidade>, REMOVE <nome>, LIST, EXIT\n");
    do {
        scanf("%s", comando);
            if (strcmp(comando, "ADD") == 0) {
                scanf("%s %d", nome, &quantidade);
                adicionar(nome, quantidade);
            } else if (strcmp(comando, "REMOVE") == 0) {
                scanf("%s", nome);
                remover(nome);
            } else if (strcmp(comando, "LIST") == 0) {
                listar();
            }
            else {
                printf("Comando inválido.\n");
            }

    } while (strcmp(comando, "EXIT") != 0);
    
    printf("Encerrando o programa.\n");

    return 0;
}