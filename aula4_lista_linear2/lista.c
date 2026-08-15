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
    // passa a ter uma sentinela
    Registro a[MAX+1];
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

/**
 * esta busca precisa percorrer todas a lista verificando se o indice não utltrapassou
 * a quantidade de elementos, alem de comparar a chave
 * /
int buscaSequencial(Lista* l, CHAVE c) {
    int i = 0;
    while (i < l->nroElem) {
        if( c == l->a[i].chave ) return i;
        else i++;
    }
    return -1;
}// */

/**
 * esta busca adcionar uma item no final com a chave procurada, assim ele sempre irá percorrer
 * toda a lista, porem apenas fará a comparação da chave.
 * Mas cuidado a lista deve ser criada com um item a mais para ser o sentinela, para que se houve todos os item
 * ainda sim consiga adicionar
 * /
int buscaSentinela(Lista* l, CHAVE c) {
    int i = 0;
    l->a[l->nroElem].chave = c;
    while (l->a[i].chave != c) i++;
    if( i == l->nroElem ) return -1;
    else return i;
} // */

/**
 * A busca binário, compara sempre o item do meio da lista, uma vez que lista esta ordenada
 * desta forma eliminando metade dos itens na busca
 */
int buscaBinaria(Lista* l, CHAVE c){
    int esq, dir, meio;
    esq = 0;
    dir = l->nroElem;
    while(esq <= dir) {
        meio = ((esq + dir) / 2);
        if( l->a[meio].chave == c ) return meio;
        else {
            if(l->a[meio].chave < c) esq = meio + 1;
            else dir = meio -1;
        }
    }
}

/**
 * esta nova implementação é manter todos os registros ordernados
*/
bool inserirElementoLista(Lista* l, Registro r) {
    if( l->nroElem == MAX ) return false;

    // p será a posição que será inserido, ser for o maior e tiver 7 elementos, será inserido na 7 posição
    int p = l->nroElem;
    // enquando for maior que a posição anterior desloca o anteiro para esta posição
    // abrindo a posição anterior para o novo registro quando a regra interromper, termos a posição a ser inserido
    while( p > 0 && l->a[p -1].chave > r.chave ) {
        l->a[p] = l->a[p-1];
        // como a posição anterior foi movida, deloca també a posição, para analisa o seguinte
        p--;
    }
    // neste ponto, será inserido pelo menos na posição 0
    l->a[p] = r;
    l->nroElem++;

    return true;
}

bool excluirElementeLista(CHAVE c, Lista* l) {
    int pos, j;
    // a busca sequencial é mais lenta
    // pos = buscaSequencial(l, c);
    // assim será mais rápido
    pos = buscaBinaria(l, c);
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