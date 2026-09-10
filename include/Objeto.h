#ifndef OBJETO_H
#define OBJETO_H

// representa um objeto na cena
struct Objeto {
    int id;
    double x, y;
    double largura;
    double inicio, fim; // limites do objeto no eixo x

    // atualiza a posição e recalcula os limites
    void atualizaPosicao(double novoX, double novoY) {
        x = novoX;
        y = novoY;
        inicio = x - largura / 2.0;
        fim = x + largura / 2.0;
    }
};

// representa um segmento visível de um objeto
struct SegmentoVisivel {
    int idObjeto;
    double inicio, fim;
};

#endif // OBJETO_H