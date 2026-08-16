#include <stdio.h>
#include <stdbool.h>

/*
Para a utilziação da Pilha: Primeiro a entrar é o ultimo a sair.
Aqui vamos cria uma pilha de registro sempre inserindo no topo e Quando vamos remor, sempre removemos a primeira de cima.
Esta implementação é estatica, onde definimos o tamanho fixo da pilha. 
*/

#define MAX 50

typedef int Chave;

typedef struct {
    Chave chave;
} Registro;


typedef struct {
    Registro a[MAX];
    int topo;
} Pilha;


void inicializarPilha(Pilha* p) {
    p->topo = -1;
}

int length(Pilha* p){
    return p->topo + 1;
}

void exibirPilha(Pilha* p) {
    printf("Pilha \" ");
    int i;
    for( i = p->topo; i >= 0; i-- ) {
        printf( "%i ", p->a[i].chave );
    }
    printf("\"\n");
}

bool inserirElementoPilha(Pilha* p, Registro r) {
    if( p->topo + 1 == MAX ) return false;
    p->topo = p->topo +1;
    p->a[p->topo] = r;
    return true;
}

bool escluirElementoPilha(Pilha* p, Registro* r) {
    if( p->topo == -1 ) return false;
    *r = p->a[p->topo];
    p->topo = p->topo - 1;
    return true;
}

void reinicializarPilha(Pilha* p) {
    p->topo = -1;
}

int main() {
    printf("não implementado!");
    return 0
}