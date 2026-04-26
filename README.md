# Leitor e Compressor de BMP (1-bit)

Este projeto é um utilitário escrito em C para manipulação de imagens BMP monocromáticas (1-bit). Ele oferece duas funcionalidades principais: a visualização da imagem em ASCII Art no terminal e a compressão dos dados utilizando o algoritmo RLE (Run-Length Encoding).

## Funcionalidades

- **Modo Leitor (`-l`)**: Renderiza a imagem BMP no terminal usando caracteres `+` para pixels ativos e espaços para pixels vazios.
- **Modo Compressor (`-c`)**: Gera uma representação comprimida da imagem, contando sequências de bits idênticos e exportando os valores separados por vírgula.
- **Suporte a Cabeçalhos**: Lê e interpreta estruturas `BitmapFileHeader` e `BitmapInfoHeader`.
- **Manipulação de Bits em Assembly**: Utiliza instruções `bt` (Bit Test) via inline assembly (x86) para alta performance na verificação de bits individuais.

## Pré-requisitos e Compilação

Para compilar o projeto, você precisará de um compilador GCC e um ambiente que suporte sintaxe Intel (x86).

### Compilação:

No diretório do projeto, execute:

```bash
gcc main.c bmp.c -o leitorBMp
```

## Como Usar

O programa requer argumentos de linha de comando para definir o modo de operação e o arquivo de imagem.

### Modo Leitor (ASCII Art):
```bash
./leitorBMp -l imagem.bmp
```

### Modo Compressor (RLE):
```bash
./leitorBMp -c imagem.bmp
```

### Exemplo de Saída do Compressor:
`108,4,16,5,59,4,10,3...` (Cada número representa a quantidade de pixels seguidos da mesma cor).

## Estrutura do Projeto

- `main.c`: Lógica principal, tratamento de argumentos e loops de processamento.
- `bmp.c`: Implementação das funções de leitura de cabeçalho e verificação de bits.
- `bmp.h`: Definições das estruturas do formato BMP e protótipos de funções.

## ⚠️ Limitações

- Suporta apenas imagens BMP de **1-bit por pixel** (monocromáticas).
- A verificação de bits utiliza inline assembly x86, portanto, a compilação deve ser feita em sistemas compatíveis.

---
Projeto desenvolvido para estudos de manipulação de binários e arquitetura de computadores na Universidade Hacker.
