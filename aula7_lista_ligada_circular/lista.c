#include <stdbool.h>
#include <malloc.h>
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
    Pont cabeca;
} Lista;


void inicializarLista(Lista* l) {
    l->cabeca = (Pont) malloc(sizeof(Elemento));
    l->cabeca->prox = l->cabeca;
}

int tamanho(Lista* l) {
    Pont end = l->cabeca->prox;
    int tam = 0;
    while (end != l->cabeca) {
        tam++;
        end = end->prox;
    }
    return tam;
}

void exibirLista(Lista* l) {
    Pont end = l->cabeca->prox;
    printf("Lista: \" ");
    while (end != l->cabeca) {
        printf("%i ", end->reg.chave);
        end = end->prox;
    }
    
    printf("\"\n");
}

/**
 * apesar de estar ordenada, a sequencia é definida pela conexão entre as lista
 * logo precisa ser uma busca sequencial.
 */
Pont buscaSequencial(Lista* l, CHAVE c) {
    Pont end = l->cabeca->prox;
    l->cabeca->reg.chave = c;
    while (end->reg.chave < c ) end = end->prox;
    if(end != l->cabeca && end->reg.chave == c) return end;
    return NULL;
}

/**
 * apesar de estar ordenada, a sequencia é definida pela conexão entre as lista
 * logo precisa ser uma busca sequencial
 */
Pont buscaSequencialExc(Lista* l, CHAVE c, Pont* ant) {
    *ant = l->cabeca;
    Pont atual = l->cabeca->prox;
    l->cabeca->reg.chave = c;
    while (atual->reg.chave < c) {
        *ant = atual;
        atual = atual->prox;
    }
    if(atual != l->cabeca && atual->reg.chave == c) return atual;
    return NULL;
}

/**
 * Insere os elementos na lista de forma ordenada
 */
bool inserirElementoLista(Lista* l, Registro r) {
    Pont ant, i;
    i = buscaSequencialExc(l, r.chave, &ant);

    // não pode adicionar elemento repetido
    if ( i != NULL) return false;
    
    i = (Pont) malloc(sizeof(Elemento));
    i->reg = r;

    i->prox = (Pont) ant->prox;
    ant->prox = i;
    return true;
}

bool excluirElementoLista(Lista* l, CHAVE c){
    Pont ant, i;
    i = buscaSequencialExc(l, c, &ant);
    // não foi encontrado o item ou a chave é diferente
    if( i == NULL ) return false;

    ant->prox = i->prox;
    free(i);
    return true;
}

void reinicializacao(Lista* l) {
    Pont atual = l->cabeca->prox;
    while (atual != l->cabeca) {
        Pont apagar = atual;
        atual = atual->prox;
        free(apagar);
    }
    l->cabeca->prox = l->cabeca;
}


int num_randomico(){
    int min = 1;
    int max = 10000;
    int r = rand();
    // printf("Numero randomico %i\n", rand);
    return (r % ( max - min + 1 )) + min;
}

Registro novoRegistro() {
    Registro r;
    r.chave = num_randomico();
    return r;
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