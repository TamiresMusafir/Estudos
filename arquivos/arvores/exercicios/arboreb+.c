
#include <stdio.h>
#include <stdbool.h>
#include <bplus.h>

typedef struct {
    long chave;
    char dados[1000];
} Registro;

int constroiIndice(char *arquivoDados, char *arquivoIndice) {
    FILE *dados = fopen(arquivoDados, "rb");

    if (dados == NULL) {
        fprintf(stderr, "Erro ao abrir arquivo de dados!\n");
        return 0;
    }

    void *arvore = openTree(arquivoIndice);

    if (arvore == NULL) {
        fprintf(stderr, "Erro ao abrir arvore B+!\n");
        fclose(dados);
        return 0;
    }

    Registro r;
    long offset = ftell(dados);

    while (fread(&r, sizeof(Registro), 1, dados) == 1) {
        insertKey(arvore, r.chave, offset);
        offset = ftell(dados);
    }

    closeTree(arvore);
    fclose(dados);

    return 1;
}
