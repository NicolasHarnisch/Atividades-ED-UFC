#include<stdio.h>
#include<stdlib.h>

typedef struct NO{
    char *nome;
    int salgado;
    int suco;
    int cafe;
    int brownie;
    float preco;
    struct NO *ant; 
    struct NO *prox; 
}NO;

NO * inicio = NULL;
NO * fim = NULL;
int tam = 0;

void add(char *nome, int salgado, int suco, int cafe, int brownie, int pos){
    if(pos >= 0 && pos<=tam){
        NO * novo = malloc(sizeof(NO));
        novo->nome = nome;
        novo->salgado = salgado;
        novo->suco = suco;
        novo->cafe = cafe;
        novo->brownie = brownie;
        novo->preco = 0.0;
        novo->prox = NULL;
        novo->ant = NULL;

        if(salgado > 0){
            novo->preco += 5*salgado;
        }
        if(suco > 0){
            novo->preco += 3*suco;
        }
        if(cafe > 0){
            novo->preco += 1.25*cafe;
        }
        if(brownie > 0){
            novo->preco += 6*brownie;
        }

        if(inicio == NULL){ //lista vazia
            inicio = novo;
            fim = novo;
        }else{//lista nao esta vazia
            if(pos == 0){ //adicionar no inicio!
                novo->prox = inicio;
                inicio->ant = novo;
                inicio = novo;
            }else if(pos == tam){ // adicionar no fim!
                fim->prox = novo;
                novo->ant = fim;
                fim = novo;
            }else{
                //adicionar no "meio"
                NO *aux = inicio;
                for(int i=0; i<pos;i++){
                    aux = aux->prox;
                }
                novo->prox = aux;
                novo->ant = aux->ant;
                novo->ant->prox = novo;
                aux->ant = novo;

            }
        }
        tam++;
    }else{
        printf("Posicao invalida! \n");
    }
}

void imprimir_um_pedido(NO * p){
    if(p != NULL){
        printf("\n PEDIDO A SER PREPARADO...\n");
        printf("Pedido do(a) %s:\n", p->nome);
        printf("Qtd de salgados: %i\n", p->salgado);
        printf("Qtd de sucos: %i\n", p->suco);
        printf("Qtd de cafes: %i\n", p->cafe);
        printf("Qtd de brownies: %i\n", p->brownie);
        printf("TOTAL: R$%f\n", p->preco);  
    }  
}

void remover(int pos){
    if(pos>= 0 && pos<tam){
        if(inicio != NULL){
            NO *lixo;
            if(pos == 0){ //remover o elemento do inicio

                lixo = inicio;
                if(tam == 1){
                    fim = NULL;
                }   
                inicio = inicio->prox; 
                if(tam != 1){
                    inicio->ant = NULL;
                }
                
            }else if(pos == tam-1){ //remover o elemento do fim
                lixo = fim;
                fim->ant->prox = NULL;
                fim = fim->ant;
            }else{//meio
                lixo = inicio;
                for(int i=0; i<pos;i++){
                    lixo = lixo->prox;
                }
            
                lixo->ant->prox = lixo->prox;
                lixo->prox->ant = lixo->ant;
                
            }
            imprimir_um_pedido(lixo);
            free(lixo);
            tam--;
        }else{
            printf("Lista vazia");
        }


    }else{
        printf("Posicao invalida! \n");
    }


}

void imprimir(){
    NO *aux = inicio;
    for(int i=0; i<tam; i++){

        printf("Pedido do(a) %s:\n", aux->nome);
        printf("Qtd de salgados: %i\n", aux->salgado);
        printf("Qtd de sucos: %i\n", aux->suco);
        printf("Qtd de cafes: %i\n", aux->cafe);
        printf("Qtd de brownies: %i\n", aux->brownie);
        printf("TOTAL: R$%f\n", aux->preco);

        aux = aux->prox;
    }
}

int main(){
    
    add("Eduarda", 1, 1, 0, 1, 0);
    //add("Yasmin", 0, 2, 0, 0, 0);
    //add("Andre", 1, 1, 0, 0, 0);
    //add("Pedro", 3, 1, 0, 1, 3);
    //add("Wesley", 1, 0, 1, 0, 0);
    //add("Felipe", 2, 1, 0, 0, 4);
    remover(0); 
    //remover(0); 
    //add("Gabriel", 1, 2, 0, 1, 4);
    //printf("\nElementos da lista restantes:\n");
    //imprimir();

    //remover(4);
    //remover(2);

}   




