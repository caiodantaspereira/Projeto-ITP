/**
 * Declaração da classe Imagem.
 */

#pragma once

// Defina aqui a classe Imagem, conforme especificado na etapa 2 do projeto.
// Você pode reaproveitar o tipo Cor definido em paleta.h, para representar as cores dos pixels da imagem.
// Para isso, você pode definir um tipo Pixel como um alias para Cor, ou seja, Pixel será apenas outro nome para Cor.

#include "../paleta/paleta.h"
using Pixel = Cor; // Pixel agora é outro nome para Cor, representando a cor de um pixel da imagem.

#include <string>

class Imagem{
    private:
        std::string codigo_tipo_imagem;
        int colunas;
        int linhas;
        int v_maximo;
        Pixel **pixels;
        void realoca();
        void desaloca();
    public:
        Imagem(int aColuna=0, int aLinha=0);
        ~Imagem();

        int obterLargura();
        int obterAltura();

        void definePixel(int aColuna, int aLinha, Cor oPixel);
        Cor obterPixel(int aColuna, int aLinha);

        bool lerPPM(std::string nomeArquivo);
        bool salvarPPM(std::string nomeArquivo);
};



// Lembre-se de:
// 1. verificar no arquivo de teste o nome correto da classe, dos métodos que você deve implementar, bem como os
//    parâmetros e tipos de retorno de cada método.
// 2. documentar a classe e seus métodos, seguindo o padrão do arquivo paleta.h.
// 3. implementar no arquivo imagem.cpp os métodos da classe.
