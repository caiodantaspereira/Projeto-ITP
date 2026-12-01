/**
 * Arquivo com a função principal do programa, que executa os testes das classes Paleta, Imagem e Terreno.
 */
#include<iostream>
#include<string>

#include <cstdlib>
#include <ctime>

// integre aqui as demais classes para criar o seu programa, conforme especificado no enunciado da última etapa do projeto.

#include "terrenoDaEtapa4.h"
#include "../imagem/imagem.h"
#include "../paleta/paleta.h"

int main() {
    // inicializa o gerador de números aleatórios uma única vez no programa.
    std::srand(time(nullptr));
    std::string nome;
    std::cout<<"Qual o nome do arquivo que contem a paleta de cores?\n";
    std::cin>>nome;
    Paleta paletita(nome); ///As vezes o computador dá uma implicada e não pega o arquivo isso deixa a imagem toda preta, pra evitar essas situações coloquei um verificador pra ver se a imagem vai ou não ficar preta
    if(paletita.obterQuantidade()!=0){
        std::cout<<"Deu certo\n";
    }
    else{
        std::cout<<"Deu errado\n";
    }
    std::cout<<"Escreva o numero do expoente 2 que determinará o tamanho do mapa\n";
    int expo;
    std::cin>>expo;
    std::cout<<"Escreva a rugosidade do terreno\n";
    float rugo=0.0;
    std::cin>>rugo;
    Terreno terrenito(expo, rugo);
    std::cout<<"Qual o nome do arquivo que tu desejas criar?\n";
    std::string nomeDoPPM;
    std::cin>>nomeDoPPM;
    terrenito.et4_criarimagem(paletita).salvarPPM(nomeDoPPM);

    // agora... é contigo :D

    return 0;
}