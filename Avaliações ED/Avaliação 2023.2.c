#include <stdio.h>
#include <stdlib.h>
#include <string.h>

typedef struct no{
    char *cidade;
    double toneladas_cab;
    struct no *prox;
}NO;

// Ponteiros que controlam o início e o fim da lista.
NO *inicio = NULL; // Aponta para o primeiro nó da lista. Começa nulo (lista vazia).
NO *fim = NULL;    // Aponta para o último nó da lista. Começa nulo.
int tam = 0;       // Controla o número de elementos na lista.

// --- FUNÇÃO PARA ADICIONAR UM NOVO NÓ NA LISTA DE FORMA ORDENADA ---
void adicionar(char *cidade, double toneladas_cab){

    // 1. Aloca memória para o novo nó e preenche com os dados recebidos.
    NO *novo = malloc (sizeof(NO));
    novo->cidade = cidade;
    novo->toneladas_cab = toneladas_cab;
    novo->prox = NULL; // O próximo do novo nó é inicialmente nulo.

    // 2. Verifica se a lista está vazia.
    if(inicio == NULL){
        // Se estiver vazia, o novo nó se torna o início e o fim.
        inicio = novo;
        fim = novo;

    // 3. Se a lista NÃO estiver vazia, encontra a posição correta para inserção.
    }else{

        //Parte do codigo para adicionar as cidades em ordem descrente de toneladas de carbono emitidas

        NO *aux = inicio; // Ponteiro auxiliar para percorrer a lista.

        // Caso A: O novo nó tem mais emissões que o atual início.
        // Deve ser inserido na primeira posição.
        if (novo->toneladas_cab > inicio->toneladas_cab) {
            novo->prox = inicio; // O antigo início se torna o segundo.
            inicio = novo;       // O novo nó se torna o novo início.
        } else {
            // Caso B: O novo nó deve ser inserido no meio ou no fim da lista.
            // O loop avança 'aux' até encontrar o local exato da inserção.
            while (aux->prox != NULL && novo->toneladas_cab < aux->prox->toneladas_cab) {
                aux = aux->prox;
            }
            // Insere o novo nó na posição encontrada.
            novo->prox = aux->prox;
            aux->prox = novo;

            // Se o novo nó foi inserido no final, atualiza o ponteiro 'fim'.
            if (novo->prox == NULL) {
                fim = novo;
            }
        }
    }
    // 4. Incrementa o contador de tamanho da lista.
    tam++;
}

// --- FUNÇÃO PARA REMOVER O PRIMEIRO NÓ DA LISTA ---
// Como a lista está ordenada, esta função sempre remove a cidade com maior emissão.
char *remover(){
    // Prepara uma string de retorno para o caso da lista estar vazia.
    char *cidade = "Sem opcoes!";
    
    // Só tenta remover se a lista não estiver vazia.
    if(inicio != NULL){
        NO *lixo = inicio;         // Guarda o nó a ser removido em um ponteiro 'lixo'.
        cidade = inicio->cidade;   // Pega o nome da cidade para retornar.
        inicio = inicio->prox;     // Atualiza o início da lista para o próximo nó.
        free(lixo);                // Libera a memória do nó removido.
        tam--;                     // Decrementa o tamanho da lista.
    }
    // Retorna o nome da cidade que foi removida.
    return cidade;
}

// --- FUNÇÃO PARA IMPRIMIR TODOS OS ELEMENTOS DA LISTA ---
void imprimir(){
    NO *aux = inicio; // Ponteiro auxiliar para percorrer a lista.
    printf("\n");     // Pula uma linha para formatação.
    // Percorre a lista do início ao fim.
    for(int i=0; i<tam; i++){
        printf("Cidade: %s\n", aux->cidade);
        // CORREÇÃO: Usar %.1f para imprimir um double, não %s (que é para string).
        printf("Toneladas de Carb.: %.1f\n", aux->toneladas_cab); 
        aux = aux->prox; // Move o ponteiro para o próximo nó.
        printf("\n");    // Pula uma linha entre os registros.
    }
}

// --- FUNÇÃO PRINCIPAL: PONTO DE PARTIDA DO PROGRAMA ---
int main(){
    // Adiciona 5 cidades à lista. A cada chamada, a lista é reordenada.
    adicionar("Rio de Janeiro", 13.8);
    adicionar("Sao Paulo", 16.6);
    adicionar("Porto Velho", 23.3);
    adicionar("Altamira", 35.2);
    adicionar("Sao Felix do Xingu", 28.9);

    // Imprime um cabeçalho para o ranking.
    printf("Municipios e emissoes de gases do\n");
    printf("efeito estufa (dados em milhoes de toneladas de CO2e):");
    
    // Chama a função para imprimir a lista ordenada.
    imprimir();
    
    // Remove a cidade com maior emissão e imprime seu nome.
    printf("Cidade com maior qtd de GEE: %s.\n", remover());
    
    // Retorna 0 para indicar que o programa terminou com sucesso.
    return 0;
}