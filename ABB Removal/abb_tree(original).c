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

NO * remover(NO * aux, int chave){
    //aqui você vai remover o nó... passos:
    //se o nó tiver 1 filho, você vai substituir pelo filho
    //se o nó não tiver filhos, você vai substituir pelo nó nulo
    //se o nó tiver 2 filhos, você vai substituir pelo maior da subarvore esquerda
     return NULL;
}
int main() {
    add(52);
    add(30);
    add(12);
    add(25);
    add(58);
    imprimir_in(raiz);
    return 0;
}