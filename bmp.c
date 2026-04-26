#include "bmp.h"

int ceiling(int x, int y){
    /*
    if(x%y > 0){
        return((x/y + 1));
    }
    return (x/y);
    */
    return (x % y ? x / y + 1 : x / y);
}

void fillHeader(BFHeader *bf, FILE *fp) {
	//BitmapFileHeader
	fread(&bf->assinatura, 2, 1, fp);
	fread(&bf->tamanhaDaimagem, 4, 1, fp);
	fread(&bf->reservado1, 2, 1, fp);
	fread(&bf->reservado2, 2, 1, fp);
	fread(&bf->pixelDataOffset, 4, 1, fp);

	//BitmapInfoHeader
	fread(&bf->BIHeader.headerSize, 4, 1, fp);
	fread(&bf->BIHeader.larguraImagem, 4, 1, fp);
	fread(&bf->BIHeader.alturaImagem, 4, 1, fp);
	fread(&bf->BIHeader.planosDeCores, 2, 1, fp);
	fread(&bf->BIHeader.bitsPorPixel, 2, 1, fp);
	fread(&bf->BIHeader.compressao, 4, 1, fp);
	fread(&bf->BIHeader.tamanhoCruDaImagem, 4, 1, fp);
	fread(&bf->BIHeader.resolucaoHorizontal, 4, 1, fp);
	fread(&bf->BIHeader.resolucaoVertical, 4, 1, fp);
	fread(&bf->BIHeader.paletaDeCores, 4, 1, fp);
	fread(&bf->BIHeader.coresImportantes, 4, 1, fp);

}

int checkBit(unsigned char *ch, int posicao){
    int resultado;
    asm(
        ".intel_syntax noprefix\n\t"
        "mov ebx, %2\n\t"        // %2 refere-se ao argumento 'posicao'
        "movzx eax, byte ptr [%1]\n\t"      // %1 refere-se ao ponteiro 'ch', read only one byte
        "bt eax, ebx\n\t"        // Testa o bit
        "setc al\n\t"            // Se o bit era 1, seta AL para 1
        "movzx eax, al\n\t"      // Limpa o resto de EAX
        "mov %0, eax\n\t"        // %0 refere-se à variável 'resultado'
        ".att_syntax prefix"
        : "=r" (resultado)       // Saída
        : "r" (ch), "r" (posicao)// Entradas
        : "eax", "ebx", "cc"     // Registradores que usamos
    );
    return resultado;
}


