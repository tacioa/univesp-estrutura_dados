#include <stdio.h>

int funcaoQuadradoCubo( int x, int* cubo){
    int q = x*x;
    *cubo = q*x;
    return q;
}

int main() {
    int a = 30;
    int cubo;
    int quadrado = funcaoQuadradoCubo(a, &cubo);

    printf( "a: %i; a*a: %i; a*a*a: %i\n", a, quadrado, cubo );
}