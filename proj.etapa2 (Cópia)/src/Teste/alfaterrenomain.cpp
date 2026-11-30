#include <iostream>
#include "alfaterreno.h"

int main(){
    int a;
    float b;
    std::cin>>a>>b;
    Terreno terreno(a, b);
    std::cout<<"\n";
    for(int i=0; i<terreno.obterLargura(); i++){
        for(int j=0; j<terreno.obterProfundidade(); j++){
            std::cout<<terreno.mapa[i][j]<<' ';
        }
        std::cout<<'\n';
    }
    return 0;
}