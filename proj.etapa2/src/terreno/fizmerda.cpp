#include "fizmerda.h"
#include <cmath>
#include <cstdlib>
void Terreno::aloca(){
    mapa=new int*[larguraMapa]; //Criei um array de arrays do tipo Cor/Pixel
    for(int i=0; i<larguraMapa; i++){ //Nesse for eu preenchi o array de arrays com arrays de tamanho aLinha
        mapa[i]=new int[larguraMapa];
        for(int j=0; j<larguraMapa; j++){ 
            mapa[i][j]=-1;
        }
    }
    mapa[0][0]=rand()%846;
    mapa[0][larguraMapa-1]=rand()%846;
    mapa[larguraMapa-1][0]=rand()%846;
    mapa[larguraMapa-1][larguraMapa-1]=rand()%846;
    return;
}

void Terreno::desaloca(){
    if(larguraMapa>0){
        for(int i=0; i<larguraMapa; i++){ //Tenho que deletar cada array dentro do array de arrays
            delete[] mapa[i];
        }
        delete[] mapa;
    }
    return;
}

int Terreno::mediadiamante(int x, int y){
    int media=mapa[x-distancia][y-distancia]+mapa[x+distancia][y-distancia]+mapa[x-distancia][y+distancia]+mapa[x+distancia][y+distancia];
    media=media/4;
    media=round(media+((rand()%20)*rugosidade)); // Dividi por 100 pq achei mt absurdo a rugosidade
    return media;
}

int Terreno::mediaquadrado(int x, int y){
    int media=0;
    if(mapa[x][y]!=-1){
        return mapa[x][y];
    }
    else{
        int fatores=0;
        if(x-distancia>=0){
            media+=mapa[x-distancia][y];
            fatores++;
        }
        if(x+distancia<larguraMapa){
            media+=mapa[x+distancia][y];
            fatores++;
        }
        if(y-distancia>=0){
            media+=mapa[x][y-distancia];
            fatores++;
        }
        if(y+distancia<larguraMapa){
            media+=mapa[x][y+distancia];
            fatores++;
        }
        if(fatores==0){
            return 0;
        }
        media=media/fatores;
        media=round(media+((rand()%20)*rugosidade));
    return media;
    }
}


void Terreno::diamantequadrado(){
    for(int i=0; i<larguraMapa-1; i=i+(distancia*2)){
        for(int j=0; j<larguraMapa-1; j=j+(distancia*2)){
            mapa[distancia+j][distancia+i]=mediadiamante(distancia+j, distancia+i); //Determinação do diamante
            //Determinacao do quadrado
            mapa[j][distancia+i]=mediaquadrado(j, distancia+i);
            mapa[distancia+j][i]=mediaquadrado(distancia+j, i);
            mapa[(distancia*2)+j][distancia+i]=mediaquadrado((distancia*2)+j, distancia+i);
            mapa[distancia+j][(distancia*2)+i]=mediaquadrado(distancia+j,(distancia*2)+i);
        }
    }
    return;
}

void Terreno::repeticao(){
    bool verificador=true;
    while(verificador==true){
        if(distancia==1){
            verificador=false;
        }
        diamantequadrado();
        distancia=distancia/2;
        rugosidade=rugosidade/2;
    }
}

Terreno::Terreno(int oExpoenteN, float aRugosidade){
    if(oExpoenteN>=1){
        expoenteN=oExpoenteN;
    }
    rugosidade=aRugosidade;
    larguraMapa= pow(2,expoenteN)+1;
    distancia=(larguraMapa-1)/2;

    aloca();
    repeticao();
}


Terreno::~Terreno(){
    desaloca();
}

int Terreno::obterLargura(){
    return larguraMapa;
}

int Terreno::obterProfundidade(){
    return larguraMapa;
}

////////////etapa 4 //////////////////

////// Esse metodo eu criei pra ele achar qual as alturas extremas e preencher esses valores na variavel destinada ao maximo e minimo
void Terreno::obterExtremos(){
    for(int i=0; i<larguraMapa; i++){
        for(int j=0; j<larguraMapa; j++){
            if(mapa[j][i]>maioraltura){
                maioraltura=mapa[j][i];
            }
            if(mapa[j][i]<menoraltura){
                menoraltura=mapa[j][i];
            }
        }
    }
    return;
}

///////////// Esse metodo eu criei pra criar as legendas meio que automaticamente, tipo se o mapa varia em alturas de 1 a 10 (obtidas a partir do metodo anterior) e tem 2 cores ent até 5 de altura é uma cor de indice 0 e depois de 5 a cor de indice 1
Cor Terreno::determinadorCor(Paleta aPaleta, int x, int y){
    obterExtremos();
    int porcao=(maioraltura-menoraltura)/aPaleta.obterTamanho();
    int seinemcomofalar=porcao; //Esse seinemcomofalar é o numero que delimita a cor, então abaixo desse numero está dentro de uma cor, exemplo a altura 9 em uma paleta de 3 cores então os seinemcomofalar iria determinar a altura que precisaria pra ser de determinada cor ent ele ia testar a o seilacomofalar 3 pra cor[0] o seilacomofalar 6 pra cor[1] e o seilacomofalar 9 pra cor[3]
    for(int i=0; mapa[x][y]>seinemcomofalar; i++){
        if(mapa[x][y]<seinemcomofalar+porcao){
            return aPaleta.obterCor(i);
        }
    }
    return aPaleta.obterCor(0);
}


////////////// Esse metodo eu criei pra criar uma imagem a partir da "legenda" criada na funcao passada 
Imagem Terreno::criarimagem(Paleta aPaleta){
    Imagem imagem(larguraMapa, larguraMapa);
    for(int i=0; i<larguraMapa; i++){
        for(int j=0; j<larguraMapa; j++){
            imagem.definePixel(j, i, determinadorCor(aPaleta, j, i));
        }
    }
    return imagem;
}

