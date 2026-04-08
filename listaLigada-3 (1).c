#include <stdio.h>
#include <stdlib.h>

typedef struct No{

    int valor;

    struct No *proximo;

}No;

/*
FUNÇÃO DE INSERÇÃO NO INÍCIO

ANALÍTICO:
Operação O(1).
Grande vantagem de listas.
*/

No* inserirInicio(No *lista, int valor)
{

    No *novo = malloc(sizeof(No));

    novo->valor = valor;

    /*
    SEMÂNTICO:
    Novo aponta para antigo início.
    */

    novo->proximo = lista;

    /*
    ANALÍTICO:
    O início da lista muda.
    Por isso retornamos novo.
    */

    return novo;

}

/*
INSERÇÃO NO FINAL
*/

No* inserirFim(No *lista, int valor)
{

    No *novo = malloc(sizeof(No));

    novo->valor = valor;
    novo->proximo = NULL;

    if(lista == NULL)
        return novo;

    No *atual = lista;

    /*
    ANALÍTICO:
    Precisamos caminhar até o final.
    Custo O(n).
    */

    while(atual->proximo != NULL)
        atual = atual->proximo;

    atual->proximo = novo;

    return lista;

}

/*
IMPRESSÃO DA LISTA
*/

void imprimir(No *lista)
{

    No *atual = lista;

    while(atual != NULL)
    {

        printf("%d\n", atual->valor);

        atual = atual->proximo;

    }

}

int main()
{

    No *lista = NULL;

    /*
    ANALÍTICO:
    Lista começa vazia.
    */

    lista = inserirInicio(lista,10);
    lista = inserirInicio(lista,5);

    lista = inserirFim(lista,20);
    lista = inserirFim(lista,30);

    imprimir(lista);

    return 0;

}
