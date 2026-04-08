#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Definição do struct que representa um nó da lista ligada
struct registro {
    int codigo;                 // Identificador da pessoa
    char nome[50];              // Nome da pessoa
    struct registro *proximo;  // Ponteiro para o próximo nó da lista
};

typedef struct registro celula;  // Cria um apelido (celula) para struct registro

// Função para imprimir toda a lista ligada
void imprime(celula *lista) {
    celula *pessoa;

    // Percorre a lista até encontrar NULL (fim da lista)
    for (pessoa = lista; pessoa != NULL; pessoa = pessoa->proximo)

        // Mostra o endereço de memória, código e nome
        printf("Mem Addr:{%p} : Código:%2d | Nome: %s\n",
               pessoa, pessoa->codigo, pessoa->nome);

    printf("\n");
}

// Função que procura uma pessoa pelo código
// Retorna o nome se encontrar, ou NULL se não encontrar
char *procuraCodigo(int codigo, celula *lista) {

    celula *pessoa;

    // Percorre a lista comparando os códigos
    for (pessoa = lista; pessoa != NULL; pessoa = pessoa->proximo)

        if (pessoa->codigo == codigo)
            return pessoa->nome;   // Retorna o nome quando encontra

    return NULL;   // Retorna NULL se não encontrou
}

// Insere uma nova célula depois de uma célula específica
void insere(celula *pessoa, celula *depoisDe) {

    // Novo nó aponta para o próximo do nó de referência
    pessoa->proximo = depoisDe->proximo;

    // Nó de referência passa a apontar para o novo nó
    depoisDe->proximo = pessoa;
}

// Remove o elemento que vem depois do nó recebido
void removePessoa(celula *pessoa) {

    // Verifica se é possível remover
    if (pessoa == NULL || pessoa->proximo == NULL) {
        printf("Erro: não é possível remover o próximo elemento.\n");
        return;
    }

    // Guarda o nó que será removido
    celula *lixo = pessoa->proximo;

    // "Pula" o nó removido ajustando os ponteiros
    pessoa->proximo = lixo->proximo;

    // Libera a memória do nó removido
    free(lixo);
}

int main(void) {

    // Mostra o tamanho da estrutura em bytes
    printf("sizeof (celula) = %u\n",
           (unsigned int)sizeof(celula));

    printf("Criando as pessoas ...\n");

    // Criação dinâmica dos nós da lista

    celula *pessoa1 = (celula *)malloc(sizeof(celula));
    pessoa1->codigo = 1;
    strcpy(pessoa1->nome, "Ana");
    pessoa1->proximo = NULL;

    celula *pessoa2 = (celula *)malloc(sizeof(celula));
    pessoa2->codigo = 2;
    strcpy(pessoa2->nome, "Betina");
    pessoa2->proximo = NULL;

    celula *pessoa4 = (celula *)malloc(sizeof(celula));
    pessoa4->codigo = 4;
    strcpy(pessoa4->nome, "Daniela");
    pessoa4->proximo = NULL;

    celula *pessoa5 = (celula *)malloc(sizeof(celula));
    pessoa5->codigo = 5;
    strcpy(pessoa5->nome, "Elisa");
    pessoa5->proximo = NULL;

    celula *pessoa6 = (celula *)malloc(sizeof(celula));
    pessoa6->codigo = 6;
    strcpy(pessoa6->nome, "Fernanda");
    pessoa6->proximo = NULL;

    // Ligando os nós manualmente para formar a lista ligada

    pessoa1->proximo = pessoa2;
    pessoa2->proximo = pessoa4;
    pessoa4->proximo = pessoa5;
    pessoa5->proximo = pessoa6;

    printf("Criando o nó head ...\n");

    // Criação do nó cabeça (head)
    // Ele facilita operações como remoção do primeiro elemento

    celula *head = (celula *)malloc(sizeof(celula));
    head->proximo = pessoa1;
    head->codigo = 0;

    // Imprime a lista inicial
    imprime(pessoa1);

    // Criando uma nova pessoa (Carla)

    celula *pessoa3 = (celula *)malloc(sizeof(celula));
    pessoa3->codigo = 3;
    strcpy(pessoa3->nome, "Carla");
    pessoa3->proximo = NULL;

    // Inserção após pessoa2

    printf("Inserindo a pessoa criada depois de pessoa2 ...\n");

    insere(pessoa3, pessoa2);

    // Lista após inserção

    imprime(pessoa1);

    // Busca pelo código 4

    printf("Procurando uma pessoa pelo código ...\n");

    char *nomePessoaProcurada =
        procuraCodigo(4, pessoa1);

    if (nomePessoaProcurada != NULL)
        printf("Nome da pessoa com código 4: %s\n\n",
               nomePessoaProcurada);
    else
        printf("Código não encontrado.\n");

    // Remove a pessoa depois de pessoa1 (ou seja, pessoa2)

    printf("Removendo a pessoa2 ...\n");

    removePessoa(pessoa1);

    printf("Mostrando a lista a partir de pessoa1\n");

    imprime(pessoa1);

    // Remove pessoa1 usando o head
    // Como head aponta para pessoa1,
    // removePessoa(head) remove pessoa1

    printf("Removendo a pessoa1\n");

    removePessoa(head);

    imprime(head->proximo);

    // Liberação de memória restante
    // (idealmente todos os nós deveriam ser liberados)

    //free(pessoa1);  // já removida
    //free(pessoa3);  // ainda na lista (deveria ser liberada depois)

    free(pessoa4);
    free(pessoa5);
    free(pessoa6);

    return EXIT_SUCCESS;
}
