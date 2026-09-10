#ifndef TAD_VETOR_H
#define TAD_VETOR_H

#include <stdexcept>
#include <algorithm>

// vetor dinâmico genérico
template <typename T>
class TADVetor {
private:
    T* dados;
    int capacidade;
    int tamanho;

    // dobra a capacidade do vetor quando necessário
    void redimensionar() {
        capacidade = (capacidade == 0) ? 1 : capacidade * 2;
        T* novosDados = new T[capacidade];
        for (int i = 0; i < tamanho; ++i) {
            novosDados[i] = dados[i];
        }
        delete[] dados;
        dados = novosDados;
    }

public:
    // construtor padrão
    TADVetor() : dados(nullptr), capacidade(0), tamanho(0) {}

    // destrutor
    ~TADVetor() {
        delete[] dados;
    }

    // construtor de cópia
    TADVetor(const TADVetor& outro) : dados(nullptr), capacidade(outro.capacidade), tamanho(outro.tamanho) {
        if (capacidade > 0) {
            dados = new T[capacidade];
            for (int i = 0; i < tamanho; ++i) {
                dados[i] = outro.dados[i];
            }
        }
    }

    // operador de atribuição
    TADVetor& operator=(TADVetor outro) {
        std::swap(dados, outro.dados);
        std::swap(capacidade, outro.capacidade);
        std::swap(tamanho, outro.tamanho);
        return *this;
    }

    // adiciona elemento ao final do vetor
    void adicionar(const T& elemento) {
        if (tamanho == capacidade) {
            redimensionar();
        }
        dados[tamanho++] = elemento;
    }

    // acesso aos elementos por índice
    T& operator[](int indice) {
        if (indice < 0 || indice >= tamanho) {
            throw std::out_of_range("indice fora do intervalo do vetor.");
        }
        return dados[indice];
    }
    
    // retorna o número de elementos
    int getTamanho() const {
        return tamanho;
    }
};

#endif // TAD_VETOR_H