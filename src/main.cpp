#include "Passagens.hpp"
#include "Minheap.hpp"
#include "AVL.hpp"
#include <string.h>
#include <ctime>

using namespace std;

// Estrutura para armazenar os componentes de cada predicado
struct Predicate
{
    char trigram[4];          // Nome do trigram (3 letras + '\0')
    char operator_bin[3];     // Operador binário (ex.: >=, ==)
    int numeric_value;        // Valor numérico, se aplicável
    std::string string_value; // Valor string, se aplicável
    bool is_numeric;          // Flag para indicar se o valor é numérico
};

// Função para verificar se um caractere é um operador binário
bool isOperatorChar(char c)
{
    return c == '>' || c == '<' || c == '=' || c == '!';
}

// Função para analisar os predicados da string
Rafael<Predicate> parsePredicates(const std::string &input)
{
    Rafael<Predicate> predicates; // Vetor para armazenar os predicados
    size_t i = 0;                 // Índice para percorrer a string

    while (i < input.size())
    {
        // Procurar por um trigram (3 letras consecutivas)
        if (std::isalpha(input[i]) && std::isalpha(input[i + 1]) && std::isalpha(input[i + 2]))
        {
            Predicate pred;
            pred.trigram[0] = input[i];
            pred.trigram[1] = input[i + 1];
            pred.trigram[2] = input[i + 2];
            pred.trigram[3] = '\0';
            i += 3;

            // Encontrar o operador binário (ex.: ==, >=, <=, !=)
            int op_idx = 0;
            while (isOperatorChar(input[i]) && op_idx < 2)
            {
                pred.operator_bin[op_idx++] = input[i++];
            }
            pred.operator_bin[op_idx] = '\0';

            // Ler o valor (numérico ou string)
            if (std::isdigit(input[i]))
            {
                pred.is_numeric = true;
                pred.numeric_value = 0;
                while (std::isdigit(input[i]))
                {
                    pred.numeric_value = pred.numeric_value * 10 + (input[i] - '0');
                    i++;
                }
            }
            else if (std::isalpha(input[i]))
            {
                pred.is_numeric = false;
                pred.string_value.clear();
                while (std::isalpha(input[i]))
                {
                    pred.string_value += input[i++];
                }
            }

            // Adicionar o predicado ao vetor
            predicates.push(pred);
        }
        else
        {
            i++;
        }
    }

    return predicates;
}

int main(int argc, char const *argv[])
{
    std::ifstream arquivo("arquivo.txt");
    int qtd;
    int npesq;
    AVLTree<string> origem;
    AVLTree<string> destino;
    AVLTree<double> preco;
    AVLTree<int> seats;
    AVLTree<string> datain;
    AVLTree<string> dataout;
    AVLTree<int> stops;
    AVLTree<double> duracao;
    arquivo >> qtd;
    Passagem passagens[qtd];
    for (int i = 0; i < qtd; i++)
    {
        passagens[i].id = i;
        arquivo >> passagens[i].origem;
        arquivo >> passagens[i].destino;
        arquivo >> passagens[i].preco;
        arquivo >> passagens[i].seats;
        arquivo >> passagens[i].datain;
        arquivo >> passagens[i].dataout;
        arquivo >> passagens[i].stops;
        for (size_t j = 0; j < 20; j++)
        {
            passagens[i].chegada[j] = passagens[i].datain[j];
        }
        for (size_t j = 0; j < 20; j++)
        {
            passagens[i].saida[j] = passagens[i].dataout[j];
        }
        passagens[i].anoin = stoi(strtok(passagens[i].datain, "-"));
        passagens[i].mesin = stoi(strtok(NULL, "-"));
        passagens[i].diain = stoi(strtok(NULL, "T"));
        passagens[i].horain = stoi(strtok(NULL, ":"));
        passagens[i].minin = stoi(strtok(NULL, ":"));
        passagens[i].anoout = stoi(strtok(passagens[i].dataout, "-"));
        passagens[i].mesout = stoi(strtok(NULL, "-"));
        passagens[i].diaout = stoi(strtok(NULL, "T"));
        passagens[i].horaout = stoi(strtok(NULL, ":"));
        passagens[i].minout = stoi(strtok(NULL, ":"));
        passagens[i].horatotal();
        origem.insere(passagens[i].origem, i);
        destino.insere(passagens[i].destino, i);
        preco.insere(passagens[i].preco, i);
        seats.insere(passagens[i].seats, i);
        datain.insere(passagens[i].datain, i);
        dataout.insere(passagens[i].dataout, i);
        stops.insere(passagens[i].stops, i);
        duracao.insere(passagens[i].duracao, i);
    }    
    arquivo >> npesq;
    string *pesq[npesq];
    int count = 0;
    while (count != npesq)
    {
        Rafael<Passagem> temp;
        Rafael<Passagem> temp2;
        Rafael<Passagem> temp3;
        string linha;
        int npassagens;
        string ord;
        string org;
        string dst;
        int stop;
        double prc;
        double dur;
        char c;
        arquivo >> npassagens;
        arquivo >> ord;
        getline(arquivo, linha, '\n');
        string comandos = linha;
        Rafael<Predicate> predicates = parsePredicates(linha);
        int first = 1;
        for (const auto &pred : predicates)
        {
            string command = pred.trigram;
            string operator_bin = pred.operator_bin;
            string value = pred.string_value;
            if (command == "org")
            {
                AVLNode<string> *node = origem.searche(value);
                for (size_t i = 0; i < node->index.size(); i++)
                {
                    temp.push(passagens[node->index[i]]);
                }
            }
            else if (command == "dst")
            {
                AVLNode<string> *node = destino.searche(value);
                for (size_t i = 0; i < node->index.size(); i++)
                {
                    temp.push(passagens[node->index[i]]);
                }
            }
            else if (command == "prc")
            {
                if (operator_bin == "<=")
                {
                    preco.getCheaperPassages(temp, pred.numeric_value, passagens);
                }
                else if (operator_bin == ">=")
                {
                    preco.getMoreExpensivePassages(temp, pred.numeric_value, passagens);
                }
                else if (operator_bin == "==")
                {
                    AVLNode<double> *node = preco.searche(pred.numeric_value);
                    for (size_t i = 0; i < node->index.size(); i++)
                    {
                        temp.push(passagens[node->index[i]]);
                    }
                }
            }
            else if (command == "sea")
            {
                if (operator_bin == "<=")
                {
                    seats.getCheaperPassages(temp, pred.numeric_value, passagens);
                }
                else if (operator_bin == ">=")
                {
                    seats.getMoreExpensivePassages(temp, pred.numeric_value, passagens);
                }
                else if (operator_bin == "==")
                {
                    AVLNode<int> *node = seats.searche(pred.numeric_value);
                    for (size_t i = 0; i < node->index.size(); i++)
                    {
                        temp.push(passagens[node->index[i]]);
                    }
                }
            }
            else if (command == "dep")
            {
            }
            else if (command == "arr")
            {
                /* code */
            }
            else if (command == "sto")
            {
                if (operator_bin == "<=")
                {
                    stops.getCheaperPassages(temp, pred.numeric_value, passagens);
                }
                else if (operator_bin == ">=")
                {
                    stops.getMoreExpensivePassages(temp, pred.numeric_value, passagens);
                }
                else if (operator_bin == "==")
                {
                    AVLNode<int> *node = stops.searche(pred.numeric_value);
                    for (size_t i = 0; i < node->index.size(); i++)
                    {
                        temp.push(passagens[node->index[i]]);
                    }
                }
            }
            else if (command == "dur")
            {
                if (operator_bin == "<=")
                {
                    duracao.getCheaperPassages(temp, pred.numeric_value, passagens);
                }
                else if (operator_bin == ">=")
                {
                    duracao.getMoreExpensivePassages(temp, pred.numeric_value, passagens);
                }
                else if (operator_bin == "==")
                {
                    AVLNode<double> *node = duracao.searche(pred.numeric_value);
                    for (size_t i = 0; i < node->index.size(); i++)
                    {
                        temp.push(passagens[node->index[i]]);
                    }
                }
            }
            int index = temp.size();
            int index2 = temp2.size();
            if(first == 1) 
                {for (size_t i = 0; i < index; i++)
                {
                    temp2.push(temp[i]);
                    first = 0;
                }
                for (size_t i = 0; i < index; i++)
                {
                    temp.pop();
                }
                
                }
            else{
                    for (size_t i = 0; i < index; i++)
                    {
                        for (size_t j = 0; j < index2; j++)
                        {
                            if (temp[i]== temp2[j])
                            {
                                temp3.push(temp[i]);
                            }
                        }
                        
                    }
                    for (size_t i = 0; i < index; i++)
                    {
                        temp.pop();
                    }
                    for (size_t i = 0; i < index2; i++)
                    {
                        temp2.pop();
                    }
                    int index3 = temp3.size();
                    for (size_t i = 0; i < index3; i++)
                    {
                        temp2.push(temp3[i]);
                    }
                    for (size_t i = 0; i < index3; i++)
                    {
                        temp3.pop();
                    }
                }
        }
        MinHeap heap(temp2.size());
        for (size_t i = 0; i < temp2.size(); i++)
        {
            heap.inserir(temp2[i], ord);
        }
        for (size_t i = 0; i < temp2.size(); i++)
        {
            temp2.pop();
        }
        cout << npassagens << " " << ord << comandos << endl;
        for (int i = 0; i < npassagens; i++)
        {
            Passagem p = heap.remover(ord);
            cout << p.origem << " " << p.destino << " " << p.preco << " " << p.seats << " " << p.chegada << " " << p.saida << " " << p.stops << endl;
        }
        for (size_t i = 0; i < heap.tamanho; i++)
        {
            heap.remover(ord);
        }

        count++;
    }

    return 0;
}