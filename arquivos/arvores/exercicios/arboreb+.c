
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
        return 0;
    }

    void *arvore = openTree(arquivoIndice);

    if (arvore == NULL) {
        fclose(dados);
        return 0;
    }

    Registro r;
    long offset;

    while (1) {
        offset = ftell(dados);

        if (offset == -1) {
            closeTree(arvore);
            fclose(dados);
            return 0;
        }

        if (fread(&r, sizeof(Registro), 1, dados) != 1) {
            break;
        }

        insertKey(arvore, r.chave, offset);
    }

    bool erro = ferror(dados);

    closeTree(arvore);
    fclose(dados);

    return !erro;
}
