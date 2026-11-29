#ifndef ARBOL_H
#define ARBOL_H
#include "node.h"
#include "integrantes.h"


class arbolFamilia{
    private:
        Node<miembros>* root;
        Node<miembros>* buscarMiembro(Node<miembros>* actual, int id);
        void mostrarLineaSucesion(Node<miembros>* actual,int nivel,int espacio);
        void mostrarFamilia(Node<miembros>* actual,int nivel,int espacio); 

    public:
        arbolFamilia();

        Node<miembros>* getRoot();

        void InsertarMiembros(miembros data);
    
        Node<miembros>* buscarMiembro(int id);

        void modificaDato(int id); //nombre , apellido , genero y edad

        void Estatus(int id); // si esta vivo , carcel , si es jefe 

        void mostrarLineaSucesion(); // miembros vivos
        void mostrarFamilia(); // toda la familia



};
#endif