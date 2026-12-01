#include <iostream>
#include "terreno.h"

int main(){
    int a;
    float b;
    std::cout<<"Escreva o expoente do qual o tamanho da matriz será definido seguido da rugosidade:\n";
    std::cin>>a>>b;
    Terreno terreno(a, b);
    terreno.salvarTerreno("oMelhorTerrenoDoMundo.txt");
    std::cout<<"\n";
    for(int i=0; i<terreno.obterLargura(); i++){
        for(int j=0; j<terreno.obterProfundidade(); j++){
            std::cout<<terreno.mapa[i][j]<<' ';
        }
        std::cout<<'\n';
    }
    return 0;
}