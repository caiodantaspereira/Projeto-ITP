#include "terreno.h"
#include <cmath>
#include <cstdlib>
#include <ctime>
#include <fstream>
void Terreno::aloca(){
    mapa=new int*[larguraMapa]; //Criei um array de arrays do tipo inteiros
    for(int i=0; i<larguraMapa; i++){ //Nesse for eu preenchi o array de arrays com arrays de tamanho larguraMapa
        mapa[i]=new int[larguraMapa];
        for(int j=0; j<larguraMapa; j++){ 
            mapa[i][j]=-1;
        }
    }
    srand(time(0));
    mapa[0][0]=rand()%846;//Aqui considero numeros até 846 pelo fato de ser a altitude máxima no estado do Rio Grande do Norte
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
    media=round(media+((rand()%846)*rugosidade)); //Coloquei o ruido tambem em um alcance de no maximo 846, pois como pode ser um numero aleatorio poderia ser um aleatorio muito grande que avacalharia com a suavidade
    return media;
}

int Terreno::mediaquadrado(int x, int y){ //Esse metodo ele pega a coordenada o ponto no mapa e calcula sua media
    int media=0;
    if(mapa[x][y]!=-1){ //So calcula caso ainda possua o valor "lixo" de -1 que eu coloquei como o valor lixo ainda em aloca
        return mapa[x][y];
    }
    else{
        int fatores=0;
        //Só explicarei um pq os demais são analogos
        if(x-distancia>=0){ //Esse if é pra ver se essa posição é possível de existir
            if(mapa[x-distancia][y]!=-1){ //Aqui como ele sabe que existe ele vai verificar se esse numero já foi preenchido ou se ele ainda permance um lixo. Aprendi da pior maneira que a media considerando os lixos é jogada pra baixo e deixa o mapa uma bagunça
                media+=mapa[x-distancia][y];//Se as condições acima são satisfeitas então a altitude desse ponto vai ser levada em concideração na media então adicionamos ele como item (aumentando o numero de fatores) e adicionamos sua altura tmb (somando no somatorio da media)
                fatores++;//Caso 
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
        media=round(media+((rand()%846)*rugosidade));//Então pra definir a altura de um novo ponto concideramos a media com um numero aleatorio de 0 a 846 multiplicado a um fator de rugosidade
    return media;
    }
}


void Terreno::diamantequadrado(){
    for(int i=0; i<larguraMapa-1; i=i+(distancia*2)){
        for(int j=0; j<larguraMapa-1; j=j+(distancia*2)){
            mapa[distancia+j][distancia+i]=mediadiamante(distancia+j, distancia+i); //Determinação do diamante
            //Determinacao do quadrado
            mapa[j][distancia+i]=mediaquadrado(j, distancia+i); //Como as posições do quadrados são os finais de uma "cruz" com centro em diamante basta somarmos a distancia do final da cruz até o centro de algum dos eixos que achamos cada uma das posições
            mapa[distancia+j][i]=mediaquadrado(distancia+j, i);
            mapa[(distancia*2)+j][distancia+i]=mediaquadrado((distancia*2)+j, distancia+i);
            mapa[distancia+j][(distancia*2)+i]=mediaquadrado(distancia+j,(distancia*2)+i);
        }
    }
    return;
}

void Terreno::repeticao(){ //Ai ficamos repetindo até a distancia do centro da cruz até uma de suas pontas seja 0 ( ou seja não é uma cruz é um ponto e implica que se esse ponto tá preenchido não tem lugar mais pra preencher)
    bool verificador=true;//O verificador se já chegamos no ponto que é um ponto e não as cruzes que eu tava usando de analogia
    while(verificador==true){
        if(distancia==1){
            verificador=false;
        }
        diamantequadrado();
        distancia=distancia/2;
        rugosidade=rugosidade/2;
    }
}

Terreno::Terreno(int oExpoenteN, float aRugosidade){//O Construtor n tem nada demais aqui
    if(oExpoenteN>=0){
        expoenteN=oExpoenteN;
    }
    rugosidade=aRugosidade;
    larguraMapa= pow(2,expoenteN)+1;
    distancia=(larguraMapa-1)/2;
    
    aloca();
    if(expoenteN==0){
        mapa[0][0]=rand()%846;
    }
    else{
        repeticao();
    }
}

Terreno::~Terreno(){//Destrutor nada demais aqui tmb
    desaloca();
}

int Terreno::obterLargura(){
    return larguraMapa;
}

int Terreno::obterProfundidade(){
    return larguraMapa;
}

bool Terreno::lerTerreno(std::string nomeArquivo){
    std::ifstream arquivo(nomeArquivo); //Pegando um arquivo pra pegar os dados
    if(arquivo.is_open()){
        desaloca();
        arquivo>>larguraMapa;
        aloca();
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

bool Terreno::salvarTerreno(std::string nomeArquivo){
    std::ofstream arquivo(nomeArquivo); //Criando o arquivo pra jogar as aturas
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