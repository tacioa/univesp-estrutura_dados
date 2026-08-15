#include <stdbool.h>
#include <malloc.h>
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX 50
#define INVALIDO -1

typedef int CHAVE;

typedef struct
{
    CHAVE chave;
    //outros campos necessários
} Registro;

typedef struct
{
    Registro reg;
    int prox;
} Elemento;

typedef struct
{
    Elemento a[MAX];
    int inicio;
    int dispo;
} Lista;


void inicializarLista(Lista* l) {
    int i;
    for (i = 0; i < MAX; i++)
    {
        l->a[i].prox = i + 1;
    }
    l->inicio = INVALIDO;
    // aqui não existe próximo
    l->a[MAX].prox = INVALIDO;
    l->dispo = 0;
}

int tamanho(Lista* l) {
    int i = l->inicio;
    int tam = 0;
    while (i != INVALIDO)
    {
        tam++;
        i=l->a[i].prox;
    }
    return tam;
}

void exibirLista(Lista* l) {
    int i = l->inicio;
    printf("Lista: \" ");
    while (i != INVALIDO)
    {
        printf("%i ", l->a[i].reg.chave);
        i = l->a[i].prox;
    }
    
    printf("\"\n");
}

/**
 * apesar de estar ordenada, a sequencia é definida pela conexão entre as lista
 * logo precisa ser uma busca sequencial
 */
int buscaSequencialOrd(Lista* l, CHAVE c) {
    int i = l->inicio;
    while (i != INVALIDO && l->a[i].reg.chave < c)
        i= l->a[i].prox;
    if(i != INVALIDO && l->a[i].reg.chave == c)
        return i;
    else return INVALIDO;
    
}

// obterm o próximo item vazio para a inserção
// é um método auxiliar
int obterNo(Lista* l){
    int resultado = l->dispo;
    if( l->dispo != INVALIDO ) 
        l->dispo = l->a[l->dispo].prox;
    return resultado;
}

/**
 * Insere os elementos na lista de forma ordenada
 */
bool inserirElementoLista(Lista* l, Registro r) {
    if( l->dispo == INVALIDO ) return false;

    int ant = INVALIDO;
    int i = l->inicio;
    CHAVE c = r.chave;
    while ( (i != INVALIDO) && (l->a[i].reg.chave < c) ) {
        ant = i ;
        i = l->a[i].prox;
    }
    // não permite mesma chave
    if( i!= INVALIDO && l->a[i].reg.chave == c ) return false;

    // este é o espaço vazio então o novo registro será inserido aqui
    // se não houver espaço, a primeira linha já irá bloquear
    i = obterNo(l);
    l->a[i].reg = r;

    // o registro foi inserido, então precisamos defini o proximo e o anterior
    // dos registros já existentes na lista e este novo item

    // será o primeiro item
    if (ant == INVALIDO){
        l->a[i].prox = l->inicio;
        l->inicio = i;
    } else {
        l->a[i].prox =  l->a[ant].prox;
        l->a[ant].prox = i;
    }
    
     return true;
}

void devolverNo(Lista* l, int disponivel){
    l->a[disponivel].prox = l->dispo;
    l->dispo = disponivel;
}

bool excluirElementoLista(Lista* l, CHAVE c){
    int ant = INVALIDO;
    int i = l->inicio;
    while ( (i != INVALIDO) && (l->a[i]).reg.chave < c ) {
        ant = i ;
        i = l->a[i].prox;
    }

    // não foi encontrado o item ou a chave é diferente
    if( i == INVALIDO || l->a[i].reg.chave != c ) return false;
    
    // é o primeiro item
    if( ant == INVALIDO ) l->inicio = l->a[i].prox;
    // é o umtimo registro
    else l->a[ant].prox = l->a[i].prox;
    
    devolverNo(l, i);
    return true;
}

void reinicializacao(Lista* l) {
    inicializarLista(l);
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