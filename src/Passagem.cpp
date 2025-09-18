#include "Passagens.hpp"
#include <ctime> // Para manipulação de datas e horas

// Construtor da classe Passagem
Passagem::Passagem(/* args */)
{
}

// Destrutor da classe Passagem
Passagem::~Passagem()
{
}

// Função para imprimir os detalhes da passagem
void Passagem::Print()
{
    std::cout << origem << " " << destino << " " << preco << " " << seats << " " << datain << " " << dataout << " " << stops << std::endl;
}

// Função para calcular a duração total da viagem em segundos
int Passagem::horatotal()
{
    std::tm tm_in = {0};
    std::tm tm_out = {0};
    tm_in.tm_year = anoin - 1900;
    tm_in.tm_mon = mesin - 1;
    tm_in.tm_mday = diain;
    tm_in.tm_hour = horain;
    tm_in.tm_min = minin;
    tm_in.tm_sec = 0;
    tm_out.tm_year = anoout - 1900;
    tm_out.tm_mon = mesout - 1;
    tm_out.tm_mday = diaout;
    tm_out.tm_hour = horaout;
    tm_out.tm_min = minout;
    tm_out.tm_sec = 0;
    std::time_t time_in = std::mktime(&tm_in);
    std::time_t time_out = std::mktime(&tm_out);
    int result = std::difftime(time_out, time_in);
    duracao = result;
    return result;
}