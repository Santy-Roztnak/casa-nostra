#include <iostream>
#include "sucesion_jefe.h"
using namespace std;

Sucesion::Sucesion(arbolFamilia& arbol){
    familia = &arbol;
}

// Busca el primer miembro vivo y fuera de prisión
Node<miembros>* Sucesion::buscarSucesor(Node<miembros>* actual){
    if(actual == NULL) return NULL;

    if(!actual->getData().getIsDead() && !actual->getData().getInJail())
        return actual;

    Node<miembros>* encontrado = buscarSucesor(actual->getLeft());

    if(encontrado != NULL) 
        return encontrado;

    return buscarSucesor(actual->getRight());
}


Node<miembros>* Sucesion::buscarEnFamilia(Node<miembros>* actual){
    if(actual == NULL) 
        return NULL;

    Node<miembros>* encontrado = buscarSucesor(actual->getLeft());

    if(encontrado != NULL) 
        return encontrado;

    return buscarSucesor(actual->getRight());
}


Node<miembros>* Sucesion::buscarOtrosSucesores(Node<miembros>* jefe){
    if(jefe == NULL) return NULL;

    Node<miembros>* jefeAnterior = familia->buscarMiembro(jefe->getData().getIdBoss());

    if(jefeAnterior == NULL) 
        return NULL;

    Node<miembros>* otroSucesor = NULL;

    if(jefeAnterior->getLeft() == jefe)
        otroSucesor = jefeAnterior->getRight();

    else if(jefeAnterior->getRight() == jefe)
        otroSucesor = jefeAnterior->getLeft();


    if(otroSucesor != NULL){

        if(otroSucesor->getLeft() == NULL && otroSucesor->getRight() == NULL){

            if(!otroSucesor->getData().getIsDead() &&  !otroSucesor->getData().getInJail())
                return otroSucesor;

        } 
        else {

            Node<miembros>* encontrado =  buscarEnFamilia(otroSucesor);

            if(encontrado != NULL) 
                return encontrado;
        }
    }

    // Regla 5
    if((jefeAnterior->getData().getIsBoss() || jefeAnterior->getData().getWasBoss()) &&
        jefeAnterior->getLeft() != NULL &&  jefeAnterior->getRight() != NULL &&
        !jefeAnterior->getLeft()->getData().getInJail() && !jefeAnterior->getRight()->getData().getInJail()){

        Node<miembros>* encontrado = buscarSucesor(jefeAnterior->getLeft());

        if(encontrado != NULL) 
            return encontrado;

        encontrado = buscarSucesor(jefeAnterior->getRight());

        if(encontrado != NULL) 
            return encontrado;
    }

    return buscarOtrosSucesores(jefeAnterior);
}

// Busca sucesores a través de miembros encarcelados
Node<miembros>* Sucesion::buscarEncarcelados(Node<miembros>* actual){
    if(actual == NULL) return NULL;

    if(!actual->getData().getIsDead() && actual->getData().getInJail()){

        Node<miembros>* encontrado = buscarEnFamilia(actual);

        if(encontrado != NULL) 
            return encontrado;

        encontrado = buscarOtrosSucesores(actual);

        if(encontrado != NULL) 
            return encontrado;
    }

    Node<miembros>* encontrado = buscarEncarcelados(actual->getLeft());

    if(encontrado != NULL) 
        return encontrado;

    return buscarEncarcelados(actual->getRight());
}

// Busca al jefe actual dentro del árbol
Node<miembros>* Sucesion::buscarJefe(Node<miembros>* actual){
    if(actual == NULL) 
        return NULL;

    if(actual->getData().getIsBoss())
        return actual;

    Node<miembros>* encontrado = buscarJefe(actual->getLeft());

    if(encontrado != NULL) 
        return encontrado;

    return buscarJefe(actual->getRight());
}

// Asigna al nuevo jefe
void Sucesion::asignarNuevoJefe(Node<miembros>* nuevoJefe){
    if(nuevoJefe == NULL) return;

    if(nuevoJefe->getData().getIsDead() || nuevoJefe->getData().getInJail())
        return;

    Node<miembros>* jefeAnterior = buscarJefe(familia->getRoot());

    if(jefeAnterior == nuevoJefe) 
        return;

    if(jefeAnterior != NULL){
        jefeAnterior->getData().setIsBoss(false);
        jefeAnterior->getData().setWasBoss(true);
    }

    nuevoJefe->getData().setIsBoss(true);

    cout << "\nNuevo jefe asignado: "
        << nuevoJefe->getData().getName() << " "
        << nuevoJefe->getData().getLastName() << endl;
}

// Actualizar sucesión de jefe actual
void Sucesion::actualizarSucesionJefe(){

    Node<miembros>* jefeActual = buscarJefe(familia->getRoot());

    if(jefeActual == NULL){
        cout << "No se encontro un jefe actual." << endl;
        return;
    }

    Node<miembros>* nuevoJefe = NULL;

    if(jefeActual->getData().getIsDead()){

        nuevoJefe = buscarEnFamilia(jefeActual);

        if(nuevoJefe == NULL)
            nuevoJefe = buscarOtrosSucesores(jefeActual);

        if(nuevoJefe == NULL)
            nuevoJefe = buscarEncarcelados(familia->getRoot());
    }
    else if(jefeActual->getData().getEdad() > 70 ||
            jefeActual->getData().getInJail()){

        nuevoJefe = buscarEnFamilia(jefeActual);
    }
    else{
        cout << "El jefe actual no necesita ser reemplazado." << endl;
        return;
    }

    if(nuevoJefe != NULL)
        asignarNuevoJefe(nuevoJefe);
    else
        cout << "No se encontro un nuevo jefe disponible." << endl;
}

