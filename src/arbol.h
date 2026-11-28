#ifndef ARBOL_H
#define ARBOL_H
#include "node.h"
#include "integrantes.h"


class arbolFamilia{
    private:
        Node<miembros>* raiz;

    public:
        arbolFamilia();

        void InsertarMiembros(miembros data);
    
        Node<miembros>* BuscarMiembro(int id);

        void modificaDato(int id); //nombre , apellido , genero y edad

        void Estatus(int id); // si esta vivo , carcel , si es jefe 

        void mostrarLineaSucesion(); // miembros vivos
        void mostrarFamilia(); // toda la familia



};
#endif