#include "terrenoetapa4.h"
#include <cmath>
#include <cstdlib>
#include <ctime>

void Terreno::ter_aloca() {
    mapa = new int*[larguraMapa];
    for (int i = 0; i < larguraMapa; i++) {
        mapa[i] = new int[larguraMapa];
        for (int j = 0; j < larguraMapa; j++) {
            mapa[i][j] = -1;
        }
    }

    mapa[0][0] = rand() % 846;
    mapa[0][larguraMapa - 1] = rand() % 846;
    mapa[larguraMapa - 1][0] = rand() % 846;
    mapa[larguraMapa - 1][larguraMapa - 1] = rand() % 846;
}

void Terreno::ter_desaloca() {
    if (mapa != nullptr && larguraMapa > 0) {
        for (int i = 0; i < larguraMapa; i++) {
            delete[] mapa[i];
        }
        delete[] mapa;
        mapa = nullptr;
    }
}

int Terreno::mediadiamante(int x, int y) {
    int media = mapa[x - distancia][y - distancia]
              + mapa[x + distancia][y - distancia]
              + mapa[x - distancia][y + distancia]
              + mapa[x + distancia][y + distancia];
    media = media / 4;
    int aleat = (rand() % 21) - 10;
    media = static_cast<int>(round(media + (aleat * rugosidade)));
    return media;
}

int Terreno::mediaquadrado(int x, int y) {
    if (mapa[x][y] != -1) {
        return mapa[x][y];
    }

    int media = 0;
    int fatores = 0;

    if (x - distancia >= 0) {
        media += mapa[x - distancia][y];
        fatores++;
    }
    if (x + distancia < larguraMapa) {
        media += mapa[x + distancia][y];
        fatores++;
    }
    if (y - distancia >= 0) {
        media += mapa[x][y - distancia];
        fatores++;
    }
    if (y + distancia < larguraMapa) {
        media += mapa[x][y + distancia];
        fatores++;
    }

    if (fatores == 0) {
        return 0;
    }

    media = media / fatores;
    int aleat = (rand() % 21) - 10;
    media = static_cast<int>(round(media + (aleat * rugosidade)));
    return media;
}

void Terreno::diamantequadrado() {
    int passo = distancia * 2;

    for (int i = distancia; i < larguraMapa; i += passo) {
        for (int j = distancia; j < larguraMapa; j += passo) {
            mapa[i][j] = mediadiamante(i, j);
        }
    }

    for (int i = 0; i < larguraMapa; i += distancia) {
        int deslocamento = ((i / distancia) % 2 == 0) ? distancia : 0;
        for (int j = deslocamento; j < larguraMapa; j += passo) {
            mapa[i][j] = mediaquadrado(i, j);
        }
    }
}

void Terreno::repeticao() {
    bool verificador = true;
    while (verificador == true) {
        if (distancia == 1) {
            verificador = false;
        }
        diamantequadrado();
        distancia = distancia / 2;
        rugosidade = rugosidade / 2.0f;
    }
}

Terreno::Terreno(int oExpoenteN, float aRugosidade) {
    srand(static_cast<unsigned int>(time(0)));

    if (oExpoenteN >= 0) {
        expoenteN = oExpoenteN;
    } else {
        expoenteN = 0;
    }

    rugosidade = aRugosidade;
    larguraMapa = (1 << expoenteN) + 1;
    distancia = (larguraMapa - 1) / 2;

    ter_aloca();

    if (expoenteN == 0) {
        mapa[0][0] = rand() % 846;
    } else {
        repeticao();
    }
}

Terreno::~Terreno() {
    ter_desaloca();
}

int Terreno::ter_obterLargura() {
    return larguraMapa;
}

int Terreno::obterProfundidade() {
    return larguraMapa;
}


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
void Terreno::determinadorlegenda(Paleta aPaleta){
    obterExtremos();
    int porcao=maioraltura-menoraltura;
    int ba=aPaleta.obterQuantidade()-1;
    for(int i=0; i<larguraMapa; i++){
        for(int j=0; j<larguraMapa; j++){
            int x=mapa[i][j]-menoraltura;
            mapa[i][j]=(x*ba)/porcao;
        }
    }
}

////////////// Esse metodo eu criei pra criar uma imagem a partir da "legenda" criada na funcao passada 
Imagem Terreno::criarimagem(Paleta aPaleta){
    determinadorlegenda(aPaleta);
    Imagem imagem(larguraMapa, larguraMapa);
    for(int i=0; i<larguraMapa; i++){
        for(int j=0; j<larguraMapa; j++){
            Cor corzinha=aPaleta.obterCor(mapa[j][i]);
            imagem.definePixel(i, j, corzinha);
        }
    }
    return imagem;
}
