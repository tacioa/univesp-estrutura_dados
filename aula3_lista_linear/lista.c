#include <stdbool.h>
#include <stdio.h>
#include <malloc.h>
#include <stdlib.h>

#define MAX 50

typedef int CHAVE;

typedef struct {
    CHAVE chave;
} Registro;

typedef struct {
    Registro a[MAX];
    int nroElem;
} Lista;

// * a strutura aqui precis possuir uma * depois do tipo para modificar o valor da lista recebida por parametro
// caso contrário, será feita uma cópia da lista e a função tratará a cópia desta lista
// não passando também, será alocado uma novo armazenamento na memória para o método
void inicializacao(Lista* l) {
    l->nroElem = 0;
}

int tamanho(Lista* l) {
    return l->nroElem;
}


void exibirLista(Lista* l) {
    int i;
    printf("Lista: \"");
    for (i = 0; i < l->nroElem; i++){
        printf("%i ", l->a[i].chave);
    }
    printf("\"\n");
}

int buscaSequencial(Lista* l, CHAVE c) {
    int i = 0;
    while (i < l->nroElem) {
        if( c == l->a[i].chave ) return i;
        else i++;
    }
    return -1;
}

bool inserirElementoLista(Lista* l, Registro r, int i) {
    if( l->nroElem == MAX || i < 0  || i > l->nroElem )
        return false;

    for (int j = l->nroElem; j < i; j++) {
        l->a[j] = l->a[j-1];
    }
    l->a[i] = r;
    l->nroElem++;

    return true;
}

bool excluirElementeLista(CHAVE c, Lista* l) {
    int pos, j;
    pos = buscaSequencial(l, c);
    if( j == -1 ) return false;
    for( j = pos; j< l->nroElem - 1; j++  ) {
        l->a[j] = l->a[j+1];
    }
    l->nroElem--;
    return true;
}

void reinicializacao(Lista* l) {
    l->nroElem = 0;
}

int num_randomico(){
    int min = 1;
    int max = 10000;
    return (rand() % ( max - min + 1 )) + min;
}

Registro novoRegistro() {
    Registro r;
    r.chave = num_randomico();
    return r;
}

int main() {
    Lista* lst = (Lista*) malloc(sizeof(Lista));
    inicializacao(lst);
    int seq;
    for( seq = 0; seq < 10; seq++ ) {
        inserirElementoLista(lst, novoRegistro(), seq);
    }
    printf("tamanho %i\n", lst->nroElem);
    exibirLista(lst);
    return 0;
}