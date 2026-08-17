#include <stdbool.h>
// memori allocation
#include <malloc.h>
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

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
    struct aux* anterior;
} Elemento;

typedef Elemento* Pont;

typedef struct {
    Pont cabeca;
} Deque;


void inicializarLista(Deque* l) {
    l->cabeca = (Pont) malloc(sizeof(Pont));
    l->cabeca->prox = l->cabeca;
    l->cabeca->anterior = l->cabeca;
}

int tamanho(Deque* d) {
    int qtd = 0 ;
    Pont pos = d->cabeca->prox;
    while ( pos != d->cabeca ) {
        qtd ++;
        pos = pos->prox;
    }
    return qtd;
}

void exibirDequeFim(Deque* d) {
    Pont pos = d->cabeca->anterior;
    if( pos == d->cabeca ){
        printf("Deque vazia");
        return;
    }
    printf("Deque partindo do fim: \" ");
    while ( pos != d->cabeca ) {
        printf( "%i ", pos->reg.chave );
        pos = pos->anterior;
    }
    printf("\"\n");
}

void exibirDequeInicio(Deque* d) {
    Pont pos = d->cabeca->prox;
    if( pos == d->cabeca ){
        printf("Deque vazia");
        return;
    }
    printf("Deque partindo do inicio: \" ");
    while ( pos != d->cabeca ) {
        printf( "%i ", pos->reg.chave );
        pos = pos->prox;
    }
    printf("\"\n");
}

Pont buscaSequencial(Deque* l, CHAVE c) {
    // 
}

Pont buscaSequencialOrd(Deque* l, CHAVE c) {
    
}

Pont buscaSequencialExc(Deque* l, CHAVE c, Pont* ant) {
  //
}

bool inserirDequeFim(Deque* d, Registro r) {
    Pont novo = (Pont) malloc(sizeof(Elemento));
    novo->reg = r;

    novo->prox = d->cabeca;
    novo->anterior = d->cabeca->anterior;
    d->cabeca->anterior = novo;
    novo->anterior->prox = novo;

    return true;
}

bool inserirDequeInicio(Deque* d, Registro r) {
    Pont novo = (Pont) malloc(sizeof(Elemento));
    novo->reg = r;

    novo->prox = d->cabeca->prox;
    novo->anterior = d->cabeca;
    d->cabeca->prox = novo;
    novo->prox->anterior = novo;

    return true;
}

bool excluirDequeInicio(Deque* d, CHAVE c, Registro* r){
    if( d->cabeca->prox == d->cabeca ) return false;

    // d->cabeca->prox é o elemento a ser excluido
    // d->cabeca->prox tem que apontar para o proximo do execluido que é d->cabeca->prox->prox
    // e o prod

    Pont excluir = d->cabeca->prox;
    *r = excluir->reg;
    d->cabeca->prox = excluir->prox;
    excluir->anterior = d->cabeca;

    free(excluir);
    return true;
}

bool excluirDequeFim(Deque* d, CHAVE c, Registro* r){
    if( d->cabeca->anterior == d->cabeca ) return false;

    // d->cabeca->prox é o elemento a ser excluido
    // d->cabeca->prox tem que apontar para o proximo do execluido que é d->cabeca->prox->prox
    // e o prod

    Pont excluir = d->cabeca->anterior;
    *r = excluir->reg;
    d->cabeca->anterior = excluir->anterior;
    excluir->prox = d->cabeca;

    free(excluir);
    return true;
}

void reinicializacao(Deque* d) {
    if( d->cabeca->prox == d->cabeca ) return;
    Pont end = d->cabeca->prox;

    while (end != d->cabeca) {
        Pont apagar = end;
        end = end->prox;
        free(apagar);
    }

    d->cabeca->prox = d->cabeca->anterior = d->cabeca;    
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
    Deque* lst = (Deque*) malloc(sizeof(Deque));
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