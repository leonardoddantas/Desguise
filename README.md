# Biblioteca de Esteganografia em C

Biblioteca desenvolvida em linguagem C para realizar operações de esteganografia em imagens digitais, permitindo esconder e recuperar mensagens de texto utilizando a técnica **LSB (Least Significant Bit)**.

## 1. Sobre o projeto

A esteganografia é uma técnica utilizada para ocultar informações dentro de outros arquivos, de modo que a existência da informação escondida não seja facilmente percebida.

Esta biblioteca implementa essa técnica em imagens digitais, utilizando os canais de cor RGB para armazenar os bits de uma mensagem nos bits menos significativos dos pixels.

O projeto utiliza as bibliotecas [stb_image](https://github.com/nothings/stb/blob/master/stb_image.h) e [stb_image_write](https://github.com/nothings/stb/blob/master/stb_image_write.h) para realizar a leitura e a escrita de imagens.

## 2. Funcionamento

A biblioteca utiliza o método LSB (*Least Significant Bit*), que consiste em substituir o último bit de cada canal de cor de um pixel por um bit da mensagem que será escondida.

Cada pixel é representado pelos canais:

- **Red (R):** vermelho.
- **Green (G):** verde.
- **Blue (B):** azul.
- **Alpha (A):** transparência.

A biblioteca utiliza apenas os canais RGB, preservando o canal Alpha.

Cada canal possui 8 bits. Como a alteração ocorre somente no bit menos significativo, a diferença entre a imagem original e a imagem modificada tende a ser imperceptível visualmente.

### Organização dos dados

Antes de armazenar a mensagem, a biblioteca reserva os primeiros 32 bits disponíveis para guardar o tamanho da mensagem em bytes.

Em seguida, os bits da mensagem são distribuídos pelos canais RGB dos pixels.

A ordem de armazenamento é:

1. Primeiro, o canal vermelho.
2. Depois, o canal verde.
3. Por último, o canal azul.

Esse processo continua até que todos os bits da mensagem sejam armazenados.

## 3. Estruturas de dados

A biblioteca utiliza duas estruturas principais para representar uma imagem.

### `struct RGBA`

Representa os canais de cor de um pixel.

```c
struct RGBA {
    unsigned char red;
    unsigned char green;
    unsigned char blue;
    unsigned char alpha;
};
```

Cada canal é representado por um `unsigned char`, ocupando 1 byte.

### `struct Image`

Representa uma imagem digital e armazena suas dimensões e seus pixels.

```c
struct Image {
    unsigned int width;
    unsigned int height;
    struct RGBA *pixels;
};
```

- `width`: largura da imagem em pixels.
- `height`: altura da imagem em pixels.
- `pixels`: ponteiro para o conjunto de pixels da imagem.

## 4. Funções disponíveis

A biblioteca disponibiliza funções para carregamento, manipulação, codificação e decodificação de imagens.

### 4.1. `load_image()`

```c
struct Image *load_image(FILE *fd);
```

Carrega uma imagem a partir de um arquivo e armazena seus dados em uma estrutura `Image`.

A leitura é realizada pela biblioteca `stb_image`, que converte os dados da imagem para o formato RGBA, independentemente da quantidade original de canais.

**Parâmetros:**
- `fd`: ponteiro para o arquivo da imagem, aberto para leitura binária.

**Retorno:**
- Ponteiro para a estrutura `Image`, caso o carregamento seja realizado com sucesso.
- `NULL`, caso ocorra algum erro.

### 4.2. `save_image()`

```c
unsigned int save_image(struct Image *img, const char *filename);
```

Salva os dados de uma imagem em um arquivo no formato PNG.

A função utiliza a biblioteca `stb_image_write` para gerar o arquivo.

**Parâmetros:**
- `img`: ponteiro para a imagem que será salva.
- `filename`: nome ou caminho do arquivo de saída.

**Retorno:**
- `1`: operação realizada com sucesso.
- `0`: ocorreu algum erro durante o salvamento.

### 4.3. `free_image()`

```c
void free_image(struct Image *img);
```

Libera a memória alocada para uma imagem e seus dados de pixels.

**Parâmetros:**
- `img`: ponteiro para a estrutura `Image` que será liberada.

**Retorno:**

Não possui retorno.

### 4.4. `messagem_length()`

```c
unsigned int messagem_length(const char *messagem);
```

Calcula o comprimento de uma mensagem, percorrendo seus caracteres até encontrar o terminador `'\0'`.

**Parâmetros:**
- `messagem`: string cujo comprimento será calculado.

**Retorno:**

Quantidade de bytes/caracteres anteriores ao terminador `'\0'`.

### 4.5. `image_capacity_bits()`

```c
unsigned int image_capacity_bits(struct Image *img);
```

Calcula a capacidade total de armazenamento da imagem em bits, considerando os três canais RGB de cada pixel.

**Parâmetros:**
- `img`: ponteiro para a imagem utilizada no cálculo.

**Retorno:**

Quantidade total de bits disponíveis nos canais RGB.

O cálculo é realizado utilizando a seguinte fórmula:

```c
(width * height) * 3
```

### 4.6. `messagem_byte()`

```c
unsigned char messagem_byte(
    const char *messagem,
    unsigned int index,
    unsigned int length
);
```

Recupera um byte específico de uma mensagem a partir de seu índice.

**Parâmetros:**
- `messagem`: mensagem de origem.
- `index`: posição do byte desejado.
- `length`: tamanho da mensagem.

**Retorno:**
- Byte correspondente ao índice informado.
- `0`, caso o índice esteja fora dos limites da mensagem.

### 4.7. `set_bit()`

```c
unsigned char set_bit(unsigned char pixel, unsigned char bit);
```

Modifica o bit menos significativo de um valor de pixel, substituindo-o pelo bit informado.

A função utiliza operações bit a bit para preservar os sete bits mais significativos.

**Parâmetros:**
- `pixel`: valor original do canal de cor.
- `bit`: valor que será armazenado no LSB.

**Retorno:**

Valor do pixel com o bit menos significativo modificado.

### 4.8. `get_bit()`

```c
unsigned char get_bit(unsigned char pixel);
```

Extrai o bit menos significativo de um valor de pixel.

**Parâmetros:**
- `pixel`: valor do canal de cor.

**Retorno:**

Valor do LSB, que pode ser `0` ou `1`.

### 4.9. `encode_message()`

```c
unsigned int encode_message(struct Image *img, char *message);
```

Esconde uma mensagem de texto dentro de uma imagem utilizando a técnica LSB.

Inicialmente, a função calcula o tamanho da mensagem e verifica se a imagem possui capacidade suficiente para armazená-la.

Em seguida, armazena os 32 bits correspondentes ao tamanho da mensagem e distribui os bits do texto pelos canais RGB dos pixels.

**Parâmetros:**
- `img`: imagem que receberá a mensagem.
- `message`: mensagem de texto que será escondida.

**Retorno:**
- `0`: codificação realizada com sucesso.
- `1`: capacidade insuficiente para armazenar a mensagem.

### 4.10. `decode_message()`

```c
char *decode_message(struct Image *img);
```

Recupera uma mensagem escondida em uma imagem utilizando o método LSB.

Primeiramente, a função lê os primeiros 32 bits para descobrir o tamanho da mensagem. Depois, percorre os canais RGB e reconstrói os bytes do texto original.

**Parâmetros:**
- `img`: imagem que contém a mensagem escondida.

**Retorno:**
- Ponteiro para uma string contendo a mensagem recuperada.
- `NULL`, caso ocorra algum erro durante a decodificação.

**Importante:** a memória retornada é alocada dinamicamente. Portanto, após utilizar a mensagem, é necessário liberá-la com `free()`.

## 5. Capacidade de armazenamento

Cada pixel disponibiliza três bits para armazenamento, pois são utilizados os canais vermelho, verde e azul.

Como os primeiros 32 bits são reservados para armazenar o tamanho da mensagem, a capacidade máxima em bytes é calculada por:

```c
((width * height * 3) - 32) / 8
```

Essa fórmula considera imagens com capacidade suficiente para armazenar o cabeçalho.

## 6. Como utilizar

### Carregando uma imagem

```c
FILE *fd = fopen("imagem.png", "rb");

if (fd == NULL) {
    return 1;
}

struct Image *img = load_image(fd);

fclose(fd);

if (img == NULL) {
    return 1;
}
```

### Escondendo uma mensagem

```c
if (encode_message(img, "Mensagem secreta!") == 0) {
    save_image(img, "imagem_codificada.png");
}
```

### Recuperando uma mensagem

```c
char *message = decode_message(img);

if (message != NULL) {
    printf("Mensagem: %s\n", message);
    free(message);
}
```

### Liberando a imagem

Após finalizar as operações, libere a memória utilizada:

```c
free_image(img);
```

## 7. Dependências

Para utilizar a biblioteca, são necessários:

- Compilador C, como GCC.
- `stb_image.h`, para leitura de imagens.
- `stb_image_write.h`, para escrita de imagens.

Os arquivos de implementação das bibliotecas STB devem ser incluídos em apenas um arquivo `.c` do projeto:

```c
#define STB_IMAGE_IMPLEMENTATION
#define STB_IMAGE_WRITE_IMPLEMENTATION
```

## 8. Limitações

A implementação possui algumas limitações:

- A mensagem é armazenada como texto, não como dados binários arbitrários.
- O canal Alpha não é utilizado para armazenamento.
- A biblioteca não realiza criptografia da mensagem.
- A técnica LSB pode ser detectada por ferramentas de esteganálise.
- Imagens JPEG podem perder os dados escondidos devido à recompressão.
- O formato PNG é recomendado para preservar os bits armazenados.

## 9. Possíveis aplicações

A biblioteca pode ser utilizada em diferentes contextos:

- **Comunicação discreta:** esconder mensagens dentro de imagens.
- **Identificação de imagens:** armazenar códigos e informações de autoria.
- **Ensino e pesquisa:** estudar manipulação de bits, imagens e segurança da informação.
- **Esteganálise:** gerar imagens com mensagens ocultas para testar técnicas de detecção.

## 10. Considerações finais

Este projeto tem como objetivo implementar uma técnica de esteganografia utilizando a linguagem C, explorando conceitos como manipulação de bits, estruturas de dados, ponteiros, alocação dinâmica de memória e manipulação de arquivos.

A biblioteca demonstra como informações podem ser armazenadas em imagens digitais sem provocar alterações visuais significativas, utilizando o bit menos significativo dos canais de cor dos pixels.
