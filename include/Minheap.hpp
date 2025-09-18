#ifndef FILA_HPP
#define FILA_HPP
#include "Passagens.hpp"

class MinHeap
{
public:
    Passagem *heap; // Ponteiro para o array de Passagems no heap de memória
    int capacidade; // Capacidade máxima do heap
    int tamanho;    // Número atual de elementos no heap

    // Funções auxiliares
    int pai(int i);
    int filhoEsquerdo(int i);
    int filhoDireito(int i);
    void troca(int i, int j);
    void subirpds(int i); // função para subir o Passagem na fila
    void subirpsd(int i); // função para subir o Passagem na fila utilizando compsaração 2
    void subirdps(int i); // função para subir o Passagem na fila utilizando compsaração 2
    void subirdsp(int i);
    void subirspd(int i);
    void subirsdp(int i);
    void descerpds(int i); // função para descer o Passagem na fila                                    // função para descer o Passagem na fila utilizando comparação 2
    void descerpsd(int i); // função para descer o Passagem na fila utilizando comparação 2
    void descerdps(int i); // função para descer o Passagem na fila utilizando comparação 2
    void descerdsp(int i);
    void descerspd(int i);
    void descersdp(int i);
    bool pds(const Passagem &p1, const Passagem &p2); // função para comparar dois Passagems de acordo com data e hora
    bool psd(const Passagem &p1, const Passagem &p2); // função para comparar dois Passagems de acordo com o id
    bool dps(const Passagem &p1, const Passagem &p2); // função para comparar dois Passagems de acordo com o id
    bool dsp(const Passagem &p1, const Passagem &p2); // função para comparar dois Passagems de acordo com o id
    bool spd(const Passagem &p1, const Passagem &p2);
    bool sdp(const Passagem &p1, const Passagem &p2);
    void redimensionar();

    // Construtor e destrutor
    MinHeap(int capacidade);
    MinHeap();
    ~MinHeap();

    // Operações principais
    void inserir(Passagem p, std::string ord); // função para inserir um Passagem na fila utilizando comparação 1 // função para inserir um Passagem na fila utilizando comparação 2
    Passagem remover(std::string ord);       // função para remover um Passagem da fila utilizando comparação 1      // função para remover um Passagem da fila utilizando comparação 2
    bool vazio() const;       // função para verificar se a fila está vazia
};

#endif