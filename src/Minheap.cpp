#include "Minheap.hpp"

// Construtor do MinHeap
MinHeap::MinHeap() {}
MinHeap::MinHeap(int capacidade)
    : capacidade(capacidade), tamanho(0)
{
    heap = new Passagem[capacidade]; // Alocação dinâmica do array
}

// Destrutor do MinHeap
MinHeap::~MinHeap()
{
    delete[] heap; // Libera a memória alocada dinamicamente
}

// Função para obter o índice do pai
int MinHeap::pai(int i)
{
    return (i - 1) / 2;
}

// Função para obter o índice do filho à esquerda
int MinHeap::filhoEsquerdo(int i)
{
    return 2 * i + 1;
}

// Função para obter o índice do filho à direita
int MinHeap::filhoDireito(int i)
{
    return 2 * i + 2;
}

// Função para trocar dois elementos no heap
void MinHeap::troca(int i, int j)
{
    Passagem temp = heap[i];
    heap[i] = heap[j];
    heap[j] = temp;
}

// Função para organizar o heap para cima (up-heap)
void MinHeap::subirpds(int i)
{
    while (i > 0 && pds(heap[i], heap[pai(i)]))
    {
        troca(i, pai(i));
        i = pai(i);
    }
}
void MinHeap::subirpsd(int i)
{
    while (i > 0 && psd(heap[i], heap[pai(i)]))
    {
        troca(i, pai(i));
        i = pai(i);
    }
}
void MinHeap::subirdps(int i)
{
    while (i > 0 && dps(heap[i], heap[pai(i)]))
    {
        troca(i, pai(i));
        i = pai(i);
    }
}

void MinHeap::subirdsp(int i)
{
    while (i > 0 && dsp(heap[i], heap[pai(i)]))
    {
        troca(i, pai(i));
        i = pai(i);
    }
}

void MinHeap::subirspd(int i)
{
    while (i > 0 && spd(heap[i], heap[pai(i)]))
    {
        troca(i, pai(i));
        i = pai(i);
    }
}

void MinHeap::subirsdp(int i)
{
    while (i > 0 && sdp(heap[i], heap[pai(i)]))
    {
        troca(i, pai(i));
        i = pai(i);
    }
}

// Função para organizar o heap para baixo (down-heap)
void MinHeap::descerpds(int i)
{
    int menor = i;
    int esquerdo = filhoEsquerdo(i);
    int direito = filhoDireito(i);

    // Verifica o filho à esquerda
    if (esquerdo < tamanho && pds(heap[esquerdo], heap[menor]))
    {
        menor = esquerdo;
    }

    // Verifica o filho à direita
    if (direito < tamanho && pds(heap[direito], heap[menor]))
    {
        menor = direito;
    }

    // Se o menor elemento não for o pai, troca e continua descendo
    if (menor != i)
    {
        troca(i, menor);
        descerpds(menor);
    }
}
void MinHeap::descerdsp(int i)
{
    int menor = i;
    int esquerdo = filhoEsquerdo(i);
    int direito = filhoDireito(i);

    // Verifica o filho à esquerda
    if (esquerdo < tamanho && dsp(heap[esquerdo], heap[menor]))
    {
        menor = esquerdo;
    }

    // Verifica o filho à direita
    if (direito < tamanho && dsp(heap[direito], heap[menor]))
    {
        menor = direito;
    }

    // Se o menor elemento não for o pai, troca e continua descendo
    if (menor != i)
    {
        troca(i, menor);
        descerdsp(menor);
    }
}

void MinHeap::descerpsd(int i)
{
    int menor = i;
    int esquerdo = filhoEsquerdo(i);
    int direito = filhoDireito(i);

    // Verifica o filho à esquerda
    if (esquerdo < tamanho && psd(heap[esquerdo], heap[menor]))
    {
        menor = esquerdo;
    }

    // Verifica o filho à direita
    if (direito < tamanho && psd(heap[direito], heap[menor]))
    {
        menor = direito;
    }

    // Se o menor elemento não for o pai, troca e continua descendo
    if (menor != i)
    {
        troca(i, menor);
        descerpsd(menor);
    }
}

void MinHeap::descerdps(int i)
{
    int menor = i;
    int esquerdo = filhoEsquerdo(i);
    int direito = filhoDireito(i);

    // Verifica o filho à esquerda
    if (esquerdo < tamanho && dps(heap[esquerdo], heap[menor]))
    {
        menor = esquerdo;
    }

    // Verifica o filho à direita
    if (direito < tamanho && dps(heap[direito], heap[menor]))
    {
        menor = direito;
    }

    // Se o menor elemento não for o pai, troca e continua descendo
    if (menor != i)
    {
        troca(i, menor);
        descerdps(menor);
    }
}

void MinHeap::descerspd(int i)
{
    int menor = i;
    int esquerdo = filhoEsquerdo(i);
    int direito = filhoDireito(i);

    // Verifica o filho à esquerda
    if (esquerdo < tamanho && spd(heap[esquerdo], heap[menor]))
    {
        menor = esquerdo;
    }

    // Verifica o filho à direita
    if (direito < tamanho && spd(heap[direito], heap[menor]))
    {
        menor = direito;
    }

    // Se o menor elemento não for o pai, troca e continua descendo
    if (menor != i)
    {
        troca(i, menor);
        descerspd(menor);
    }
}

void MinHeap::descersdp(int i)
{
    int menor = i;
    int esquerdo = filhoEsquerdo(i);
    int direito = filhoDireito(i);

    // Verifica o filho à esquerda
    if (esquerdo < tamanho && sdp(heap[esquerdo], heap[menor]))
    {
        menor = esquerdo;
    }

    // Verifica o filho à direita
    if (direito < tamanho && sdp(heap[direito], heap[menor]))
    {
        menor = direito;
    }

    // Se o menor elemento não for o pai, troca e continua descendo
    if (menor != i)
    {
        troca(i, menor);
        descersdp(menor);
    }
}

// Função para comparar dois Passagems (baseado em hora de chegada)
bool MinHeap::pds(const Passagem &a, const Passagem &b)
{
    if(a.preco != b.preco)
        return a.preco < b.preco;
    if(a.duracao != b.duracao)
        return a.duracao < b.duracao;
    return a.stops < b.stops;
}

bool MinHeap::psd(const Passagem &a, const Passagem &b)
{
    if(a.preco != b.preco)
        return a.preco < b.preco;
    if(a.stops != b.stops)
        return a.stops < b.stops;
    return a.duracao < b.duracao;
}

bool MinHeap::dsp(const Passagem &p1, const Passagem &p2)
{
    if (p1.duracao != p2.duracao)
        return p1.duracao < p2.duracao;
    if (p1.stops != p2.stops)
        return p1.stops < p2.stops;
    return p1.preco < p2.preco;
}

bool MinHeap::dps(const Passagem &p1, const Passagem &p2)
{
    if (p1.duracao != p2.duracao)
        return p1.duracao < p2.duracao;
    if (p1.preco != p2.preco)
        return p1.preco < p2.preco;
    return p1.stops < p2.stops;
}

bool MinHeap::spd(const Passagem &p1, const Passagem &p2)
{
    if (p1.stops != p2.stops)
        return p1.stops < p2.stops;
    if (p1.preco != p2.preco)
        return p1.preco < p2.preco;
    return p1.duracao < p2.duracao;
}

bool MinHeap::sdp(const Passagem &p1, const Passagem &p2)
{
    if (p1.stops != p2.stops)
        return p1.stops < p2.stops;
    if (p1.duracao != p2.duracao)
        return p1.duracao < p2.duracao;
    return p1.preco < p2.preco;
}

// Função para redimensionar o heap
void MinHeap::redimensionar()
{
    int novaCapacidade = (capacidade * (3 / 2)); // aumenta a capacidade
    Passagem *novoHeap = new Passagem[novaCapacidade];

    for (int i = 0; i < tamanho; i++)
    {
        novoHeap[i] = heap[i];
    }

    heap = novoHeap;
    delete[] heap; // Libera a memória antiga
    capacidade = novaCapacidade;
}

// Função para inserir um Passagem no heap
void MinHeap::inserir(Passagem p, std::string ord)
{
    if (tamanho >= capacidade)
    {
        redimensionar(); // Redimensiona o heap se necessário
    }
    heap[tamanho] = p;
    if (ord == "pds")
    {
        subirpds(tamanho);
    }
    else if (ord == "psd")
    {
        subirpsd(tamanho);
    }
    else if (ord == "dps")
    {
        subirdps(tamanho);
    }
    else if (ord == "dsp")
    {
        subirdsp(tamanho);
    }
    else if (ord == "spd")
    {
        subirspd(tamanho);
    }
    else if (ord == "sdp")
    {
        subirsdp(tamanho);
    }
    tamanho++;
}

// Função para remover o Passagem com maior prioridade
Passagem MinHeap::remover(std::string ord)
{

    Passagem raiz = heap[0];
    heap[0] = heap[tamanho - 1];
    tamanho--;
    if (ord == "pds")
    {
        descerpds(0);
    }
    else if (ord == "psd")
    {
        descerpsd(0);
    }
    else if (ord == "dps")
    {
        descerdps(0);
    }
    else if (ord == "dsp")
    {
        descerdsp(0);
    }
    else if (ord == "spd")
    {
        descerspd(0);
    }
    else if (ord == "sdp")
    {
        descersdp(0);
    }
    return raiz;
}

// Função para verificar se o heap está vazio
bool MinHeap::vazio() const
{
    return tamanho == 0;
}
