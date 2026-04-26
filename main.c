#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "bmp.h"

BFHeader bf;
unsigned char **repBMP;

void print_help(char *prog_name) {
    printf("Uso: %s [-l|-c] [arquivo.bmp]\n", prog_name);
    printf("  -l : Modo Leitor (ASCII Art)\n");
    printf("  -c : Modo Compressor (RLE)\n");
}

int main(int argc, char *argv[]){
    FILE *fp;
    char *arg_modo;
    char *arg_arquivo;

    if (argc < 2) {
        print_help(argv[0]);
        return 1;
    }

    arg_modo = argv[1];
    arg_arquivo = (argc >= 3) ? argv[2] : "/home/c4o5/Desktop/cursos/universidadeHacker/essa.bmp";

    // Declarações compartilhadas
    int larguraTotal = 0;
    int byPorLinha;
    int y, x, cont;
    unsigned char byteAtual = 0;
    int quantBits = 0;
    int quantBitsSeguidos = 0;
    unsigned char bitAtual = 1;
    unsigned char temp = 0;

    fp = fopen(arg_arquivo, "rb");
    if (!fp){
        printf("Erro ao abrir a imagem: %s\n", arg_arquivo);
        return 1;
    }

    fillHeader(&bf, fp);

    if(bf.BIHeader.bitsPorPixel != 1){
        printf("So funciono com imagens monocromaticas (1-bit).\n");
        fclose(fp);
        return 1;
    }

    larguraTotal = bf.BIHeader.bitsPorPixel * bf.BIHeader.larguraImagem;
    byPorLinha = ceiling(larguraTotal, 32) * 4;

    if (strcmp(arg_modo, "-l") == 0) {
        // --- MODO LEITOR ---
        repBMP = (unsigned char **)malloc(bf.BIHeader.alturaImagem * sizeof(unsigned char *));
        fseek(fp, bf.pixelDataOffset, SEEK_SET);

        for(y = 0; y < (int)bf.BIHeader.alturaImagem; y++){
            repBMP[y] = (unsigned char *)malloc(larguraTotal * sizeof(char) + 1);
            memset(repBMP[y],'\0', (sizeof(char) * larguraTotal + 1));
            quantBits = 0;

            for(x = 0; x < byPorLinha; x++){
                fread(&byteAtual, 1, 1, fp);
                for(cont = 7; cont >= 0; cont--){
                    if(quantBits < larguraTotal){
                        if(checkBit(&byteAtual, cont)==1) repBMP[y][quantBits] = '+';
                        else repBMP[y][quantBits] = ' ';
                    }
                    quantBits++;
                }
            }
        }

        // BMP é armazenado de baixo para cima, então imprimimos em ordem reversa para o topo ficar no topo
        for(y = (int)bf.BIHeader.alturaImagem - 1; y >= 0; y--){
            printf("%s\n", repBMP[y]);
        }

        // Limpeza do Reader
        for(y = 0; y < (int)bf.BIHeader.alturaImagem; y++) free(repBMP[y]);
        free(repBMP);

    } else if (strcmp(arg_modo, "-c") == 0) {
        // --- MODO COMPRESSOR ---
        fseek(fp, bf.pixelDataOffset, SEEK_SET);

        for(y = 0; y < (int)bf.BIHeader.alturaImagem; y++){
            quantBits = 0;
            quantBitsSeguidos = 0;
            bitAtual = 1; // Assume branco no início da linha (opcional)

            for(x = 0; x < byPorLinha; x++){
                fread(&byteAtual, 1, 1, fp);
                for(cont = 7; cont >= 0; cont--){
                    if(quantBits < larguraTotal){
                        temp = checkBit(&byteAtual, cont);
                        if(temp == bitAtual){
                            quantBitsSeguidos++;
                        } else {
                            if (quantBitsSeguidos > 0) printf("%d,", quantBitsSeguidos);
                            quantBitsSeguidos = 1;
                            bitAtual = temp;
                        }
                    }
                    quantBits++;
                }
            }
            if (quantBitsSeguidos > 0) printf("%d,", quantBitsSeguidos);
            //printf("\n");
        }
    } else {
        printf("Modo invalido: %s\n", arg_modo);
        print_help(argv[0]);
    }

    fclose(fp);
    return 0;
}
