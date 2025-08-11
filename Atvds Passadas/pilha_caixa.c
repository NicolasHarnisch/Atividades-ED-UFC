#include<stdio.h>
#include<stdlib.h>

typedef struct NO{
    int cod;
    float peso;
    float altura;
    float largura;
    float profundidade;
    float valor;
    struct NO *prox; 
}NO;

typedef struct PILHA{
    NO * topo;
    int tam;
}PILHA;

PILHA* construtor_pilha(){

    PILHA *p = malloc(sizeof(PILHA));
    p->topo = NULL;
    p->tam = 0;
    return p;

}

void add(PILHA *p, int cod, float peso, float altura, float largura, float profundidade, float valor){
        NO * novo = malloc(sizeof(NO));
        novo->cod = cod;
        novo->peso = peso;
        novo->altura = altura;
        novo->largura = largura;
        novo->profundidade = profundidade;
        novo->valor = valor;
        novo->prox = NULL;

        if(p->topo == NULL){ //pilha vazia
            p->topo = novo;
        }else{//pilha nao esta vazia
            //adicionar no TOPO!
            novo->prox = p->topo;
            p->topo = novo;
        }
        p->tam++;
}

void imprimir_uma_caixa(NO * c){
    if(c != NULL){
        printf("\n CAIXA EMPILHADA...\n");
        printf("Codigo: %d\n", c->cod);
        printf("Volume: %f\n", c->altura*c->largura*c->profundidade);
        printf("Valor: %f\n", c->valor);
    }  
}

void remover(PILHA *p){
        if(p->topo != NULL){ //pilha nao esta vazia!
            NO *lixo;
            //remover o elemento do topo
            lixo = p->topo;
            p->topo = p->topo->prox; 
            imprimir_uma_caixa(lixo);
            free(lixo);
            p->tam--;
        }else{
            printf("Lista vazia");
        }
}

void imprimir(PILHA *p){
    NO *aux = p->topo;
    printf("IMPRIMINDO PILHA...\n");
    if(p->tam == 0){
        printf("Pilha esta vazia!\n");
    }
    for(int i=0; i<p->tam; i++){
        printf("Codigo: %d\n", aux->cod);
        printf("Volume: %f\n", aux->altura*aux->largura*aux->profundidade);
        printf("Valor: %f\n", aux->valor);
        aux = aux->prox;
    }
}

int main(){
    PILHA * pilha1 = construtor_pilha();

    add(pilha1, 1101, 1.0, 1.5, 0.5, 1.0, 100.0);
    add(pilha1, 1181, 0.7, 1.0, 0.2, 1.0, 50.0);
    add(pilha1, 201, 1.4, 1.3, 0.8, 1.0, 70.0);

    PILHA * pilha2 = construtor_pilha();
    add(pilha2, 301, 1.0, 1.2, 0.4, 1.0, 90.0);
    add(pilha2, 881, 0.9, 1.0, 0.5, 1.0, 50.0);

    PILHA * pilha3 = construtor_pilha();

    imprimir(pilha1);
    imprimir(pilha2);
    imprimir(pilha3);
}   




