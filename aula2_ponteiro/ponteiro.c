#include <stdio.h>

int main() {
    // variável
    int x = 25;
    int* y = &x;

    *y = 30;
    printf("O valor de x é: %i e y é: %i", x, y);
    return 0;
}