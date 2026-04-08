#include <stdio.h>
#include <stdlib.h>
#include <string.h>

/*
========================================================
ESTRUTURA DO NÓ DA LISTA
========================================================

SINTÁTICO:
typedef evita precisar escrever "struct Estudante".

SEMÂNTICO:
Cada estudante é também um nó da lista.

ANALÍTICO:
Isso mostra como estruturas de dados modelam
objetos do mundo real.
*/

typedef struct Estudante {

  int matricula;
  char nome[60];
  char curso[40];

  /*
  Ponteiro estrutural da lista.

  ANALÍTICO:
  	Sem este ponteiro seria apenas um registro.
  	Com ele vira uma estrutura dinâmica.
  */

  struct Estudante *proximo;

} Estudante;

/*
========================================================
FUNÇÃO UTILITÁRIA DE LEITURA DE STRING
========================================================

Esta função resolve problemas clássicos do scanf.

PROBLEMAS DO scanf("%s"):

1 Para no primeiro espaço
2 Pode causar overflow
3 Mistura mal com outros scanf

Exemplo:

Nome digitado:

João da Silva

scanf("%s") lê apenas:

João

Por isso usamos fgets.
*/

void lerString(char *destino, int tamanho) {

  /*
  fgets lê até ENTER ou limite.
  */

  fgets(destino, tamanho, stdin);

  /*
  PROBLEMA:

  fgets guarda o ENTER.

  Exemplo:

  João↵

  Memória:

  J o ã o \n \0

  Precisamos remover o \n.
  */

  destino[strcspn(destino, "\n")] = '\0';

  /*
  EXPLICAÇÃO:

  strcspn acha posição do \n.

  Depois substituímos por \0.

  Isso limpa a string.
  */
}

/*
========================================================
CADASTRO
========================================================

ANALÍTICO:
Inserção no início = O(1)
Inserção no fim = O(n)
Escolhemos eficiência.
*/

Estudante *cadastrar(Estudante *lista) {

  Estudante *novo = malloc(sizeof(Estudante));

  if (novo == NULL) {
    printf("Erro de memoria\n");
    return lista;
  }

  printf("Matricula: ");
  scanf("%d", &novo->matricula);

  /*
  ERRO CLÁSSICO:

  scanf deixa ENTER no buffer.
  Se não limpar, fgets quebra.
  */

  getchar();

  printf("Nome completo: ");
  lerString(novo->nome, 60);

  printf("Curso: ");
  lerString(novo->curso, 40);

  /*
  INSERÇÃO NO INÍCIO
  */

  novo->proximo = lista;
  return novo;
}

/*
========================================================
LISTAGEM
========================================================

Traversal clássico.

ANALÍTICO:
Listas não possuem índice.
Acesso é sequencial.
*/

void listar(Estudante *lista) {

  Estudante *atual = lista;

  if (atual == NULL) {
    printf("\nLista vazia\n");
    return;
  }

  while (atual != NULL) {

    printf("\nMatricula: %d", atual->matricula);
    printf("\nNome     : %s", atual->nome);
    printf("\nCurso    : %s\n", atual->curso);

    atual = atual->proximo;
  }
}

/*
========================================================
BUSCA
========================================================

ANALÍTICO:
	Busca em lista:
	Melhor caso O(1)
	Pior caso O(n)
*/

Estudante *buscar(Estudante *lista, int matricula) {

  Estudante *atual = lista;

  while (atual != NULL) {

    if (atual->matricula == matricula)
      return atual;

    atual = atual->proximo;
  }

  return NULL;
}

/*
========================================================
REMOÇÃO
========================================================

Operação mais importante para entender listas.

CASOS:

1 lista vazia
2 remover primeiro
3 remover meio
4 remover último
5 não encontrado

IDEIA CENTRAL:

Antes:
A → B → C → D
Remover C:
A → B → D

Como?
B->proximo = C->proximo
*/

Estudante *remover(Estudante *lista, int matricula) {

  Estudante *atual = lista;
  Estudante *anterior = NULL;

  /*
     anterior começa NULL porque
     primeiro nó não tem anterior.
  */

  while (atual != NULL) {

    if (atual->matricula == matricula) {

      /*
         REMOÇÃO DO PRIMEIRO
      */

      if (anterior == NULL) {

        lista = atual->proximo;

      } else {

        /*
           REMOÇÃO MEIO/FIM
           Reconecta estrutura.
        */

        anterior->proximo = atual->proximo;
      }

      /*
      IMPORTANTE:

      liberar memória.
      */

      free(atual);

      printf("Removido com sucesso\n");

      return lista;
    }

    /*
        AVANÇO CONTROLADO
        ERRO COMUM: avançar atual antes de salvar anterior.
    */

    anterior = atual;
    atual = atual->proximo;
  }

  printf("Matricula nao encontrada\n");

  return lista;
}

/*
========================================================
LIBERAÇÃO TOTAL
========================================================

BOA PRÁTICA: Sempre liberar memória dinâmica.

*/

void liberarLista(Estudante *lista) {

  Estudante *atual = lista;

  while (atual != NULL) {
    Estudante *temp = atual;
    atual = atual->proximo;
    free(temp);
  }
}

/*
========================================================
PROGRAMA PRINCIPAL
========================================================
*/

int main() {

  Estudante *lista = NULL;

  int op;

  do {

    printf("\nSISTEMA DE GESTAO ACADEMICA\n");
    printf("=================================\n");
    printf("Manutenção de Dados de Estudantes\n");
    printf("---------------------------------\n");
    printf(" 1.Cadastrar\n");
    printf(" 2.Listar\n");
    printf(" 3.Buscar\n");
    printf(" 4.Remover\n");
    printf(" 0.Sair\n");
    printf("OPCAO > ");

    scanf("%d", &op);

    if (op == 1)
      lista = cadastrar(lista);

    if (op == 2)
      listar(lista);

    if (op == 3) {

      int m;

      printf("Matricula: ");

      if (scanf("%d", &m) != 1) {
        printf("Entrada inválida\n");
        while(getchar()!='\n');
	//return lista;
      }

      Estudante *e = buscar(lista, m);

      if (e != NULL) {

        printf("\nEncontrado:");
        printf("\nNome : %s", e->nome);
        printf("\nCurso: %s\n", e->curso);

      } else
        printf("\nNao encontrado\n");
    }

    if (op == 4) {

      int m;

      printf("Matricula para remover: ");

      if (scanf("%d", &m) != 1) {
        printf("Entrada inválida\n");
        while(getchar()!='\n');
	//return lista;
      }

      lista = remover(lista, m);
    }

  } while (op != 0);

  /*
  IMPORTANTÍSSIMO:

  Evitar memory leak.
  */

  liberarLista(lista);

  return 0;
}
