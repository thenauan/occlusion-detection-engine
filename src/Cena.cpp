#include "Cena.h"
#include "Objeto.h"
#include "TADVetor.h"
#include <algorithm>
#include <cmath>

namespace Cena {

    const double EPSILON = 1e-9;

    // função auxiliar para ordenar objetos
    int particionarObjetos(TADVetor<Objeto>& objetos, int baixo, int alto) {
        Objeto pivo = objetos[alto];
        int i = (baixo - 1);
        for (int j = baixo; j <= alto - 1; j++) {
            // ordena por Y e depois por ID
            if (objetos[j].y < pivo.y - EPSILON || 
               (std::abs(objetos[j].y - pivo.y) < EPSILON && objetos[j].id < pivo.id)) {
                i++;
                std::swap(objetos[i], objetos[j]);
            }
        }
        std::swap(objetos[i + 1], objetos[alto]);
        return (i + 1);
    }

    // ordena objetos usando quicksort
    void quickSortObjetos(TADVetor<Objeto>& objetos, int baixo, int alto) {
        if (baixo < alto) { 
            int pi = particionarObjetos(objetos, baixo, alto); 
            quickSortObjetos(objetos, baixo, pi - 1); 
            quickSortObjetos(objetos, pi + 1, alto); 
        }
    }

    // função auxiliar para ordenar segmentos
    int particionarSegmentos(TADVetor<SegmentoVisivel>& segmentos, int baixo, int alto) {
        SegmentoVisivel pivo = segmentos[alto];
        int i = (baixo - 1);
        for (int j = baixo; j <= alto - 1; j++) {
            // ordena por ID e depois por início
            if (segmentos[j].idObjeto < pivo.idObjeto || 
               (segmentos[j].idObjeto == pivo.idObjeto && segmentos[j].inicio < pivo.inicio)) {
                i++;
                std::swap(segmentos[i], segmentos[j]);
            }
        }
        std::swap(segmentos[i + 1], segmentos[alto]);
        return (i + 1);
    }

    // ordena segmentos usando quicksort
    void quickSortSegmentos(TADVetor<SegmentoVisivel>& segmentos, int baixo, int alto) {
        if (baixo < alto) { 
            int pi = particionarSegmentos(segmentos, baixo, alto); 
            quickSortSegmentos(segmentos, baixo, pi - 1); 
            quickSortSegmentos(segmentos, pi + 1, alto); 
        }
    }

    // função auxiliar para ordenar intervalos
    int particionarIntervalos(TADVetor<SegmentoVisivel>& intervalos, int baixo, int alto) {
        SegmentoVisivel pivo = intervalos[alto];
        int i = (baixo - 1);
        for (int j = baixo; j <= alto - 1; j++) { 
            if (intervalos[j].inicio < pivo.inicio) { 
                i++; 
                std::swap(intervalos[i], intervalos[j]); 
            } 
        }
        std::swap(intervalos[i + 1], intervalos[alto]);
        return (i + 1);
    }

    // ordena intervalos usando quicksort
    void quickSortIntervalos(TADVetor<SegmentoVisivel>& intervalos, int baixo, int alto) {
        if (baixo < alto) { 
            int pi = particionarIntervalos(intervalos, baixo, alto); 
            quickSortIntervalos(intervalos, baixo, pi - 1); 
            quickSortIntervalos(intervalos, pi + 1, alto); 
        }
    }

    // função principal que gera a cena com segmentos visíveis
    TADVetor<SegmentoVisivel> gerar(TADVetor<Objeto>& objetos, int tempo) {
        TADVetor<SegmentoVisivel> cenaFinal;
        if (objetos.getTamanho() == 0) return cenaFinal;

        // ordena objetos por profundidade (coordenada Y)
        quickSortObjetos(objetos, 0, objetos.getTamanho() - 1);
        
        TADVetor<SegmentoVisivel> intervalosOcluidos;

        // processa cada objeto para determinar visibilidade
        for (int i = 0; i < objetos.getTamanho(); ++i) {
            Objeto& objAtual = objetos[i];
            if ((objAtual.fim - objAtual.inicio) < EPSILON) continue;

            // inicia com o objeto completo visível
            TADVetor<SegmentoVisivel> partesVisiveisDoAtual;
            SegmentoVisivel parteInicial;
            parteInicial.inicio = objAtual.inicio;
            parteInicial.fim = objAtual.fim;
            partesVisiveisDoAtual.adicionar(parteInicial);

            // remove partes ocultas por objetos anteriores
            for (int j = 0; j < intervalosOcluidos.getTamanho(); ++j) {
                SegmentoVisivel& ocluido = intervalosOcluidos[j];
                TADVetor<SegmentoVisivel> novasPartesVisiveis;
                
                for (int k = 0; k < partesVisiveisDoAtual.getTamanho(); ++k) {
                    SegmentoVisivel& parte = partesVisiveisDoAtual[k];
                    double interInicio = std::max(parte.inicio, ocluido.inicio);
                    double interFim = std::min(parte.fim, ocluido.fim);

                    // se não há sobreposição, mantém a parte
                    if (interInicio >= interFim - EPSILON) {
                        novasPartesVisiveis.adicionar(parte);
                        continue;
                    }
                    
                    // divide a parte em segmentos visíveis
                    if (parte.inicio < interInicio - EPSILON) {
                        SegmentoVisivel parteEsquerda;
                        parteEsquerda.inicio = parte.inicio;
                        parteEsquerda.fim = interInicio;
                        novasPartesVisiveis.adicionar(parteEsquerda);
                    }
                    if (parte.fim > interFim + EPSILON) {
                        SegmentoVisivel parteDireita;
                        parteDireita.inicio = interFim;
                        parteDireita.fim = parte.fim;
                        novasPartesVisiveis.adicionar(parteDireita);
                    }
                }
                partesVisiveisDoAtual = novasPartesVisiveis;
            }

            // adiciona partes visíveis à cena final
            for (int j = 0; j < partesVisiveisDoAtual.getTamanho(); ++j) {
                SegmentoVisivel& parteFinal = partesVisiveisDoAtual[j];
                if ((parteFinal.fim - parteFinal.inicio) > EPSILON) {
                    SegmentoVisivel segmentoFinal;
                    segmentoFinal.idObjeto = objAtual.id;
                    segmentoFinal.inicio = parteFinal.inicio;
                    segmentoFinal.fim = parteFinal.fim;
                    cenaFinal.adicionar(segmentoFinal);
                }
            }

            // adiciona objeto atual à lista de oclusores
            SegmentoVisivel novoIntervaloOcluido;
            novoIntervaloOcluido.idObjeto = -1;
            novoIntervaloOcluido.inicio = objAtual.inicio;
            novoIntervaloOcluido.fim = objAtual.fim;
            intervalosOcluidos.adicionar(novoIntervaloOcluido);
            
            // mescla intervalos sobrepostos para eficiência
            if (intervalosOcluidos.getTamanho() > 1) {
                quickSortIntervalos(intervalosOcluidos, 0, intervalosOcluidos.getTamanho() - 1);
                TADVetor<SegmentoVisivel> ocluidosMesclados;
                ocluidosMesclados.adicionar(intervalosOcluidos[0]);
                
                for (int k = 1; k < intervalosOcluidos.getTamanho(); ++k) {
                    SegmentoVisivel& ultimo = ocluidosMesclados[ocluidosMesclados.getTamanho() - 1];
                    SegmentoVisivel& atual = intervalosOcluidos[k];
                    
                    if (atual.inicio < ultimo.fim + EPSILON) {
                        if (atual.fim > ultimo.fim) { 
                            ultimo.fim = atual.fim; 
                        }
                    } else { 
                        ocluidosMesclados.adicionar(atual); 
                    }
                }
                intervalosOcluidos = ocluidosMesclados;
            }
        }
        return cenaFinal;
    }
}