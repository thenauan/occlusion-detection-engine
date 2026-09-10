#include <iostream>
#include <string>
#include <iomanip>
#include "Objeto.h"
#include "TADVetor.h"
#include "Cena.h"

int main() {
    std::ios_base::sync_with_stdio(false);
    std::cin.tie(NULL);

    TADVetor<Objeto> todosObjetos;
    char tipoComando;

    // processa comandos de entrada
    while (std::cin >> tipoComando) {
        if (tipoComando == '0' || tipoComando == 'O') {
            // adiciona novo objeto
            Objeto novoObjeto;
            std::cin >> novoObjeto.id >> novoObjeto.x >> novoObjeto.y >> novoObjeto.largura;
            novoObjeto.inicio = novoObjeto.x - novoObjeto.largura / 2.0;
            novoObjeto.fim = novoObjeto.x + novoObjeto.largura / 2.0;
            todosObjetos.adicionar(novoObjeto);

        } else if (tipoComando == 'M') {
            // move objeto existente
            int tempo, idObjeto;
            double novoX, novoY;
            std::cin >> tempo >> idObjeto >> novoX >> novoY;
            for (int i = 0; i < todosObjetos.getTamanho(); ++i) {
                if (todosObjetos[i].id == idObjeto) {
                    todosObjetos[i].atualizaPosicao(novoX, novoY);
                    break;
                }
            }

        } else if (tipoComando == 'C') {
            // gera e exibe a cena
            int tempo;
            std::cin >> tempo;
            
            TADVetor<Objeto> objetosParaCena;
            for(int i = 0; i < todosObjetos.getTamanho(); ++i) {
                objetosParaCena.adicionar(todosObjetos[i]);
            }

            TADVetor<SegmentoVisivel> cenaResultante = Cena::gerar(objetosParaCena, tempo);
            
            // ordena segmentos para saída
            if (cenaResultante.getTamanho() > 1) {
                Cena::quickSortSegmentos(cenaResultante, 0, cenaResultante.getTamanho() - 1);
            }
            
            // exibe segmentos visíveis
            for (int i = 0; i < cenaResultante.getTamanho(); ++i) {
                std::cout << "S " << tempo << " " << cenaResultante[i].idObjeto
                          << " " << std::fixed << std::setprecision(2) 
                          << cenaResultante[i].inicio << " " << cenaResultante[i].fim << "\n";
            }
        }
    }
    return 0;
}