#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Estrutura para representar um único produto da loja.
typedef struct surf {
    char descricao[100];
    int tipo; // 1:Parafina, 2:Leash, 3:Quilha, 4:Deck
    float preco;
    int idProduto;
    struct surf *prox;
    struct surf *ant;
} surf;

// Estrutura para armazenar o ID de um produto dentro de uma caixa.
typedef struct idDentroCaixa {
    int idProduto;
    struct idDentroCaixa *prox;
} idDentroCaixa;

// Estrutura para representar uma caixa de estoque, que guarda vários produtos de um mesmo tipo.
typedef struct Caixa {
    int codigoCaixa;
    idDentroCaixa *listaDeIds;
    int quantidade;
    struct Caixa *prox;
} Caixa;

// Ponteiros para controlar a lista duplamente encadeada de produtos.
surf *inicio = NULL;
surf *fim = NULL;
int tam = 0;

// Ponteiros para as pilhas de caixas de cada tipo de produto.
Caixa *pilha_parafinas = NULL;
Caixa *pilha_leashes = NULL;
Caixa *pilha_quilhas = NULL;
Caixa *pilha_decks = NULL;

// Variável para gerar códigos únicos para as caixas de estoque.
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

// Imprime a lista completa de todos os produtos cadastrados, em ordem de preço.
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

// Imprime um resumo do estoque, mostrando as caixas e a quantidade de itens em cada uma.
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

// Função auxiliar para converter o tipo (int) em nome (string)
const char* getNomeCategoria(int tipo) {
    switch (tipo) {
        case 1: return "Parafina";
        case 2: return "Leash";
        case 3: return "Quilha";
        case 4: return "Deck";
        default: return "Desconhecida";
    }
}

void ver_por_categoria(int categoria) {
    surf *aux = inicio;
    int encontrou = 0;
    const char* nomeCategoria = getNomeCategoria(categoria);

    printf("\n\n PRODUTOS DA CATEGORIA: %s (em ordem de preco) \n", nomeCategoria);

    while (aux != NULL) {
        if (aux->tipo == categoria) {
            printf("\n   > ID: %d | Item: %s | Valor: R$ %.2f\n", aux->idProduto, aux->descricao, aux->preco);
            encontrou = 1;
        }
        aux = aux->prox;
    }

    if (!encontrou) {
        printf("\nNenhum produto encontrado na categoria '%s'.\n", nomeCategoria);
    }
}

void ver_por_intervalo_preco(float preco_min, float preco_max) {
    surf *aux = inicio;
    int encontrou = 0;

    printf("\n\n PRODUTOS COM PRECO ENTRE R$%.2f E R$%.2f \n", preco_min, preco_max);

    while (aux != NULL) {
        if (aux->preco >= preco_min && aux->preco <= preco_max) {
            printf("\n   > ID: %d | Item: %s | Categoria: %s | Valor: R$ %.2f\n",
                   aux->idProduto, aux->descricao, getNomeCategoria(aux->tipo), aux->preco);
            encontrou = 1;
        }
        aux = aux->prox;
    }

    if (!encontrou) {
        printf("\nNenhum produto encontrado neste intervalo de preco.\n");
    }
}

surf remover_produto_por_id(int id){
    surf *aux = inicio; // Ponteiro auxiliar pra percorrer a lista.
    surf produto_removido;

    while(aux != NULL){
        if(aux->idProduto == id){
            // Copia os dados antes de remover
            produto_removido.idProduto = aux->idProduto;
            strcpy(produto_removido.descricao, aux->descricao);
            produto_removido.preco = aux->preco;
            produto_removido.tipo = aux->tipo;
            produto_removido.prox = NULL;
            produto_removido.ant = NULL;
            
            // Caso 1: É o único item da lista
            if (tam == 1) {
                inicio = NULL;
                fim = NULL;
            }
            // Caso 2: É o primeiro item da lista
            else if (aux == inicio) {
                inicio = aux->prox;
                inicio->ant = NULL;
            }
            // Caso 3: É o último item da lista
            else if (aux == fim) {
                fim = aux->ant;
                fim->prox = NULL;
            }
            // Caso 4: Está no meio da lista
            else {
                aux->ant->prox = aux->prox;
                aux->prox->ant = aux->ant;  
            }

            tam--;
            free(aux);
            
            return produto_removido;
        }
        aux = aux->prox;
    }

    // Se o loop acabar, o produto não foi encontrado
    printf("AVISO: Produto com ID %d nao foi encontrado.\n", id);
    produto_removido.idProduto = -1;
    return produto_removido;
}

// Da baixa em um item do estoque fisico.
void remover_do_estoque(int id, int tipo) {

    Caixa *pilha_aux = NULL; 
    Caixa *caixa_certa = NULL;
    Caixa **pilha_original = NULL;
    int achou = 0;

    // Aponta para a pilha da categoria certa
    switch(tipo) {
        case 1: pilha_original = &pilha_parafinas; 
        break;
        case 2: pilha_original = &pilha_leashes;   
        break;
        case 3: pilha_original = &pilha_quilhas;   
        break;
        case 4: pilha_original = &pilha_decks;      
        break;

        default: 
        return; // Tipo invalido
    }

    // Procura o produto na pilha, movendo as caixas para uma pilha auxiliar
    while (*pilha_original != NULL && !achou) {
        Caixa *caixa_atual = *pilha_original;
        *pilha_original = (*pilha_original)->prox;

        idDentroCaixa *id_aux = caixa_atual->listaDeIds;
        idDentroCaixa *id_ant = NULL;
        while(id_aux != NULL) {
            if (id_aux->idProduto == id) {
                achou = 1;
                caixa_certa = caixa_atual;
                
                if (id_ant == NULL) caixa_atual->listaDeIds = id_aux->prox;
                else id_ant->prox = id_aux->prox;
                
                free(id_aux);
                caixa_atual->quantidade--;
                break; 
            }
            id_ant = id_aux;
            id_aux = id_aux->prox;
        }

        if (!achou) {
            caixa_atual->prox = pilha_aux;
            pilha_aux = caixa_atual;
        }
    }

    // Devolve as caixas da pilha auxiliar para a pilha original
    while(pilha_aux != NULL){
        Caixa* caixa_devolvida = pilha_aux;
        pilha_aux = pilha_aux->prox;
        
        caixa_devolvida->prox = *pilha_original;
        *pilha_original = caixa_devolvida;
    }

    // Devolve a caixa onde o item foi encontrado (se não estiver vazia)
    if(caixa_certa != NULL){
        if(caixa_certa->quantidade > 0){
            caixa_certa->prox = *pilha_original;
            *pilha_original = caixa_certa;
        } else {
            free(caixa_certa); // Descarta a caixa se ficou vazia
        }
    }
}

int main() {
    add("Leash SurfPro", 2, 150.00, 201);
    add("Parafina SurfMax", 1, 12.00, 102);
    add("Quilha PrachaPro", 3, 450.90, 301);
    
    add("Deck Modelo 1", 4, 120.50, 401);
    add("Deck Modelo 2", 4, 125.00, 402);
    add("Deck Modelo 3", 4, 110.00, 403);
    add("Deck Modelo 4", 4, 130.00, 404);
    add("Deck Modelo 5", 4, 115.00, 405);
    add("Deck Modelo 6", 4, 140.00, 406); 

    //Imprimir estoque, selecionar a opção
    int n;

    while(1) {
        printf("\n\n          MENU DA LOJA DE SURF          \n");
        printf("1. Ver produtos por Categoria\n");
        printf("2. Ver produtos por Faixa de Preco\n");
        printf("3. Ver todos os produtos da loja\n");
        printf("4. Ver resumo do ESTOQUE\n");
        printf("5. Comprar Produto\n");
        printf("Sua escolha: ");
        scanf("%d", &n);

    
        if (n == 1){
            int x;
            printf("\nDigite o numero do produto: \n - 1:Parafina\n - 2:Leash\n - 3:Quilha\n - 4:Deck\n Sua escolha: ");
            scanf("%d", &x);
            ver_por_categoria(x);
            printf("Digite 1 para continuar ou 0 para encerrar: \n");
            scanf("%d", &n);
             
            while (n == 1){
                printf("Digite o numero do produto: \n - 1:Parafina\n - 2:Leash\n - 3:Quilha\n - 4:Deck\n Sua escolha: ");
                scanf("%d",&n);
                ver_por_categoria(x);
                printf("digite 1 para continuar ou 0 para encerrar: \n");
                scanf("%d",&n);

                if(n == 0) break;
            }   
        }
        else if(n == 2){
            float minimo;
            float maximo;

            printf("Digite o preco minimo: \n");
            scanf("%f", &minimo);

            printf("Digite o preco maximo: \n");
            scanf("%f", &maximo);

            ver_por_intervalo_preco(minimo, maximo);
        }

        else if(n == 3){
            imprimirProdutos();
        }
        else if(n == 4){
            imprimirEstoque();
        }
        else if(n == 5){
            int id_para_comprar;

            imprimirProdutos();

            printf("\nDigite o ID do produto que deseja comprar: ");
            scanf("%d", &id_para_comprar);

            surf produto_comprado = remover_produto_por_id(id_para_comprar);

            if(produto_comprado.idProduto != -1){
                printf("COMPRA REALIZADA COM SUCESSO\n");
                printf("Produto: %s\n", produto_comprado.descricao);
                printf("ID: %d\n", produto_comprado.idProduto);
                printf("Valor: R$ %.2f\n", produto_comprado.preco);

                remover_do_estoque(produto_comprado.idProduto, produto_comprado.tipo);
            
            } 
        } 
        else if(n == 0) break;    
    }
}