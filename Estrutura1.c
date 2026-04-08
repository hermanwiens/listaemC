#include <stdio.h>
#include <locale.h>

int main()
{
    struct estudante
    {
        int     matricula;
        char    nome[80];
        float   mensalidade;
        char    dataDeNascimento[80];
    };

    struct estudante estudante1;

    // Para trabalhar com acentuação. 
    // Na verdade, ajusta os formatos para o padrão do seu computador, que deve ser do Brasil.
    // Isto  significa que você deve usar vírgula para decimais, não ponto.

    setlocale(LC_ALL, "");   
   
    /* Observe neste primeira parte que é necessário usar o símbolo & quando chamada a função fscanf()

    No fscanf, o uso do operador & depende do tipo de dado que você está lendo. Isso ocorre porque o 
    fscanf precisa de um ponteiro para armazenar o valor lido, e o operador & é usado para obter o 
    endereço de memória de uma variável.

    Quando usar & no fscanf?

    Você precisa usar & para tipos de dados simples (como int, float, etc.), porque o fscanf precisa 
    de um ponteiro para armazenar o valor lido diretamente na variável. Por exemmplo, usamos &matricula 
    passa o endereço de memória onde o valor lido será armazenado.

    Quando não usar & no fscanf?

    Você não precisa usar & para tipos de dados que já são ponteiros, como arrays de caracteres (char[]). 
    Isso ocorre porque o nome do array já é, por definição, um ponteiro para o primeiro elemento do array.

    Resumo:

    Usar &: Para tipos simples como int, float, double, etc.
    Não usar &: Para arrays de caracteres (char[]), porque o nome do array já é um ponteiro.

    Neste código:
        para estudante1.matricula (um int), você usa &:
        para estudante1.dataDeNascimento (um char[]), você não usa &:

    */

    printf("\n ********INFORMAÇÕES DE ESTUDANTE  *******");

    printf("\n Matrícula : ");
    fscanf(stdin, "%d", &estudante1.matricula); 
    while (getchar() != '\n'); // Limpa o buffer de entrada

    printf(" Nome Completo : ");
    fgets(estudante1.nome, 80, stdin); // Lê até 80 caracteres digitados (stdin - teclado)

    printf(" Valor da Mensalidade : ");
    fscanf(stdin, "%f", &estudante1.mensalidade);
    while (getchar() != '\n'); // Limpa o buffer de entrada

    printf(" Data de Nascimento : ");
    fgets(estudante1.dataDeNascimento, 10, stdin);

    printf("\n\n\n ********INFORMAÇÕES DE ESTUDANTE  *******");
    printf("\n MATRÍCULA          = %d", estudante1.matricula);
    printf("\n NOME               = %s", estudante1.nome);
    printf("\n MENSALIDADE        = %f", estudante1.mensalidade);
    printf("\n DATA DE NASCIMENTO = %s", estudante1.dataDeNascimento);

    // Outra forma de inicializar uma estrutura
    
    struct estudante estudante2 = { 2 , "Ana Beatriz Cardoso Duarte Estevão Fernandes Guimarães de Holanda", 123.45, "12/12/1212"};

    printf("\n\n\n ********INFORMAÇÕES DE ESTUDANTE  *******");
    printf("\n MATRÍCULA          = %d", estudante2.matricula);
    printf("\n NOME               = %s", estudante2.nome);
    printf("\n MENSALIDADE        = %f", estudante2.mensalidade);
    printf("\n DATA DE NASCIMENTO = %s", estudante2.dataDeNascimento);

    return 0;
}
