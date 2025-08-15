#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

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

// Estrutura para representar um pedido na fila de entrega 
typedef struct PedidoEntrega {
    surf produto; // Dados do produto vendido
    char nomeCliente[100];
    char cpf[12];
    char cep[9];
    char rua[100];
    int numero;
    char complemento[50];
    struct PedidoEntrega *prox;
} PedidoEntrega;


// Ponteiros para controlar a lista duplamente encadeada de produtos.
surf *inicio = NULL;
surf *fim = NULL;
int tam = 0;

// Ponteiros para as pilhas de caixas de cada tipo de produto.
Caixa *pilha_parafinas = NULL;
Caixa *pilha_leashes = NULL;
Caixa *pilha_quilhas = NULL;
Caixa *pilha_decks = NULL;

// Ponteiros para a fila de pedidos para entrega 
PedidoEntrega *fila_inicio = NULL;
PedidoEntrega *fila_fim = NULL;

// Variável para gerar códigos únicos para as caixas de estoque.
int proximo_codigo_caixa = 5001;

// Protótipos das funções
void add(const char *descricao, int tipo, float preco, int idProduto);
void imprimirProdutos();
void imprimirEstoque();
const char* getNomeCategoria(int tipo);
void ver_por_categoria(int categoria);
void ver_por_intervalo_preco(float preco_min, float preco_max);
surf remover_produto_por_id(int id);
void remover_do_estoque(int id, int tipo);
void adicionar_a_fila_entrega(surf produto_vendido, const char* nome, const char* cpf, const char* cep, const char* rua, int numero, const char* complemento);
void remover_da_fila_entrega();
void popular_loja_automaticamente();
void simular_revenda_automatica();
void simular_entrega_automatica();


void adicionar_a_fila_entrega(surf produto_vendido, const char* nome, const char* cpf, const char* cep, const char* rua, int numero, const char* complemento) {
    PedidoEntrega *novo_pedido = (PedidoEntrega*) malloc(sizeof(PedidoEntrega));
    if (novo_pedido == NULL) {
        printf("Erro de alocacao de memoria para o pedido!\n");
        return;
    }

    // Copia os dados do produto e do cliente para o novo nó da fila
    novo_pedido->produto = produto_vendido;
    strcpy(novo_pedido->nomeCliente, nome);
    strcpy(novo_pedido->cpf, cpf);
    strcpy(novo_pedido->cep, cep);
    strcpy(novo_pedido->rua, rua);
    novo_pedido->numero = numero;
    strcpy(novo_pedido->complemento, complemento);
    novo_pedido->prox = NULL;

    if (fila_fim == NULL) { // Se a fila está vazia
        fila_inicio = novo_pedido;
        fila_fim = novo_pedido;
    } else { // Adiciona no fim da fila
        fila_fim->prox = novo_pedido;
        fila_fim = novo_pedido;
    }

    printf(" -> Pedido do produto ID %d adicionado a fila de entrega para o cliente %s.\n", produto_vendido.idProduto, nome);
}

void remover_da_fila_entrega() {
    if (fila_inicio == NULL) {
        printf("\nFila de entrega vazia. Nenhum produto para entregar.\n");
        return;
    }

    PedidoEntrega *pedido_saindo = fila_inicio;
    fila_inicio = fila_inicio->prox;
    if (fila_inicio == NULL) {
        fila_fim = NULL;
    }

    printf("\n------------------------------------------------\n");
    printf("Produto saindo para entrega...\n");
    printf(" -> Dados do Produto:\n");
    printf("    ID: %d | Item: %s | Valor: R$ %.2f\n", pedido_saindo->produto.idProduto, pedido_saindo->produto.descricao, pedido_saindo->produto.preco);
    printf(" -> Dados do Cliente:\n");
    printf("    Nome: %s\n", pedido_saindo->nomeCliente);
    printf("    Endereco: %s, No %d, %s - CEP: %s\n", pedido_saindo->rua, pedido_saindo->numero, pedido_saindo->complemento, pedido_saindo->cep);
    printf("------------------------------------------------\n");

    free(pedido_saindo);
}

void popular_loja_automaticamente() {
    srand(time(NULL));
    printf("Adicionando 100 produtos ao estoque...\n");
    for (int i = 0; i < 100; i++) {
        int tipo = (rand() % 4) + 1;
        float preco = (float)(rand() % 500) + 10.0;
        char descricao[100];
        int id = (tipo * 1000) + i;
        sprintf(descricao, "%s Automatico #%d", getNomeCategoria(tipo), i + 1);
        add(descricao, tipo, preco, id);
    }
    printf("Produtos adicionados com sucesso!\n");
}

void simular_revenda_automatica() {
    printf("Simulando a compra de 20 produtos distintos...\n");
    int compras_realizadas = 0;
    surf *aux = inicio; 

    while (compras_realizadas < 20 && aux != NULL) {
        int id_para_comprar = aux->idProduto;
        surf produto_comprado = remover_produto_por_id(id_para_comprar);

        if (produto_comprado.idProduto != -1) {
            printf("\nCOMPRA SIMULADA %d/20:\n", compras_realizadas + 1);
            printf(" -> Produto: %s (ID: %d)\n", produto_comprado.descricao, produto_comprado.idProduto);
            
            remover_do_estoque(produto_comprado.idProduto, produto_comprado.tipo);
            adicionar_a_fila_entrega(produto_comprado, "Cliente Simulado", "12345678900", "12345-678",  "Rua da Simulacao", 100 + compras_realizadas, "Apto 101");

            compras_realizadas++;
        }
        // Avança para o próximo produto disponível para compra
        // Precisamos reiniciar a busca do início, pois 'aux' foi liberado
        aux = inicio; 
    }
    if (compras_realizadas < 20) {
        printf("\nNao foi possivel simular 20 compras. Apenas %d produtos estavam disponiveis.\n", compras_realizadas);
    }
}

void simular_entrega_automatica() {
    printf("Simulando a entrega de 10 produtos...\n");
    for (int i = 0; i < 10; i++) {
        printf("\nProcessando entrega %d/10:", i+1);
        remover_da_fila_entrega();
    }
}

int main() {
    // Carga inicial de alguns produtos para o menu interativo funcionar desde o início 
    add("Leash SurfPro", 2, 150.00, 201);
    add("Parafina SurfMax", 1, 12.00, 102);
    add("Quilha PrachaPro", 3, 450.90, 301);
    add("Deck Modelo 1", 4, 120.50, 401);

    int n;

    while(1) {
        printf("\n\n           MENU DA LOJA DE SURF           \n");
        printf("--------------------------------------------\n");
        printf("1. Ver produtos por Categoria\n");
        printf("2. Ver produtos por Faixa de Preco\n");
        printf("3. Ver todos os produtos da loja\n");
        printf("4. Ver resumo do ESTOQUE\n");
        printf("5. Comprar Produto\n");
        printf("--------------------------------------------\n");
        printf("          ETAPAS DE SIMULACAO    \n");
        printf("6. (ETAPA 1) Popular Loja com 100 Produtos\n");
        printf("7. (ETAPA 2) Simular Compra de 20 Produtos\n");
        printf("8. (ETAPA 3) Simular Entrega de 10 Pedidos\n");
        printf("--------------------------------------------\n");
        printf("0. Sair do Programa\n");
        printf("Sua escolha: ");
        scanf("%d", &n);

    
        if (n == 1){
            int x;
            printf("\nDigite o numero da categoria: \n - 1:Parafina\n - 2:Leash\n - 3:Quilha\n - 4:Deck\n Sua escolha: ");
            scanf("%d", &x);
            ver_por_categoria(x);
        }
        else if(n == 2){
            float minimo, maximo;
            printf("Digite o preco minimo: ");
            scanf("%f", &minimo);
            printf("Digite o preco maximo: ");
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
                
                char nome[100], cpf[12], cep[9], rua[100], comp[50];
                int num;
                printf("Digite o nome do cliente: ");
                scanf(" %[^\n]", nome);
                printf("Digite o CPF (so numeros): ");
                scanf("%s", cpf);
                printf("Digite o CEP (so numeros): ");
                scanf("%s", cep);
                printf("Digite a Rua: ");
                scanf(" %[^\n]", rua);
                printf("Digite o Numero: ");
                scanf("%d", &num);
                printf("Digite o Complemento: ");
                scanf(" %[^\n]", comp);

                remover_do_estoque(produto_comprado.idProduto, produto_comprado.tipo);
                adicionar_a_fila_entrega(produto_comprado, nome, cpf, cep, rua, num, comp);
            } 
        }
        else if(n == 6) {
            printf("\n   EXECUTANDO ETAPA 1: RECEBIMENTO   \n");
            popular_loja_automaticamente();
            imprimirEstoque();
            printf("\n   ETAPA 1 CONCLUIDA   \n");
        }
        else if(n == 7) {
            printf("\n   EXECUTANDO ETAPA 2: REVENDA   \n");
            simular_revenda_automatica();
            printf("\n   ETAPA 2 CONCLUIDA   \n");
        }
        else if(n == 8) {
            printf("\n   EXECUTANDO ETAPA 3: ENTREGA   \n");
            simular_entrega_automatica();
            printf("\n   ETAPA 3 CONCLUIDA   \n");
        }
        else if(n == 0) {
            break;
        }
        else {
            printf("\nOpcao invalida. Tente novamente.\n");
        }
    }
    return 0;
}


void add(const char *descricao, int tipo, float preco, int idProduto) {
    surf *novo = malloc(sizeof(surf));
    strcpy(novo->descricao, descricao);
    novo->tipo = tipo;
    novo->preco = preco;
    novo->idProduto = idProduto;
    novo->prox = NULL;
    novo->ant = NULL;

    if (inicio == NULL) {
        inicio = novo;
        fim = novo;
    } else if (novo->preco < inicio->preco) {
        novo->prox = inicio;
        inicio->ant = novo;
        inicio = novo;
    } else {
        surf *aux = inicio;
        while (aux->prox != NULL && aux->prox->preco <= novo->preco) {
            aux = aux->prox;
        }
        if (aux->prox == NULL) {
            aux->prox = novo;
            novo->ant = aux;
            fim = novo;
        } else {
            novo->prox = aux->prox;
            novo->ant = aux;
            aux->prox->ant = novo;
            aux->prox = novo;
        }
    }
    tam++;
    Caixa *caixa_para_usar = NULL;
    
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
        while(aux != NULL) {
            printf("\n");
            printf("   > ID: %d\n", aux->idProduto);
            printf("   > Item: %s\n", aux->descricao);
            printf("   > Categoria: %s\n", getNomeCategoria(aux->tipo));
            printf("   > Valor: R$ %.2f\n", aux->preco);
            aux = aux->prox;
        }
    }
}

void imprimirEstoque() {
    printf("\n\n      ESTOQUE DA LOJA      \n");
    printf("\n    ESTOQUE DE PARAFINAS (Tipo 1)    \n");
    if (pilha_parafinas == NULL) {
        printf("   Vazio.\n");
    } else {
        Caixa *aux = pilha_parafinas;
        while(aux != NULL) {
            printf("   Caixa [Cod: %d] com %d unidades.\n", aux->codigoCaixa, aux->quantidade);
            aux = aux->prox;
        }
    }
    printf("\n    ESTOQUE DE LEASHES (Tipo 2)    \n");
    if (pilha_leashes == NULL) {
        printf("   Vazio.\n");
    } else {
        Caixa *aux = pilha_leashes;
        while(aux != NULL) {
            printf("   Caixa [Cod: %d] com %d unidades.\n", aux->codigoCaixa, aux->quantidade);
            aux = aux->prox;
        }
    }
    printf("\n    ESTOQUE DE QUILHAS (Tipo 3)    \n");
    if (pilha_quilhas == NULL) {
        printf("   Vazio.\n");
    } else {
        Caixa *aux = pilha_quilhas;
        while(aux != NULL) {
            printf("   Caixa [Cod: %d] com %d unidades.\n", aux->codigoCaixa, aux->quantidade);
            aux = aux->prox;
        }
    }
    printf("\n    ESTOQUE DE DECKS (Tipo 4)    \n");
    if (pilha_decks == NULL) {
        printf("   Vazio.\n");
    } else {
        Caixa *aux = pilha_decks;
        while(aux != NULL) {
            printf("   Caixa [Cod: %d] com %d unidades.\n", aux->codigoCaixa, aux->quantidade);
            aux = aux->prox;
        }
    }
}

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
    surf *aux = inicio;
    surf produto_removido;
    produto_removido.idProduto = -1; 

    while(aux != NULL){
        if(aux->idProduto == id){
            produto_removido.idProduto = aux->idProduto;
            strcpy(produto_removido.descricao, aux->descricao);
            produto_removido.preco = aux->preco;
            produto_removido.tipo = aux->tipo;
            produto_removido.prox = NULL;
            produto_removido.ant = NULL;
            
            if (tam == 1) {
                inicio = NULL;
                fim = NULL;
            }
            else if (aux == inicio) {
                inicio = aux->prox;
                inicio->ant = NULL;
            }
            else if (aux == fim) {
                fim = aux->ant;
                fim->prox = NULL;
            }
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
    if (produto_removido.idProduto == -1) {
      printf("AVISO: Produto com ID %d nao foi encontrado para remocao.\n", id);
    }
    return produto_removido;
}

void remover_do_estoque(int id, int tipo) {
    Caixa *pilha_aux = NULL; 
    Caixa *caixa_certa = NULL;
    Caixa **pilha_original = NULL;
    int achou = 0;

    switch(tipo) {
        case 1: pilha_original = &pilha_parafinas; break;
        case 2: pilha_original = &pilha_leashes;   break;
        case 3: pilha_original = &pilha_quilhas;   break;
        case 4: pilha_original = &pilha_decks;     break;
        default: return;
    }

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

    while(pilha_aux != NULL){
        Caixa* caixa_devolvida = pilha_aux;
        pilha_aux = pilha_aux->prox;
        
        caixa_devolvida->prox = *pilha_original;
        *pilha_original = caixa_devolvida;
    }

    if(caixa_certa != NULL){
        if(caixa_certa->quantidade > 0){
            caixa_certa->prox = *pilha_original;
            *pilha_original = caixa_certa;
        } else {
            printf(" -> A caixa [Cod: %d] ficou vazia e foi descartada.\n", caixa_certa->codigoCaixa);
            free(caixa_certa);
        }
    }
}