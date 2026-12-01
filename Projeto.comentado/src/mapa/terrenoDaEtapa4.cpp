#include "terrenoDaEtapa4.h"
#include <cmath>
#include <cstdlib>
#include <ctime>
#include <fstream>
void Terreno::et4_aloca(){
    mapa=new int*[larguraMapa]; //Criei um array de arrays do tipo Cor/Pixel
    for(int i=0; i<larguraMapa; i++){ //Nesse for eu preenchi o array de arrays com arrays de tamanho aLinha
        mapa[i]=new int[larguraMapa];
        for(int j=0; j<larguraMapa; j++){ 
            mapa[i][j]=-1;
        }
    }
    srand(time(0));
    mapa[0][0]=rand()%846;
    mapa[0][larguraMapa-1]=rand()%846;
    mapa[larguraMapa-1][0]=rand()%846;
    mapa[larguraMapa-1][larguraMapa-1]=rand()%846;

    maioraltura=mapa[0][0];
    menoraltura=mapa[0][0];
    return;
}

void Terreno::et4_desaloca(){
    if(larguraMapa>0){
        for(int i=0; i<larguraMapa; i++){ //Tenho que deletar cada array dentro do array de arrays
            delete[] mapa[i];
        }
        delete[] mapa;
    }
    return;
}

int Terreno::et4_mediadiamante(int x, int y){
    int media=mapa[x-distancia][y-distancia]+mapa[x+distancia][y-distancia]+mapa[x-distancia][y+distancia]+mapa[x+distancia][y+distancia];
    media=media/4;
    media=round(media+((rand()%846)*rugosidade)); 
    return media;
}

int Terreno::et4_mediaquadrado(int x, int y){
    int media=0;
    if(mapa[x][y]!=-1){
        return mapa[x][y];
    }
    else{
        int fatores=0;
        if(x-distancia>=0){
            if(mapa[x-distancia][y]!=-1){
                media+=mapa[x-distancia][y];
                fatores++;
            }
        }
        if(x+distancia<larguraMapa){
            if(mapa[x+distancia][y]!=-1){
                media+=mapa[x+distancia][y];
                fatores++;
            }
        }
        if(y-distancia>=0){
            if(mapa[x][y-distancia]!=-1){
                media+=mapa[x][y-distancia];
                fatores++;
            }
        }
        if(y+distancia<larguraMapa){
            if(mapa[x][y+distancia]!=-1){
                media+=mapa[x][y+distancia];
                fatores++;
            }
        }
        if(fatores==0){
            return 0;
        }
        media=media/fatores;
        media=round(media+((rand()%846)*rugosidade));
    return media;
    }
}


void Terreno::et4_diamantequadrado(){
    for(int i=0; i<larguraMapa-1; i=i+(distancia*2)){
        for(int j=0; j<larguraMapa-1; j=j+(distancia*2)){
            mapa[distancia+i][distancia+j]=et4_mediadiamante(distancia+i, distancia+j); //Determinação do diamante
            //Determinacao do quadrado
            mapa[i][distancia+j]=et4_mediaquadrado(i, distancia+j);
            mapa[distancia+i][j]=et4_mediaquadrado(distancia+i, j);
            mapa[(distancia*2)+i][distancia+j]=et4_mediaquadrado((distancia*2)+i, distancia+j);
            mapa[distancia+i][(distancia*2)+j]=et4_mediaquadrado(distancia+i,(distancia*2)+j);
        }
    }
    return;
}

void Terreno::et4_repeticao(){
    bool verificador=true;
    while(verificador==true){
        if(distancia==1){
            verificador=false;
        }
        et4_diamantequadrado();
        distancia=distancia/2;
        rugosidade=rugosidade/2;
    }
}

Terreno::Terreno(int oExpoenteN, float aRugosidade){
    if(oExpoenteN>=0){
        expoenteN=oExpoenteN;
    }
    rugosidade=aRugosidade;
    larguraMapa= pow(2,expoenteN)+1;
    distancia=(larguraMapa-1)/2;
    
    et4_aloca();
    if(expoenteN==0){
        mapa[0][0]=rand()%846;
    }
    else{
        et4_repeticao();
    }
}

Terreno::~Terreno(){
    et4_desaloca();
}

int Terreno::et4_obterLargura(){
    return larguraMapa;
}

int Terreno::et4_obterProfundidade(){
    return larguraMapa;
}

bool Terreno::et4_lerTerreno(std::string nomeArquivo){
    std::ifstream arquivo(nomeArquivo); //Pegando um arquivo pra pegar os dados
    if(arquivo.is_open()){
        et4_desaloca();
        arquivo>>larguraMapa;
        et4_aloca();
        for(int i=0; i<larguraMapa; i++){
            for(int j=0; j<larguraMapa; j++){
                arquivo>>mapa[i][j];
            }
        }
        arquivo.close();
        return true;
    }
    else{
        return false;
    }
}

bool Terreno::et4_salvarTerreno(std::string nomeArquivo){
    std::ofstream arquivo(nomeArquivo); //Criando o arquivo pra jogar as alturas
    //Abaixo disso é colocando os valores que ele quer na ordem dada lá
    if(arquivo.is_open()){
        arquivo<<larguraMapa<<std::endl;
        for(int i=0; i<larguraMapa; i++){
            for(int j=0; j<larguraMapa; j++){
                arquivo<<mapa[i][j]<<' ';
            }
        }
        arquivo.close();
        return true;
    }
    return false;
}

////////////Mudanças pedidas pra etapa 4 começam a partir daqui//////////////////

////// Esse metodo eu criei pra ele achar qual as alturas extremas e preencher esses valores na variavel destinada ao maximo e minimo
void Terreno::et4_obterExtremos(){
    for(int i=0; i<larguraMapa; i++){
        for(int j=0; j<larguraMapa; j++){
            if(mapa[i][j]>maioraltura){
                maioraltura=mapa[i][j];
            }
            if(mapa[i][j]<menoraltura){
                menoraltura=mapa[i][j];
            }
        }
    }
    return;
}


//Esse metodo aqgora vai fazer uma normalização com base na quantidade de cores que existem na paleta de cores e vai normalizar com base nisso, deixando o mapa de altitudes com os indices de cada cor na paleta (respeitando a proporção das alturas)
void Terreno::et4_normalizador(const Paleta& aPaleta){
    et4_obterExtremos();
    float ba=aPaleta.obterQuantidade();
    if(ba<=1){
        return;
    }
    int maiorVariacao=maioraltura-menoraltura;
    if(maiorVariacao==0){
        maiorVariacao=1;
    }
    ba=ba-1;
    for(int i=0; i<larguraMapa; i++){
        for(int j=0; j<larguraMapa; j++){
            float x=mapa[i][j]-menoraltura;
            x=(x*ba)/maiorVariacao;
            mapa[i][j]=round(x);
        }
    }
}

/// Esse metodo vai criar um array de arrays de sombras verificando se vai ter sombra no mapa[i][j] e preencher ele em sombras**
void Terreno::et4_criadorsombra(){
    sombras=new bool*[larguraMapa]; //Criei um array de arrays do tipo bool
    for(int i=0; i<larguraMapa; i++){ 
        sombras[i]=new bool[larguraMapa];
        for(int j=0; j<larguraMapa; j++){ 
            sombras[i][j]=false;
        }
    }
    for(int i=1; i<larguraMapa; i++){ 
        for(int j=1; j<larguraMapa; j++){ 
            if(mapa[i][j]<mapa[i-1][j-1]){
                sombras[i][j]=true;
            }
        }
    }

}



////////////// Esse metodo foi criado pra usando os indices deixados no mapa (da função passada) ele consiga fazer com base nisso um mapa de altitudes já com as cores 
Imagem Terreno::et4_criarimagem(Paleta aPaleta){
    et4_criadorsombra();
    et4_normalizador(aPaleta);
    Imagem imagem(larguraMapa, larguraMapa);
    for(int i=0; i<larguraMapa; i++){
        for(int j=0; j<larguraMapa; j++){
            Cor corzinha=aPaleta.obterCor(mapa[i][j]);
            if(sombras[i][j]==true){//Se a sombra for verdadeira pra essa situação então ele vai diminuir todos os indices das cores pela metade
                corzinha.r=corzinha.r/2;
                corzinha.g=corzinha.g/2;
                corzinha.b=corzinha.b/2;
            }
            imagem.definePixel(i, j, corzinha);
        }
    }
    //como sombras não tem um destrutor como o mapa** botei aqui embaixo o destrutor
    if(larguraMapa>0){
        for(int i=0; i<larguraMapa; i++){ //Tenho que deletar cada array dentro do array de arrays
            delete[] sombras[i];
        }
        delete[] sombras;
    }
    return imagem;
}