#ifndef RAFAEL_HPP
#define RAFAEL_HPP

#include <iostream>
#include <stdexcept> // Para lançar exceções

// Template da classe Rafael
template <typename T>
class Rafael
{
    T *arr;       // Ponteiro para os elementos
    int capacity; // Capacidade total
    int current;  // Número de elementos atuais

public:
    // Construtor padrão
    Rafael()
    {
        arr = new T[1]; // Inicializa o array com capacidade 1
        capacity = 1;
        current = 0;
    }

    // Destrutor para liberar memória
    ~Rafael()
    {
        delete[] arr; // Libera a memória alocada
    }

    // Adiciona um elemento no final
    void push(T data)
    {
        if (current == capacity)
        {
            // Redimensiona o array se necessário
            T *temp = new T[2 * capacity];
            for (int i = 0; i < capacity; i++)
            {
                temp[i] = arr[i];
            }
            delete[] arr;
            capacity *= 2;
            arr = temp;
        }
        arr[current] = data;
        current++;
    }

    // Adiciona um elemento em um índice específico
    void push(T data, int index)
    {
        if (index == capacity)
            push(data); // Se o índice for igual à capacidade, adiciona no final
        else
            arr[index] = data;
    }

    // Retorna o elemento em um índice específico
    T get(int index) const
    {
        if (index < current)
            return arr[index];
        throw std::out_of_range("Index out of range");
    }

    // Remove o último elemento
    void pop()
    {
        if (current > 0)
            current--;
    }

    // Retorna o número de elementos no vetor
    int size() const
    {
        return current;
    }

    // Retorna a capacidade do vetor
    int getcapacity() const
    {
        return capacity;
    }

    // Retorna o número de elementos armazenados
    int countElements() const
    {
        return current;
    }

    // Imprime os elementos do vetor
    void print() const
    {
        for (int i = 0; i < current; i++)
        {
            std::cout << arr[i] << " ";
        }
        std::cout << std::endl;
    }

    // Métodos para suportar range-based for
    T *begin()
    {
        return arr; // Retorna ponteiro para o início
    }

    T *end()
    {
        return arr + current; // Retorna ponteiro para o fim
    }

    // Versões const dos métodos begin e end
    const T *begin() const
    {
        return arr;
    }

    const T *end() const
    {
        return arr + current;
    }

    // Operador de indexação para acessar elementos
    T &operator[](int index)
    {
        if (index < 0 || index >= current)
        {
            throw std::out_of_range("Index out of range");
        }
        return arr[index];
    }

    // Operador de indexação para objetos const
    const T &operator[](int index) const
    {
        if (index < 0 || index >= current)
        {
            throw std::out_of_range("Index out of range");
        }
        return arr[index];
    }
};

#endif // RAFAEL_HPP
