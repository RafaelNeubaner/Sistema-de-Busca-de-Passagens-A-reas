#ifndef PASSAGEM_HPP
#define PASSAGEM_HPP
#include "Rafael.hpp"
#include <iostream>
#include <string>
#include <fstream>

class Passagem
{
private:
    /* data */
public:
    int id;
    char origem[5];
    char destino[5];
    double preco;
    int seats;
    char chegada[20];
    char saida[20];
    char datain[20];
    char dataout[20];
    int stops;
    int minin;
    int horain;
    int diain;
    int mesin;
    int anoin;
    int minout;
    int horaout;
    int diaout;
    int mesout;
    int anoout;
    int duracao;
    Passagem(/* args */);
    ~Passagem();
    void Print();
    int horatotal();
};

#endif // !PASSAGEM_HPP
