#include "../paleta/paleta.h"

#include <fstream>
#include <sstream>
#include <string>

//construtor vazio
Paleta::Paleta(int tamanho){
    this->tamanho = tamanho;
}

//construtor que cria uma paleta a partir de um arquivo
Paleta::Paleta(const std::string& nomeArquivo){
    
    std::ifstream arquivo(nomeArquivo);

    if (!arquivo.is_open()){
        return;
    }

    std::string linha;

    while (std::getline(arquivo, linha)){
        if(linha.size() != 7 || linha[0] != '#'){
            continue;
        }

        if(obterQuantidade() >= tamanho){
            break;
        }

        Cor cor;

        cor.r = std::stoi(linha.substr(1, 2), nullptr, 16);
        cor.g = std::stoi(linha.substr(3, 2), nullptr, 16);
        cor.b = std::stoi(linha.substr(5, 2), nullptr, 16);

        adicionarCor(cor);
    }

    arquivo.close();
}

//retorna capacidade máxima
int Paleta::obterTamanho() const{
    return tamanho;
}

//retorna quantidade de cores armazenadas
int Paleta::obterQuantidade() const{
    return cores.size();
}

//adicionar uma cor ao final da paleta
void Paleta::adicionarCor(const Cor& cor){
    if(obterQuantidade() < tamanho){
        cores.push_back(cor);
    }
}

//retorna a cor de determinado indice
Cor Paleta::obterCor(int indice){
    if(indice < 0 || indice >= obterQuantidade()){
        return Cor{0, 0, 0};
    }

    return cores[indice];
}