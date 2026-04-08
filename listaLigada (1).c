#include <stdio.h>
#include <stdlib.h>

// Definição do nó da lista ligada
struct node {

    int valor;              // Dado armazenado no nó

    struct node *proximo;  // Ponteiro para o próximo nó

};

typedef struct node no_teste;


// Função que percorre e imprime a lista
void mostraLista(no_teste *inicio)
{
    // Ponteiro auxiliar usado para percorrer a lista
    no_teste *tempNode = inicio;

    // Verifica se a lista está vazia
    if(tempNode == NULL){

        printf("Lista vazia\n");
        return;
    }

    // Percorre até o final da lista
    // O fim de uma lista ligada é indicado por NULL

    while (tempNode != NULL)
    {
        // Imprime o valor do nó atual
        printf("%d", tempNode->valor);

        // Só imprime a seta se existir próximo
        if(tempNode->proximo != NULL)

            printf(" -> ");

        // Avança para o próximo nó
        // Este é o passo fundamental da travessia
        tempNode = tempNode->proximo;
    }

    printf("\n"); 
}



int main() {
    
    // Criação dos nós (alocados estaticamente na stack)
    no_teste no1, no2, no3, no4, no5;

    // Ponteiro para o início da lista
    no_teste *head;


    // Inicialização dos dados

    no1.valor = 12;
    no2.valor = 10;
    no3.valor = 8;
    no4.valor = 35;
    no5.valor = 98;


    // Montagem da lista ligada
    // Estrutura final será:

    // 12 → 35 → 8 → 98 → 10 → NULL

    no1.proximo = &no4;

    no2.proximo = NULL;   // último elemento sempre aponta para NULL

    no3.proximo = &no5;

    no4.proximo = &no3;

    no5.proximo = &no2;


    // HEAD aponta para o primeiro elemento

    head = &no1;


    // Impressão da lista

    mostraLista(head);

    return 0;
}

