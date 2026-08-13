#include <stdio.h>
#include <locale.h>
#include <windows.h>
#include <malloc.h>

#define alturaMaxima 225
typedef struct {
    int peso; // peso em quilogramas
    int altura; // altura em centimetros
    char nome[100]; // nome da pessoa com até 100 caracteres
} PesoAltura;

int main() {
    // Define o valor das páginas de código UTF8 e default do Windows
    UINT CPAGE_UTF8 = 65001;
    UINT CPAGE_DEFAULT = GetConsoleOutputCP();
    // setlocale(LC_ALL, "Portuguese");


    // Define codificação como sendo UTF-8
    SetConsoleOutputCP(CPAGE_UTF8);

    //setlocale (LC_ALL, "Portuguese");

    PesoAltura* pessoa1 = (PesoAltura*) malloc(sizeof(PesoAltura));
    pessoa1->peso = 117;
    pessoa1->altura = 187;
    strcpy(pessoa1->nome, "Tacio Guilherme de Araújo");

    char myText[] = "Hello";

    printf("%s tem %i cm com %i kg\n", pessoa1->nome, pessoa1->altura, pessoa1->peso);

    if( pessoa1->altura >= alturaMaxima ) printf("Altura acima da permitida!\n");
    else printf("Altura abaixo da Maxima!\n");

    return 0;

    // Retorna codificação padrão do Windows
    SetConsoleOutputCP(CPAGE_DEFAULT);
}

