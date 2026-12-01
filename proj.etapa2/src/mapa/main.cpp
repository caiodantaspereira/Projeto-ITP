/**
 * Arquivo com a função principal do programa, que executa os testes das classes Paleta, Imagem e Terreno.
 */
#include<iostream>
#include<string>

#include <cstdlib>
#include <ctime>

// integre aqui as demais classes para criar o seu programa, conforme especificado no enunciado da última etapa do projeto.

#include "terrenoetapa4.h"
#include "../imagem/imagem.h"
#include "../paleta/paleta.h"

int main() {
    // inicializa o gerador de números aleatórios uma única vez no programa.
    std::srand(time(nullptr));
    std::string nome;
    std::cout<<"Qual o nome do arquivo que contem a paleta de cores?\n";
    std::cin>>nome;
    Paleta paletita(nome);
    std::cout<<paletita.obterQuantidade();
    std::cout<<"\nEscreva o numero do expoente 2 que determinará o tamanho do mapa\n";
    int expo;
    std::cin>>expo;

    std::cout<<"Escreva a rugosidade do terreno\n";
    float rugo=0.0;
    std::cin>>rugo;
    Terreno terrenito(expo, rugo);
    std::cout<<"Qual o nome do arquivo que tu desejas criar?\n";
    std::string nomeDoPPM;
    std::cin>>nomeDoPPM;
    terrenito.criarimagem(paletita).salvarPPM(nomeDoPPM);

    for(int i=0; i<terrenito.ter_obterLargura(); i++){
        for(int j=0; j<terrenito.obterProfundidade(); j++){
            std::cout<<terrenito.mapa[i][j]<<' ';
        }
        std::cout<<'\n';
    }
    




    // agora... é contigo :D

    return 0;
}