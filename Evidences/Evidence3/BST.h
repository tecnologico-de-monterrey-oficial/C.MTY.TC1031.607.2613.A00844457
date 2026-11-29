// Allison Charlize Arriaza Chachagua
//A00844457
#ifndef BST_H
#define BST_H
#include <iostream>
#include <string>
#include <vector>
#include "NodeT.h"

using namespace std;

template <typename T>
class BST {
private:
    NodeT<T>* root;
    int numNodos;
    void printTree(NodeT<T>* node, string prefix, bool isRight, bool isRoot);
    int alturaArbol(NodeT<T>* node);
    void inOrder(NodeT<T>* node, vector<T>& datos, vector<int>& count);
public:
    BST(): root (nullptr), numNodos(0){}
    void insert(T data);
    int search(T data, int& comparaciones);
    int size();
    int height();
    void inOrder(vector<T>& datos, vector<int>& count);
    void print();
};



template<typename T>
void BST<T>:: insert(T data){
    if (root == nullptr){
        // ARbol vacio
        root = new NodeT<T>(data);
        numNodos++;
    } else{
        // arbol no vacio
        NodeT<T>* aux = root;
        // Apuntador father = root 
        NodeT<T>* father = root;
        // encontrar  donde voy a insertar el nodo
        while (aux != nullptr){
            // validar si aux->data = data
            if (aux-> data == data){
                // ya existe: se suma una aparicion
                aux->count++;
                return;
            } else{
                father = aux;
                if(data< aux-> data){
                    aux = aux-> left;
                } else{
                    aux = aux -> right;
                }
            }
        }
        if (data< father->data){
            father->left = new NodeT<T>(data);
        } else{
            father -> right = new NodeT<T>(data);
        }
        numNodos++;
    }
}

// busca el dato --> regresa cuantas veces aparece (0 si no esta)
//  comparaciones deja cuantos nodos reviso
template <typename T>
int BST<T>:: search(T data, int& comparaciones) {
    comparaciones = 0;
    //  apuntador aux igual a root
    NodeT<T>* aux = root;
    // iterar hasta encontrar el nodo o llegar a nullptr
    while (aux != nullptr) {
        comparaciones++;
        // valido si aux->data es igual a data
        if (aux->data == data) {
            // se encuentra, regresa el contador
            return aux->count;
        }
        if (data < aux->data) {
            aux = aux->left;
        } else {
            aux = aux->right;
        }
    }
    // no se encontro
    return 0;
}

// numero de nodos
template <typename T>
int BST<T>:: size(){
    return numNodos;
}

// inorden --> guarda los datos de menor a mayor con su contador
template<typename T>
void BST<T>:: inOrder(NodeT<T>* node, vector<T>& datos, vector<int>& count){
    if(node != nullptr){
        inOrder(node-> left, datos, count);
        datos.push_back(node->data);
        count.push_back(node->count);
        inOrder(node-> right, datos, count);
    }
}


template<typename T>
void BST<T>:: inOrder(vector<T>& datos, vector<int>& count){
    inOrder(root, datos, count);
}

template <typename T>
// no hay nodo
int BST<T>::alturaArbol(NodeT<T>* node){
    if(node == nullptr){
        return -1;
    }
    // Calcular la altura de los dos lados
    int heightLeft = alturaArbol(node->left);
    int heightRight = alturaArbol(node->right);

    // Regresar la altura mayor
    if(heightLeft > heightRight){
        return heightLeft + 1;
    } else {
        return heightRight + 1;
    }
}

template <typename T>
int BST<T>::height(){
    // Empieza desde root 
    return alturaArbol(root);
}



// ------------Print----------
template <typename T>
void BST<T>::printTree(NodeT<T>* node, string prefix, bool isRight, bool isRoot) {
    if (node == nullptr) return;
    printTree(node->right, prefix + (isRoot ? "" : (isRight ? "      " : "|     ")), true, false);
    cout << prefix << (isRoot ? "" : (isRight ? ".---- " : "`---- ")) << node->data << endl;
    printTree(node->left,  prefix + (isRoot ? "" : (isRight ? "|     " : "      ")), false, false);
}

template <typename T>
void BST<T>::print() {
    if (root == nullptr) { cout << "(arbol vacio)" << endl; return; }
    printTree(root, "", false, true);
}

#endif // BST_H