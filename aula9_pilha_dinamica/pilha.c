#include <stdbool.h>
// memori allocation
#include <malloc.h>
#include <stdio.h>
// #include <stdlib.h>
// #include <time.h>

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
    Pont topo;
} Pilha;


void inicializarLista(Pilha* p) {
    p->topo =  NULL;
}

int tamanho(Pilha* p) {
    int qtd = 0;
    Pont end = p->topo;
    while (end != NULL) {
        qtd ++;
        end = end->prox;
    }
    return qtd;
}

void exibirPilha(Pilha* p) {
    Pont end = p->topo;
    printf("Pilha: \" ");
    while (end != NULL) {
        printf("%i ", end->reg.chave);
        end = end->prox;
    }
    printf("\"\n");
}

bool estaVazia(Pilha* p) {
    return p->topo == NULL;
}

Pont buscaSequencial(Pilha* p, CHAVE c) {
    // 
}

Pont buscaSequencialOrd(Pilha* p, CHAVE c) {
    
}

Pont buscaSequencialExc(Pilha* p, CHAVE c, Pont* ant) {
  //
}

// também conhecido como push
bool inserirElementoPilha(Pilha* p, Registro r) {
    Pont novo = (Pont) malloc(sizeof(Elemento));
    novo->reg = r;

    novo->prox = p->topo;
    p->topo = novo;
    return true;
}

// conhecido como pop, pois retornar no registro excluido
bool excluirElementoLista(Pilha* p, CHAVE c, Registro* r){
    if( estaVazia(p) ) return false;

    *r = p->topo->reg;
    Pont apagar = p->topo;
    p->topo = p->topo->prox;
    free(apagar);
    return true;
}

void reinicializacao(Pilha* p) {
    Pont apagar = p->topo;
    while( apagar != NULL ) {
        p->topo = p->topo->prox;
        free(apagar);
        apagar = p->topo;
    }
}

int num_randomico(){
    // 
}

Registro novoRegistro() {
    // 
}

int main() {
    // srand faz com que os numeros randomicos sejam aleatórios
    // caso não chamado os memsmo numeros serão sorteados
    // srand(time(NULL));
    Lista* lst = (Pilha*) malloc(sizeof(Pilha));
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