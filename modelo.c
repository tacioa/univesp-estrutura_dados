#include <stdbool.h>
// memori allocation
// #include <malloc.h>
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX 50

typedef int CHAVE;

typedef struct {
    CHAVE chave;
    //outros campos necessários
} Registro;

typedef struct aux {
    Registro reg;
    // aux é uma alias, para que o compilador saiba que estou
    // apontando para o próprio elemento que não existe
    struct aux* prox;
} Elemento;

typedef Elemento* Pont;

typedef struct {
    Pont inicio;
} Lista;


void inicializarLista(Lista* l) {
    // 
}

int tamanho(Lista* l) {
    // 
}

void exibirLista(Lista* l) {
    printf("Lista: \" ");
    
    printf("\"\n");
}

Pont buscaSequencial(Lista* l, CHAVE c) {
    // 
}

Pont buscaSequencialOrd(Lista* l, CHAVE c) {
    
}

Pont buscaSequencialExc(Lista* l, CHAVE c, Pont* ant) {
  //
}

bool inserirElementoLista(Lista* l, Registro r) {
    // 
}

bool excluirElementoLista(Lista* l, CHAVE c){
    // 
}

void reinicializacao(Lista* l) {
    
}

int num_randomico(){
    int min = 1;
    int max = 10000;
    int r = rand();
    // printf("Numero randomico %i\n", rand);
    return (r % ( max - min + 1 )) + min;
}

Registro novoRegistro() {
    // 
}

int main() {
    // srand faz com que os numeros randomicos sejam aleatórios
    // caso não chamado os memsmo numeros serão sorteados
    // srand(time(NULL));
    Lista* lst = (Lista*) malloc(sizeof(Lista));
    inicializarLista(lst);
    int seq;
    int item1, item5, item10;
    for( seq = 0; seq < 10; seq++ ) {
        Registro r = novoRegistro();
        inserirElementoLista(lst, r);
        switch (seq) {
        case 0:
            item1 = r.chave;
            break;
        case 4:
            item5 = r.chave;
            break;
        case 9:
            item10 = r.chave;
            break;
        default:
            break;
        }
    }
    printf("tamanho %i\n", tamanho(lst));
    exibirLista(lst);

    if(excluirElementoLista(lst, item5)){
        printf("Item 5(%i) excluido!\n", item5);
    } else {
        printf("Não foi possível excluir o item 5(%i)\n", item5);
    }
    printf("tamanho %i\n", tamanho(lst));
    exibirLista(lst);
    return 0;
}