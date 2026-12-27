> 🇺🇸 **English:** [Read this README in English](README.md)

# Sistema de Detecção de Oclusão em Cenas 1D/2D

Trabalho Prático desenvolvido para a disciplina de **Estruturas de Dados** do Departamento de Ciência da Computação da **Universidade Federal de Minas Gerais (DCC/UFMG)**.

---

## 📌 Visão Geral do Projeto
O objetivo do projeto é implementar um motor de renderização simplificado capaz de identificar e descartar objetos oclusos (escondidos) ao longo do eixo de visualização. No modelo abordado, objetos são definidos como segmentos de reta paralelos ao eixo X com profundidade mapeada no eixo Y. 

O sistema processa comandos para inserção de objetos, movimentações temporais e cálculo das cenas resultantes, emitindo como saída exclusivamente os intervalos que permanecem visíveis ao observador.

Conforme os requisitos da disciplina, todo o sistema foi desenvolvido **sem o uso de estruturas prontas da STL** (como `std::vector`, `std::list`), exigindo a concepção e implementação manual de Tipos Abstratos de Dados (TADs) com alocação e gerência dinâmica de memória.

---

## 🏗️ Estrutura e Decisões de Implementação

* **TADVetor (`TADVetor.h`)**: Vetor dinâmico genérico implementado via *C++ templates*, com fator de crescimento dinâmico amortizado $O(1)$ e adesão estrita à **Rule of Three** (construtor de cópia, operador de atribuição e destrutor explícitos) para assegurar o ciclo de vida e a liberação de memória.
* **Entidades (`Objeto.h`)**: Define os tipos de dados para os objetos da cena (coordenadas de centro, largura e limites no eixo X) e para os segmentos visíveis calculados.
* **Motor Geométrico (`Cena.h` / `Cena.cpp`)**:
  1. **Ordenação por Profundidade:** Ordena os objetos com base na profundidade ($Y$) utilizando o algoritmo **QuickSort**.
  2. **Processamento Incremental:** Varre os elementos do mais distante ao mais próximo, mantendo e fundindo uma lista dinâmica de intervalos já ocluídos.
  3. **Subtração de Intervalos:** Calcula as porções visíveis de cada objeto descontando os trechos cobertos por oclusores já registrados.
* **Robustez e Precisão Numérica:** Emprego de uma tolerância `EPSILON` ($10^{-9}$) em operações com ponto flutuante para contornar imprecisões inerentes ao padrão IEEE-754 em comparações geométricas.

---

## ⏱️ Análise de Complexidade

* **Inserção de Objeto:** Amortizado $O(1)$.
* **Movimentação (`M`):** $O(N)$, devido à busca linear pelo identificador do objeto.
* **Geração de Cena (`C`):** $O(N^2)$ no pior caso, onde $N$ é a quantidade de objetos em cena. O cálculo de intersecção incremental com a lista de intervalos ocluídos domina o custo assintótico da ordenação ($O(N \log N)$).
* **Espaço:** $O(N)$, correspondente ao armazenamento dos objetos e vetores auxiliares de intervalos da cena.

---

## 📊 Análise Experimental: Estratégia de Ordenação
O projeto avaliou empiricamente o compromisso (*trade-off*) entre duas políticas de ordenação:
1. **Reordenação Imediata (Limiar 0):** Ordenar o vetor a cada evento de movimentação.
2. **Ordenação Sob Demanda (Limiar $\infty$):** Ordenar o vetor de objetos unicamente quando o comando de geração de cena for invocado.

**Resultado:** A estratégia sob demanda reduziu o número de ordenações de mais de 2.000 chamadas para apenas 50 durante as cargas de teste com 2.000 movimentações, comprovando experimentalmente a eliminação de sobrecargas redundantes e validando a curva quadrática $O(N^2)$ de tempo de execução.

---

## 🚀 Compilação e Execução

O projeto inclui um `Makefile` configurado para compilação em padrão **C++11**:

```bash
# Compilar o código e gerar os binários
make all

# Executar redirecionando um arquivo de entrada de testes
./bin/tp1.out < caminhos/teste.txt
```
