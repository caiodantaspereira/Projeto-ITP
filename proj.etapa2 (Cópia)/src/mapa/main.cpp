/**
 * Arquivo com a função principal do programa, que executa os testes das classes Paleta, Imagem e Terreno.
 */
#include<iostream>

#include <cstdlib>
#include <ctime>

// integre aqui as demais classes para criar o seu programa, conforme especificado no enunciado da última etapa do projeto.

#include "alfaterreno.h"
#include "../imagem/imagem.h"
#include "../paleta/paleta.h"

int main() {
    // inicializa o gerador de números aleatórios uma única vez no programa.
    std::srand(time(nullptr));
    std::string nome;
    std::cout<<"Qual o nome do arquivo que contem a paleta de cores?\n";
    std::cin>>nome;
    Paleta paletita(nome);
    std::cout<<"\nEscreva o numero do expoente 2 que determinará o tamanho do mapa\n";
    int expo;
    std::cin>>expo;
    std::cout<<"Escreva a rugosidade do terreno\n";
    float rugo=0.1;
    std::cin>>rugo;
    Terreno terrenito(expo, rugo);
    terrenito.criarimagem(paletita);
    std::cout<<"Qual o nome do arquivo que tu desejas criar?\n";
    std::string nomeDoPPM;
    std::cin>>nomeDoPPM;




    // agora... é contigo :D

    return 0;
}