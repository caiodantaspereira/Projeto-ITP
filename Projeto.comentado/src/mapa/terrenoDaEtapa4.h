#include "../imagem/imagem.h"
class Terreno{
    private:
        int expoenteN=1;
        int distancia;
        int larguraMapa;
        int maioraltura=-1; //Coloquei algum numero que só pelas quinas vai ter um maior já que é sempre maior que 0
        int menoraltura=2000; //Coloquei um numero que só pelas quinas vai ter algum menor já que é sempre menor que 648
        float rugosidade;
        void et4_aloca();
        void et4_desaloca();
        int et4_mediadiamante(int x, int y);
        int et4_mediaquadrado(int x, int y);
        void et4_diamantequadrado();
        void et4_repeticao();
    public:
        int **mapa;
        bool **sombras;

        Terreno(int oExpoenteN, float aRugosidade=0.0);
        ~Terreno();

        int et4_obterLargura();
        int et4_obterProfundidade();

        bool et4_lerTerreno(std::string nomeArquivo);
        bool et4_salvarTerreno(std::string nomeArquivo);

        void et4_obterExtremos();
        void et4_normalizador(const Paleta& aPaleta);

        void et4_criadorsombra();
        Imagem et4_criarimagem(Paleta aPaleta);
};