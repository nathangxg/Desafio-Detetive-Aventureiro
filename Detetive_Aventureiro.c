#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Estrutura que representa uma sala da mansão
typedef struct Sala {
    char nome[50];           // Nome da sala
    char pista[100];         // Pista associada ao cômodo
    struct Sala* esquerda;   // Caminho à esquerda
    struct Sala* direita;    // Caminho à direita
} Sala;

// Estrutura que representa um nó da árvore de pistas (BST)
typedef struct PistaNode {
    char pista[100];
    struct PistaNode* esquerda;
    struct PistaNode* direita;
} PistaNode;

// Função que cria dinamicamente uma sala com nome e pista
Sala* criarSala(const char* nome, const char* pista) {
    Sala* nova = (Sala*) malloc(sizeof(Sala));
    if (nova == NULL) {
        printf("Erro ao alocar memória!\n");
        exit(1);
    }
    strcpy(nova->nome, nome);
    strcpy(nova->pista, pista);
    nova->esquerda = NULL;
    nova->direita = NULL;
    return nova;
}

// Função que insere uma pista na árvore BST
PistaNode* inserirPista(PistaNode* raiz, const char* pista) {
    if (raiz == NULL) {
        PistaNode* novo = (PistaNode*) malloc(sizeof(PistaNode));
        strcpy(novo->pista, pista);
        novo->esquerda = NULL;
        novo->direita = NULL;
        return novo;
    }
    if (strcmp(pista, raiz->pista) < 0) {
        raiz->esquerda = inserirPista(raiz->esquerda, pista);
    } else if (strcmp(pista, raiz->pista) > 0) {
        raiz->direita = inserirPista(raiz->direita, pista);
    }
    return raiz;
}

// Função que exibe as pistas em ordem alfabética (in-order traversal)
void exibirPistas(PistaNode* raiz) {
    if (raiz != NULL) {
        exibirPistas(raiz->esquerda);
        printf("- %s\n", raiz->pista);
        exibirPistas(raiz->direita);
    }
}

// Função que permite explorar a mansão e coletar pistas
void explorarSalasComPistas(Sala* atual, PistaNode** arvorePistas) {
    char escolha;

    while (atual != NULL) {
        printf("\nVocê está na sala: %s\n", atual->nome);

        // Coleta automática da pista
        if (strlen(atual->pista) > 0) {
            printf("Pista encontrada: %s\n", atual->pista);
            *arvorePistas = inserirPista(*arvorePistas, atual->pista);
        } else {
            printf("Nenhuma pista encontrada aqui.\n");
        }

        // Opções de navegação
        printf("Escolha o caminho:\n");
        if (atual->esquerda != NULL) printf("e - Ir para %s\n", atual->esquerda->nome);
        if (atual->direita != NULL) printf("d - Ir para %s\n", atual->direita->nome);
        printf("s - Sair da exploração\n");
        printf("Opção: ");
        scanf(" %c", &escolha);

        if (escolha == 'e' && atual->esquerda != NULL) {
            atual = atual->esquerda;
        } else if (escolha == 'd' && atual->direita != NULL) {
            atual = atual->direita;
        } else if (escolha == 's') {
            printf("\nVocê decidiu encerrar a exploração.\n");
            break;
        } else {
            printf("Opção inválida! Tente novamente.\n");
        }
    }
}

int main() {
    // Montagem manual da árvore binária (mapa da mansão)
    Sala* hall = criarSala("Hall de Entrada", "Pegadas misteriosas no tapete");
    Sala* salaEstar = criarSala("Sala de Estar", "Um livro aberto com anotações estranhas");
    Sala* cozinha = criarSala("Cozinha", "Uma faca suja de sangue");
    Sala* biblioteca = criarSala("Biblioteca", "Carta antiga escondida entre livros");
    Sala* jardim = criarSala("Jardim", "Pegadas levando até o portão");
    Sala* quarto = criarSala("Quarto", "Diário com páginas rasgadas");
    Sala* porao = criarSala("Porão", "Cofre aberto e vazio");

    // Estrutura da mansão (árvore binária)
    hall->esquerda = salaEstar;
    hall->direita = cozinha;

    salaEstar->esquerda = biblioteca;
    salaEstar->direita = jardim;

    cozinha->esquerda = quarto;
    cozinha->direita = porao;

    // Árvore de pistas inicialmente vazia
    PistaNode* arvorePistas = NULL;

    // Início da exploração
    printf("Bem-vindo ao Detective Quest!\n");
    explorarSalasComPistas(hall, &arvorePistas);

    // Exibe todas as pistas coletadas
    printf("\n--- Pistas coletadas ---\n");
    if (arvorePistas == NULL) {
        printf("Nenhuma pista foi coletada.\n");
    } else {
        exibirPistas(arvorePistas);
    }

    // Liberação da memória das salas
    free(hall);
    free(salaEstar);
    free(cozinha);
    free(biblioteca);
    free(jardim);
    free(quarto);
    free(porao);

    return 0;