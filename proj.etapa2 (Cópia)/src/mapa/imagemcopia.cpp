#include "../imagem/imagem.h"
#include <fstream>

void Imagem::realoca(){
    if(colunas==0 || linhas==0){
        pixels=nullptr;
        return;
    }
    pixels=new Pixel*[linhas]; //Criei um array de arrays do tipo Cor/Pixel
    for(int i=0; i<linhas; i++){ //Nesse for eu preenchi o array de arrays com arrays de tamanho aLinha
        pixels[i]=new Pixel[colunas];
    }
    for(int i=0; i<linhas; i++){ //Prenchendo toda entrada da matriz com a cor preta
        for(int j=0; j<colunas; j++){ 
            pixels[i][j]={0,0,0};
        }
    }
    return;
}

void Imagem::desaloca(){
    if(linhas>0){
        for(int i=0; i<linhas; i++){ //Tenho que deletar cada array dentro do array de arrays
            delete[] pixels[i];
        }
    }
    if(colunas>0){
        delete[] pixels;
    }
    return;
}

Imagem::Imagem(int aColuna, int aLinha){
    codigo_tipo_imagem="P3";
    colunas=aColuna;
    linhas=aLinha;
    v_maximo=255;
    realoca();
}

Imagem::~Imagem(){
    desaloca();
}

int Imagem::obterAltura(){
    return linhas;
}

int Imagem::obterLargura(){
    return colunas;
}

void Imagem::definePixel(int aColuna, int aLinha, Pixel oPixel){
    if(pixels!=nullptr && aLinha<linhas && aColuna<colunas && aLinha>=0 && aColuna>=0){
        pixels[aLinha][aColuna]=oPixel; //Define que a cor do pixel nessa entrada é a cor dada
    }
    return;
}

Cor Imagem::obterPixel(int aColuna, int aLinha){
    if(pixels!=nullptr && aLinha<linhas && aColuna<colunas && aLinha>=0 && aColuna>=0){
        return pixels[aLinha][aColuna];
    }
    return {0, 0, 0};
}

///////Dando Pau abaixo disso///////////////

bool Imagem::lerPPM(std::string nomeArquivo){
    std::ifstream arquivo(nomeArquivo); //Pegando um arquivo pra pegar os dados
    if(arquivo.is_open()){
        desaloca();
        arquivo>>codigo_tipo_imagem;
        arquivo>>colunas;
        arquivo>>linhas;
        arquivo>>v_maximo;
        realoca();
        for(int i=0; i<linhas; i++){
            for(int j=0; j<colunas; j++){
                arquivo>>pixels[i][j].r>>pixels[i][j].g>>pixels[i][j].b;
            }
        }
        arquivo.close();
        return true;
    }
    else{
        return false;
    }
}

////////////Dando Pau encima disso///////////////

bool Imagem::salvarPPM(std::string nomeArquivo){
    std::ofstream arquivo(nomeArquivo); //Criando o arquivo pra jogar os bbdos
    //Abaixo disso é colocando os valores que ele quer na ordem dada lá
    if(arquivo.is_open()){
        arquivo<<codigo_tipo_imagem<<std::endl;
        arquivo<<colunas<<' '<<linhas<<std::endl;
        arquivo<<v_maximo<<std::endl;
        for(int i=0; i<linhas; i++){
            for(int j=0; j<colunas; j++){
                arquivo<<pixels[i][j].r<<' '<<pixels[i][j].g<<' '<<pixels[i][j].b<<' ';//Pq a matriz vem "trocada"?
            }
        }
        arquivo.close();
        return true;
    }
    return false;
}



