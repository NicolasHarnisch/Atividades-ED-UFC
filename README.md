![Linguagem](https://img.shields.io/badge/Linguagem-C-blue.svg)
![Plataforma](https://img.shields.io/badge/Plataforma-Windows%20%7C%20Linux%20%7C%20macOS-lightgrey.svg)

# Estrutura de Dados - UFC 🎓

Este repositório contém os trabalhos práticos desenvolvidos na disciplina de **Estrutura de Dados** na Universidade Federal do Ceará (UFC), focados na implementação e aplicação de estruturas de dados fundamentais utilizando a linguagem C.

---

### 📖 Sobre o Projeto

O projeto central deste repositório é um **Sistema de Gestão para uma Loja de Surf**, uma aplicação de console desenvolvida para simular o controlo de inventário e vendas de uma loja. O objetivo é aplicar conceitos teóricos de estruturas de dados em um cenário prático, focando na eficiência de manipulação de dados, gestão de memória e modularidade do código.

---

### 🚀 Estruturas Implementadas

✅ **Lista Duplamente Encadeada (Produtos da Loja)**
* Implementação de uma lista duplamente encadeada para armazenar o catálogo de produtos, ordenada por preço.
* Suporta operações de inserção, remoção, busca e exibição de produtos.

✅ **Pilhas (Gestão de Stock)**
* Utilização de quatro pilhas distintas para gerir o stock de caixas para cada categoria de produto (Parafina, Leash, Quilha, Deck).
* A lógica segue o princípio LIFO (Last-In, First-Out) para a gestão das caixas.

✅ **Fila (Pedidos para Entrega)**
* Implementação de uma fila para gerir os pedidos de entrega dos produtos vendidos, garantindo a ordem de chegada.
* A lógica segue o princípio FIFO (First-In, First-Out) para processar as entregas.

---

### 💻 Tecnologias e Conceitos

* **Linguagem:** C
* **Conceitos Principais:** Listas Duplamente Encadeadas, Pilhas, Filas, Alocação Dinâmica de Memória (`malloc`, `free`), Ponteiros, `Structs` e Modularização de Código.
* **Compilador:** GCC (MinGW no Windows)

---

### ⚙️ Como Executar

Para compilar e executar o sistema de gestão, siga os passos abaixo.

1.  **Clone o repositório:**
    ```bash
    git clone https://github.com/NicolasHarnisch/Activities-ED-UFC.git](https://github.com/NicolasHarnisch/Activities-ED-UFC.git)
    ```

2.  **Navegue até a pasta do projeto:**
    ```bash
    cd nome-da-pasta-do-projeto
    ```

3.  **Compile os ficheiros C:**
    O comando abaixo junta o programa principal com os módulos de cada estrutura de dados e cria um executável.
    ```bash
    gcc main.c lista.c pilha.c fila.c -o gestao_loja.exe
    ```
    *(Nota: os nomes `lista.c`, `pilha.c`, `fila.c` são exemplos da modularização sugerida).*

4.  **Execute o simulador:**
    ```bash
    ./gestao_loja.exe
    ```

---

### 📩 Contacto

Caso tenha sugestões ou dúvidas, fique à vontade para abrir uma [*issue*](https://github.com/NicolasHarnisch/Atividades-ED-UFC/issues/new) ou entrar em contato!