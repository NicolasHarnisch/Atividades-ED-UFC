#include <stdio.h>
#include <stdlib.h>

typedef struct NO{
    int chave;
    struct NO *dir;
    struct NO *esq;
}NO;

NO *raiz = NULL;
int tam = 0;

NO * buscar(NO* aux, int chave){
    if(aux == NULL){
        //arvore esta vazia
        return NULL;
    }else if(chave == aux->chave){
        //encontrei
        return aux;
    }else if(chave < aux->chave){
        //descer para esq?
        if(aux->esq != NULL){
            return buscar(aux->esq, chave);
        }else{
            return aux;
        }
    }else{
        //descer para dir
        if(aux->dir != NULL){
            return buscar(aux->dir, chave);
        }else{
            return aux;
        }
    }
}

void add(int chave){
    NO * novo = malloc(sizeof(NO));
    novo->chave = chave;
    novo->esq = NULL;
    novo->dir = NULL;
    NO * aux = buscar(raiz, chave);
    if(aux == NULL){
        //arvore esta vazia
        raiz = novo;
    }else if(aux->chave == chave){
        printf("Adição nao permitida. Chave duplicada\n");
        free(novo);
    }else{
        //pai do no que eu quero adicionar
        if(chave < aux->chave){
            aux->esq = novo;
        }else{
            aux->dir = novo;
        }
    }
}

void imprimir_in(NO * aux){
    if(aux != NULL){
        imprimir_in(aux->esq);
        printf("%d\n", aux->chave);
        imprimir_in(aux->dir);
    }
}

NO* encontrarMaior(NO* aux) {
    if (aux == NULL) {
        return NULL;
    }
    while (aux->dir != NULL) {
        aux = aux->dir;
    }
    return aux;
}

NO * remover(NO * aux, int chave){
    //aqui você vai remover o nó... passos:
    //se o nó tiver 1 filho, você vai substituir pelo filho
    //se o nó não tiver filhos, você vai substituir pelo nó nulo
    //se o nó tiver 2 filhos, você vai substituir pelo maior da subarvore esquerda
    
    // Se a árvore estiver vazia, não faz nada
    if(aux == NULL){
        return NULL;
    }

    // Procura o nó a ser removido
    if(chave < aux->chave){
        aux->esq = remover(aux->esq, chave);
    }else if(chave > aux->chave){
        aux->dir = remover(aux->dir, chave);
    }

    // Encontrou o nó 
    else{
        // CASO 1 e 2: O nó tem 0 ou 1 filho
        if(aux->esq == NULL){
            NO* temp = aux->dir;
            free(aux);
            return temp;
        }else if(aux->dir == NULL){
            NO* temp = aux->esq;
            free(aux);
            return temp;
        }

        // CASO 3: O nó tem 2 filhos
        NO* temp = encontrarMaior(aux->esq);
        aux->chave = temp->chave;
        aux->esq = remover(aux->esq, temp->chave);
    }
    return aux;
}

int main() {
    add(52);
    add(30);
    add(12);
    add(25);
    add(58);

    printf("Arvore original em ordem: \n");
    imprimir_in(raiz);
    raiz = remover(raiz, 30); 
    printf("Arvore apos a remocao: \n");
    imprimir_in(raiz);
    return 0;
}