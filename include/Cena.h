#ifndef CENA_H
#define CENA_H

#include "Objeto.h"
#include "TADVetor.h"

namespace Cena {
    // gera a cena final com segmentos visíveis
    TADVetor<SegmentoVisivel> gerar(TADVetor<Objeto>& objetos, int tempo);

    // ordena os segmentos visíveis pelo id do objeto
    void quickSortSegmentos(TADVetor<SegmentoVisivel>& segmentos, int baixo, int alto);
}

#endif // CENA_H