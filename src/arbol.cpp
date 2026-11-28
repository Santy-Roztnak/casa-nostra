#include <iostream>
#include "arbol.h"
using namespace std;

arbolFamilia::arbolFamilia(){
    root = NULL;
}

void arbolFamilia::InsertarMiembros(miembros data){
    //validar datos
    if(data.getId()<=0 || data.getEdad()<0 || (data.getGenero() != 'H' && data.getGenero()!= 'M')){
        cout <<"Datos no validos. " <<endl
        return;
    }

    if(buscarMiembro(data.getId() !=NULL)){
        cout<<"ya existe un miembro con este ID." <<endl;
        return;
    }

    Node<miembros>* nuevo =new Node<miembros>(data);

    if(root == NULL){
        root = nuevo;
        cout<<"raiz insertada";
        return
    }

    Node<miembros> actual buscarMiembro(data.getIdBoss());
    if(actua==NULL){
        cout<<"no se encontro al jefe. " <<end;
        delete nuevo;
        return;
    }

    if(actual->getLeft()==NULL){
        actual->getLeft(nuevo);
    }
    else if(actual->getRight()==NULL){
        actual->getRight(nuevo);
        
    }
    else{
        cout<<"el jeffe ya tiene sucesor."<<endl
        delete nuevo;
    }

    cout<<"Miembro insertado: " <<data.getName() <<endl;
    return;

}

Node<miembros>* arbolFamilia::buscarMiembro(int id){
    return buscaMiembro(root,id)
} 

Node<miembros>* arbolFamilia::buscarMiembro(Node<mimebros>* actual, int id){
    if(actual==NULL){
        return NULL;
    }
    if(actual->getData().getId()==id){
        return actual;
    }

    Node<miembros> encontrado buscarMiembro(actual->getLeft(),id);
    if(encontrado !=NULL){
        return encontrado;
    }

    return buscarMiembro(actual->getRight(),id);
}

void modificaDato(int id){

}

void Estatus(int id){
    Node<miembros>* actual = buscarMiembro(id);

    if(actual==NULL){
        cout<<"No se encontro al miembro" <<endl;
        return;
    }

    miembros data=actual->getData();

    cout<<"  ESTADO DEL MIEMBRO "  <<endl;
    cout<< "ID" <<data.getId() <<endl;
    cout<< "Nombre" << data.getName() << " " <<data.getLastName() endl;
    cout<< "Edad" << data.getEdad() <<endl; 
    
    //estado de vida 
    if(data.getIsDead()){
        cout<<"Estado: Muerto" <<endl; 
    }
    else{
        cout<<"Estado: Vivo" <<endl; 
    }

    //estado de carcel
    if(data.getInjail()){
        cout<<"Carcel: Encarcelado" <<endl; 
    }
    else{
        cout<<"Carcel: Libre" <<endl; 
    }
    //estado ex jefe
    if(data.getWasBoss()){
        cout << "Fue jefe: Si" << endl;
    }
    else{
        cout << "Fue jefe: No" << endl;
    }

    // estado de jefe
    if(data.getIsBoss()){
        cout << "Jefe actual: Si" << endl;
    }
    else{
        cout << "Jefe actual: No" << endl;
    }
}

//solo vivos 
void arbolFamilia::mostrarLineaSucesion(){
    cout << "LINEA DE SUCESION " << endl;
    mostrarLineaSucesion(raiz, 0, 8);
}

void arbolFamilia::mostrarLineaSucesion(Node<miembros>* actual, int nivel, int espacio){

    if(actual == NULL){
        return;
    }

    espacio += 8;

    mostrarLineaSucesion(actual->getRight(), nivel + 1, espacio);

    if(actual->getData().getIsDead() == false){

        cout << endl;

        for(int i = 8; i < espacio; i++){
            cout << " ";
        }

        cout << actual->getData().getName()
            << " (ID: " << actual->getData().getId() << ")" << endl;
    }

    mostrarLineaSucesion(actual->getLeft(), nivel + 1, espacio);
}

void arbolFamilia::mostrarFamilia() {
    mostrarFamilia(raiz, 0, 8);
}

    void arbolFamilia::mostrarFamilia(Node<miembros>* actual, int nivel, int espacio) {

        if (actual == NULL) {
            return;
        }

        espacio += 8;

        mostrarFamilia(actual->getRight(), nivel + 1, espacio);

        cout << endl;

        for (int i = 8; i < espacio; i++) {
            cout << " ";
        }

        cout << actual->getData().getName()
            << " (Id: " << actual->getData().getId() << ")" << endl;

        mostrarFamilia(actual->getLeft(), nivel + 1, espacio);
    }


