#ifndef AVL_HPP
#include "Passagens.hpp"
// C++ Program to Implement AVL Tree
#include <algorithm>
#include <iostream>
using namespace std;

bool operator == (Passagem p1, Passagem p2){
    bool teste = p1.id == p2.id;    
    return teste;
}

// Template class representing a node in the AVL tree
template <typename T>
class AVLNode
{
public:
    Rafael<int> index; // Vetor para armazenar índices
    T key;             // O valor do nó
    AVLNode *left;     // Ponteiro para o filho esquerdo
    AVLNode *right;    // Ponteiro para o filho direito
    int height;        // Altura do nó na árvore

    // Construtor para inicializar um nó com uma chave e índice
    AVLNode(T k, int i)
        : key(k), left(nullptr), right(nullptr), height(1)
    {
        index.push(i);
    }
};

// Template class representing the AVL tree
template <typename T>
class AVLTree
{
private:
    // Ponteiro para a raiz da árvore
    AVLNode<T> *root;

    // Função para obter a altura de um nó
    int height(AVLNode<T> *node)
    {
        if (node == nullptr)
            return 0;
        return node->height;
    }

    // Função para obter o fator de balanceamento de um nó
    int balanceFactor(AVLNode<T> *node)
    {
        if (node == nullptr)
            return 0;
        return height(node->left) - height(node->right);
    }

    // Função para realizar uma rotação à direita em uma subárvore
    AVLNode<T> *rightRotate(AVLNode<T> *y)
    {
        AVLNode<T> *x = y->left;
        AVLNode<T> *T2 = x->right;

        // Realizar rotação
        x->right = y;
        y->left = T2;

        // Atualizar alturas
        y->height = max(height(y->left), height(y->right)) + 1;
        x->height = max(height(x->left), height(x->right)) + 1;

        // Retornar nova raiz
        return x;
    }

    // Função para realizar uma rotação à esquerda em uma subárvore
    AVLNode<T> *leftRotate(AVLNode<T> *x)
    {
        AVLNode<T> *y = x->right;
        AVLNode<T> *T2 = y->left;

        y->left = x;
        x->right = T2;

        // Atualizar alturas
        x->height = max(height(x->left), height(x->right)) + 1;
        y->height = max(height(y->left), height(y->right)) + 1;

        // Retornar nova raiz
        return y;
    }

    // Função para inserir uma nova chave na subárvore
    AVLNode<T> *insert(AVLNode<T> *node, T key, int index)
    {
        // Realizar a inserção padrão de BST
        if (node == nullptr)
            return new AVLNode<T>(key, index);

        if (key < node->key)
        {
            node->left = insert(node->left, key, index);
        }
        else if (key > node->key)
        {
            node->right = insert(node->right, key, index);
        }
        else
        {
            // Chave duplicada encontrada, adicionar o índice ao vetor
            node->index.push(index);
            return node;
        }

        // Atualizar altura do nó ancestral
        node->height = 1 + max(height(node->left),
                               height(node->right));

        // Obter o fator de balanceamento do nó ancestral
        int balance = balanceFactor(node);

        // Casos de balanceamento

        // Caso Left Left
        if (balance > 1 && key < node->left->key)
            return rightRotate(node);

        // Caso Right Right
        if (balance < -1 && key > node->right->key)
            return leftRotate(node);

        // Caso Left Right
        if (balance > 1 && key > node->left->key)
        {
            node->left = leftRotate(node->left);
            return rightRotate(node);
        }

        // Caso Right Left
        if (balance < -1 && key < node->right->key)
        {
            node->right = rightRotate(node->right);
            return leftRotate(node);
        }

        return node;
    }

    // Função para encontrar o nó com o menor valor de chave
    AVLNode<T> *minValueNode(AVLNode<T> *node)
    {
        AVLNode<T> *current = node;
        while (current->left != nullptr)
            current = current->left;
        return current;
    }

    // Função para deletar uma chave da subárvore
    AVLNode<T> *deleteNode(AVLNode<T> *root, T key)
    {
        // Realizar a exclusão padrão de BST
        if (root == nullptr)
            return root;

        if (key < root->key)
            root->left = deleteNode(root->left, key);
        else if (key > root->key)
            root->right = deleteNode(root->right, key);
        else
        {
            // Nó com um filho ou nenhum
            if ((root->left == nullptr) || (root->right == nullptr))
            {
                AVLNode<T> *temp = root->left ? root->left : root->right;
                if (temp == nullptr)
                {
                    temp = root;
                    root = nullptr;
                }
                else
                    *root = *temp;
                delete temp;
            }
            else
            {

                AVLNode<T> *temp = minValueNode(root->right);
                root->key = temp->key;
                root->right = deleteNode(root->right, temp->key);
            }
        }

        if (root == nullptr)
            return root;

        // Atualizar altura do nó atual
        root->height = 1 + max(height(root->left),
                               height(root->right));

        // Obter o fator de balanceamento do nó atual
        int balance = balanceFactor(root);

        // Casos de balanceamento

        // Caso Left Left
        if (balance > 1 && balanceFactor(root->left) >= 0)
            return rightRotate(root);

        // Caso Left Right
        if (balance > 1 && balanceFactor(root->left) < 0)
        {
            root->left = leftRotate(root->left);
            return rightRotate(root);
        }

        // Caso Right Right
        if (balance < -1 && balanceFactor(root->right) <= 0)
            return leftRotate(root);

        // Caso Right Left
        if (balance < -1 && balanceFactor(root->right) > 0)
        {
            root->right = rightRotate(root->right);
            return leftRotate(root);
        }

        return root;
    }

    // Função para realizar a travessia in-order
    void inorder(AVLNode<T> *root)
    {
        if (root != nullptr)
        {
            inorder(root->left);
            cout << "Key: " << root->key << ", Indices: ";
            for (int i = 0; i < root->index.size(); i++)
            {
                cout << root->index[i] << " ";
            }
            cout << endl;
            inorder(root->right);
        }
    }

    // Função para buscar uma chave na subárvore
    AVLNode<T> *search(AVLNode<T> *root, T key)
    {
        if (root == nullptr)
            return nullptr;
        if (root->key == key)
        {
            return root;
        }
        if (key < root->key)
            return search(root->left, key);
        return search(root->right, key);
    }

    void collectCheaperPassages(AVLNode<T> *node, Rafael<Passagem> &temp, T maxValue, Passagem *passagens)
    {
        if (node == nullptr)
            return;

        // Traversal in-order (primeiro os menores valores)
        collectCheaperPassages(node->left, temp, maxValue, passagens);

        // Se o valor do nó for menor que o predicado, adiciona ao vetor
        if (node->key <= maxValue)
        {
            for (int i = 0; i < node->index.size(); i++)
            {
                // Para cada índice associado, cria uma instância de Passagens
                temp.push(passagens[node->index[i]]);
            }
        }

        collectCheaperPassages(node->right, temp, maxValue, passagens);
    }

    void collectMoreExpensivePassages(AVLNode<T> *node, Rafael<Passagem> &temp, T minValue, Passagem *passagens)
    {
        if (node == nullptr)
            return;

        // Traversal in-order (primeiro os menores valores)
        collectMoreExpensivePassages(node->left, temp, minValue, passagens);

        // Se o valor do nó for maior ou igual ao predicado, adiciona ao vetor
        if (node->key >= minValue)
        {
            for (int i = 0; i < node->index.size(); i++)
            {
                // Para cada índice associado, cria uma instância de Passagens
                temp.push(passagens[node->index[i]]);
            }
        }

        collectMoreExpensivePassages(node->right, temp, minValue, passagens);
    }
    

public:
    // Construtor para inicializar a árvore AVL
    AVLTree()
        : root(nullptr)
    {
    }

    // Função para inserir uma chave na árvore AVL
    void insere(T key, int index) { root = insert(root, key, index); }

    // Função para remover uma chave da árvore AVL
    void remove(T key) { root = deleteNode(root, key); }

    // Função para buscar uma chave na árvore AVL
    AVLNode<T> *searche(T key) { return search(root, key); }

    void getCheaperPassages(Rafael<Passagem> &temp, double maxValue, Passagem *passagens)
    {
        collectCheaperPassages(root, temp, maxValue, passagens);
    }

    void getMoreExpensivePassages(Rafael<Passagem> &temp, double minValue, Passagem *passagens)
    {
        collectMoreExpensivePassages(root, temp, minValue, passagens);
    }

    // Função para imprimir a travessia in-order da árvore AVL
    void printInorder()
    {
        inorder(root);
        cout << endl;
    }
};

#endif // AVL_HPP
