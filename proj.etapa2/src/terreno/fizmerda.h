#include "../imagem/imagem.h"
class Terreno{
    private:
        int expoenteN=1;
        int distancia;
        int larguraMapa;
        int maioraltura=-1;
        int menoraltura=2000;
        float rugosidade;
        void aloca();
        void desaloca();
        int mediadiamante(int x, int y);
        int mediaquadrado(int x, int y);
        void diamantequadrado();
        void repeticao();
    public:
        int **mapa;

        Terreno(int oExpoenteN, float aRugosidade=0.0);
        ~Terreno();

        int obterLargura();
        int obterProfundidade();

        void obterExtremos();
        Cor determinadorCor(Paleta aPaleta, int x, int y);

        Imagem criarimagem(Paleta aPaleta);
};