#include <string>
class Terreno{
    private:
        int expoenteN=1;
        int distancia;
        int larguraMapa;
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

        bool lerTerreno(std::string nomeArquivo);
        bool salvarTerreno(std::string nomeArquivo);
};