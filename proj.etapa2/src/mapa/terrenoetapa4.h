#include "../imagem/imagem.h"
class Terreno{
    private:
        int expoenteN=1;
        int distancia;
        int larguraMapa;
        int maioraltura=-1;
        int menoraltura=2000;
        float rugosidade;
        void ter_aloca();
        void ter_desaloca();
        int mediadiamante(int x, int y);
        int mediaquadrado(int x, int y);
        void diamantequadrado();
        void repeticao();
    public:
        int **mapa;

        Terreno(int oExpoenteN, float aRugosidade=0.0);
        ~Terreno();

        int ter_obterLargura();
        int obterProfundidade();

        void obterExtremos();
        void determinadorlegenda(Paleta aPaleta);

        void sombra(int x, int y);
        Imagem criarimagem(Paleta aPaleta);
};