#include <stdio.h>
#include <stdlib.h>
#include <string.h>

typedef struct surf {
    char descricao[100];
    int tipo; // 1:Parafina, 2:Leash, 3:Quilha, 4:Deck
    float preco;
    int idProduto;
    struct surf *prox;
    struct surf *ant;
} surf;

typedef struct idDentroCaixa {
    int idProduto;
    struct idDentroCaixa *prox;
} idDentroCaixa;

typedef struct Caixa {
    int codigoCaixa;
    idDentroCaixa *listaDeIds;
    int quantidade;
    struct Caixa *prox;
} Caixa;

surf *inicio = NULL;
surf *fim = NULL;
int tam = 0;

Caixa *pilha_parafinas = NULL;
Caixa *pilha_leashes = NULL;
Caixa *pilha_quilhas = NULL;
Caixa *pilha_decks = NULL;

int proximo_codigo_caixa = 5001;

void add(const char *descricao, int tipo, float preco, int idProduto) {
    surf *novo = malloc(sizeof(surf));
    strcpy(novo->descricao, descricao);
    novo->tipo = tipo;
    novo->preco = preco;
    novo->idProduto = idProduto;
    novo->prox = NULL;
    novo->ant = NULL;

    // Caso 1: Novo produto é Add
    if (inicio == NULL) {
        inicio = novo;
        fim = novo;
    // Caso 2: Se o produto for o mais barato, ele vai pro início.
    } else if (novo->preco < inicio->preco) {
        novo->prox = inicio;
        inicio->ant = novo;
        inicio = novo;
    // Caso 3: Add o produto no meio ou no fim.
    } else {
        surf *aux = inicio;
        while (aux->prox != NULL && aux->prox->preco <= novo->preco) {
            aux = aux->prox;
        }
        // Add no fim.
        if (aux->prox == NULL) {
            aux->prox = novo;
            novo->ant = aux;
            fim = novo;
        // Add no meio.
        } else {
            novo->prox = aux->prox;
            novo->ant = aux;
            aux->prox->ant = novo;
            aux->prox = novo;
        }
    }
    tam++;
    Caixa *caixa_para_usar = NULL;
    
    // Lógica para Parafina 
    if (tipo == 1) {
        if (pilha_parafinas == NULL || pilha_parafinas->quantidade >= 50) {
            Caixa *nova_caixa = (Caixa*) malloc(sizeof(Caixa));
            nova_caixa->codigoCaixa = proximo_codigo_caixa++;
            nova_caixa->quantidade = 0;
            nova_caixa->listaDeIds = NULL;
            nova_caixa->prox = pilha_parafinas;
            pilha_parafinas = nova_caixa;
        }
        caixa_para_usar = pilha_parafinas;
    }
    // Lógica para Leash 
    else if (tipo == 2) {
        if (pilha_leashes == NULL || pilha_leashes->quantidade >= 25) {
            Caixa *nova_caixa = (Caixa*) malloc(sizeof(Caixa));
            nova_caixa->codigoCaixa = proximo_codigo_caixa++;
            nova_caixa->quantidade = 0;
            nova_caixa->listaDeIds = NULL;
            nova_caixa->prox = pilha_leashes;
            pilha_leashes = nova_caixa;
        }
        caixa_para_usar = pilha_leashes;
    }
    // Lógica para Quilha 
    else if (tipo == 3) {
        if (pilha_quilhas == NULL || pilha_quilhas->quantidade >= 10) {
            Caixa *nova_caixa = (Caixa*) malloc(sizeof(Caixa));
            nova_caixa->codigoCaixa = proximo_codigo_caixa++;
            nova_caixa->quantidade = 0;
            nova_caixa->listaDeIds = NULL;
            nova_caixa->prox = pilha_quilhas;
            pilha_quilhas = nova_caixa;
        }
        caixa_para_usar = pilha_quilhas;
    }
    // Lógica para Deck 
    else if (tipo == 4) {
        if (pilha_decks == NULL || pilha_decks->quantidade >= 5) {
            Caixa *nova_caixa = (Caixa*) malloc(sizeof(Caixa));
            nova_caixa->codigoCaixa = proximo_codigo_caixa++;
            nova_caixa->quantidade = 0;
            nova_caixa->listaDeIds = NULL;
            nova_caixa->prox = pilha_decks;
            pilha_decks = nova_caixa;
        }
        caixa_para_usar = pilha_decks;
    }

    // Se encontramos uma caixa para usar, adiciona o ID do produto nela
    if (caixa_para_usar != NULL) {
        idDentroCaixa *novo_id = (idDentroCaixa*) malloc(sizeof(idDentroCaixa));
        novo_id->idProduto = idProduto;
        novo_id->prox = caixa_para_usar->listaDeIds;
        caixa_para_usar->listaDeIds = novo_id;
        caixa_para_usar->quantidade++;
    }
}

void imprimirProdutos() {
    if (tam == 0) { 
        printf("\nSem produtos no estoque.\n");
    } 
    else {
        printf("\n\n<<<<< PRODUTOS DA LOJA >>>>>\n");
        surf *aux = inicio;

        for (int i = 0; i < tam; i++) {
            printf("\n");
            printf("Ficha do Produto #%d:\n", i + 1);
            printf("  > ID: %d\n", aux->idProduto);
            printf("  > Item: %s\n", aux->descricao);
            printf("  > Categoria: %d\n", aux->tipo);
            printf("  > Valor: R$ %.2f\n", aux->preco);

            aux = aux->prox;
        }
    }
}

void imprimirEstoque() {
    printf("\n\n<<<<< ESTOQUE DA LOJA >>>>>\n");

    // Imprime Parafinas
    printf("\n--- ESTOQUE DE PARAFINAS (Tipo 1) ---\n");
    if (pilha_parafinas == NULL) {
        printf("  Vazio.\n");
    } else {
        Caixa *aux = pilha_parafinas;
        while(aux != NULL) {
            printf("  Caixa [Cod: %d] com %d unidades.\n", aux->codigoCaixa, aux->quantidade);
            aux = aux->prox;
        }
    }

    // Imprime Leashes
    printf("\n--- ESTOQUE DE LEASHES (Tipo 2) ---\n");
    if (pilha_leashes == NULL) {
        printf("  Vazio.\n");
    } else {
        Caixa *aux = pilha_leashes;
        while(aux != NULL) {
            printf("  Caixa [Cod: %d] com %d unidades.\n", aux->codigoCaixa, aux->quantidade);
            aux = aux->prox;
        }
    }

    // Imprime Quilhas
    printf("\n--- ESTOQUE DE QUILHAS (Tipo 3) ---\n");
    if (pilha_quilhas == NULL) {
        printf("  Vazio.\n");
    } else {
        Caixa *aux = pilha_quilhas;
        while(aux != NULL) {
            printf("  Caixa [Cod: %d] com %d unidades.\n", aux->codigoCaixa, aux->quantidade);
            aux = aux->prox;
        }
    }

    // Imprime Decks
    printf("\n--- ESTOQUE DE DECKS (Tipo 4) ---\n");
    if (pilha_decks == NULL) {
        printf("  Vazio.\n");
    } else {
        Caixa *aux = pilha_decks;
        while(aux != NULL) {
            printf("  Caixa [Cod: %d] com %d unidades.\n", aux->codigoCaixa, aux->quantidade);
            aux = aux->prox;
        }
    }
}


int main() {
    add("Leash SurfPro", 2, 150.00, 201);
    add("Parafina SurfMax", 1, 12.00, 102);
    add("Quilha PrachaPro", 3, 450.90, 301);
    
    printf("\n--- Adicionando 6 decks para testar a pilha ---\n");
    add("Deck Modelo 1", 4, 120.50, 401);
    add("Deck Modelo 2", 4, 125.00, 402);
    add("Deck Modelo 3", 4, 110.00, 403);
    add("Deck Modelo 4", 4, 130.00, 404);
    add("Deck Modelo 5", 4, 115.00, 405);
    add("Deck Modelo 6", 4, 140.00, 406); 
    
    imprimirProdutos();
    imprimirEstoque();

    return 0;
}