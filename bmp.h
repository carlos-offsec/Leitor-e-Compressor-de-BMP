#pragma once
#include <stdio.h>

struct BitmapInfoHeader{
    unsigned int headerSize; //Precisa ser 40 ou x28  ||  Offset x0E
    unsigned int larguraImagem; //Offset x12
    unsigned int alturaImagem; //Offset x16
    unsigned short planosDeCores; //Offset x1A -> Precisa ser 1
    short bitsPorPixel; //"Color Depth" -> Valores tipicos 1,4,8,16,24,32 || Offset x1C
                                                    /*
                                                    1 = paleta monocromática. NumColors = 1  <---
                                                    4 = paletizado de 4 bits. NumColors = 16
                                                    8 = paletizado de 8 bits. NumCores = 256
                                                    16 = RGB de 16 bits. NumCores = 65536
                                                    24 = RGB de 24 bits. NumColors = 16M
                                                    */
    unsigned int compressao; // Compressao usada || Offset x1E
                                /*
                                Tipo de compressão
                                0 = BI_RGB não compressão
                                1 = BI_RLE8 8 bits Codificação RLE
                                2 = BI_RLE4 4 bits Codificação RLE
                                */
    unsigned int tamanhoCruDaImagem; //Pode ser 0 || Offset x22
    unsigned int resolucaoHorizontal; //Pixel por metro || Offset x26
    unsigned int resolucaoVertical; // Pixerl por metro || Offset x2A
    unsigned int paletaDeCores; //Numero de cores na paleta --> a maioria coloca 0 || Offset x2E
    unsigned int coresImportantes; //Geralmente ignorada --> 0 por padrao || Offset x32
};

struct BitmapFileHeader{
    unsigned char assinatura[2]; // Offset x00
    unsigned int tamanhaDaimagem; // Offset x02
    short reservado1; //Offset x06
    short reservado2; //Offset x08
    unsigned int pixelDataOffset; //Offset x0A
    struct BitmapInfoHeader BIHeader;
};

typedef struct BitmapFileHeader BFHeader;
typedef struct BitmapInfoHeader BIHeader;

void fillHeader(BFHeader *bf, FILE *fp);

int ceiling(int x, int y);

int checkBit(unsigned char *ch, int posicao);
