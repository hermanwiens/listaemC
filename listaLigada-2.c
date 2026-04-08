#include <stdio.h>
#include <stdlib.h>

/*
SINTÁTICO:
struct auto-referenciada precisa usar o nome struct
porque o tipo ainda está sendo definido.
*/

typedef struct No {

    int valor;

    /*
    SEMÂNTICO:
    Guarda o endereço do próximo nó.

    ANALÍTICO:
    Isso cria o "encadeamento".
    Diferente de arrays, os elementos não precisam
    estar em memória contígua.
    */

    struct No *proximo;

} No;

int main()
{

    /*
    SEMÂNTICO:
    Criando nós dinamicamente.

    ANALÍTICO:
    Cada nó pode ficar em qualquer posição da memória.
    Isso caracteriza uma estrutura dinâmica.
    */

    No *n1 = malloc(sizeof(No));
    No *n2 = malloc(sizeof(No));
    No *n3 = malloc(sizeof(No));

    n1->valor = 10;
    n2->valor = 20;
    n3->valor = 30;

    /*
    SEMÂNTICO:
    Ligando os nós.

    ANALÍTICO:
    Aqui nasce a lista ligada.
    */

    n1->proximo = n2;
    n2->proximo = n3;

    /*
    SEMÂNTICO:
    Último nó aponta para NULL.

    ANALÍTICO:
    NULL marca o fim da lista.
    */

    n3->proximo = NULL;

    /*
    PERCURSO DA LISTA
    */

    No *atual = n1;

    /*
    ANALÍTICO:
    Listas não possuem índice.
    O acesso é sequencial O(n).
    */

    while(atual != NULL)
    {
        printf("%d\n", atual->valor);

        /*
        SEMÂNTICO:
        Avança para o próximo nó.
        */

        atual = atual->proximo;
    }

    /*
    BOA PRÁTICA:
    Liberar memória.
    */

    free(n1);
    free(n2);
    free(n3);

    return 0;

}
