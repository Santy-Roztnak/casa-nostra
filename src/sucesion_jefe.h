#ifndef SUCESION_JEFE_H
#define SUCESION_JEFE_H
#include "arbol.h"
#include "integrantes.h"
#include "node.h"

class Sucesion{
    private:
    arbolFamilia* familia;

                 //  sucesor vivo y fuera de carcel 
    Node<miembros>* buscarSucesor(Node<miembros>* actual);
                //si el jefe muere, es mayor de 70 años o esta en carcel
    Node<miembros>* buscarEnFamilia(Node<miembros>* actual);
                //sucesores en otros grupos 
    Node<miembros>* buscarOtrosSucesores(Node<miembros>* jefe);


                //sucesores que estan en carcel para buscar uno libre 
    Node<miembros>* buscarEncarcelados(Node<miembros>* actual);

   Node<miembros>* EncarceladosNivel(
    Node<miembros>* actual, int nivel, int nivelActual, bool& existeNivel
);


    Node<miembros>* buscarJefe(Node<miembros>* actual);

        //asignar nuevo Jefe
    void asignarNuevoJefe(Node<miembros>* nuevoJefe);


    public:

    Sucesion(arbolFamilia& arbol);

    void actualizarSucesionJefe();

};

#endif