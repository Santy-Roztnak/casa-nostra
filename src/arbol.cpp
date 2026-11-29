#include <iostream>
#include "arbol.h"
using namespace std;

arbolFamilia::arbolFamilia(){
    root = NULL;
}

void arbolFamilia::InsertarMiembros(miembros data){
    //validar datos
    if(data.getId()<=0 || data.getEdad()<0 || (data.getGenero() != 'H' && data.getGenero()!= 'M')){
        cout <<"Datos no validos. " <<endl;
        return;
    }

    if(buscarMiembro(data.getId()) !=NULL){
        cout<<"ya existe un miembro con este ID." <<endl;
        return;
    }

    Node<miembros>* nuevo = new Node<miembros>(data);

    if(root == NULL){
        root = nuevo;
        cout<<"raiz insertada";
        return;
    }

    Node<miembros>* actual = buscarMiembro(data.getIdBoss());
    if(actual==NULL){
        cout<<"no se encontro al jefe. " <<endl;
        delete nuevo;
        return;
    }

    if(actual->getLeft()==NULL){
        actual->setLeft(nuevo);
    }
    else if(actual->getRight()==NULL){
        actual->setRight(nuevo);
        
    }
    else{
        cout<<"el jefe ya tiene sucesor."<<endl;
        delete nuevo;
        return;
    }

    cout<<"Miembro insertado: " <<data.getName() <<endl;
    

}

Node<miembros>* arbolFamilia::buscarMiembro(int id){
    return buscarMiembro(root,id);
} 

Node<miembros>* arbolFamilia::buscarMiembro(Node<miembros>* actual, int id){
    if(actual==NULL){
        return NULL;
    }
    if(actual->getData().getId() == id){
        return actual;
    }

    Node<miembros>* encontrado = buscarMiembro(actual->getLeft(),id);
    if(encontrado != NULL){
        return encontrado;
    }

    return buscarMiembro(actual->getRight(),id);
}

void arbolFamilia::modificaDato(int id){
    Node<miembros>* actual = buscarMiembro(id);
    if(actual==NULL){
        cout<<"no se encontro al miembro" <<endl;
        return;
    }

    int opcion;

    cout<<"MODIFICAR DATOS DEL MIEMBRO " <<endl;
    cout<<"1. Nombre " <<endl;
    cout<<"2. apellido " <<endl;
    cout<<"3. edad " <<endl;
    cout<<"4. genero" <<endl;
    cout<<"5. Estado de carcel" <<endl;
    cout<<"6. Estado de vida" <<endl;
    cout<<"7. Fue jefe" <<endl;
    cout<<"8. Es jefe" <<endl;
    cout<<"9. Salir" <<endl;
    cin >>opcion;

    miembros& data = actual->getData();
<<<<<<< HEAD
    switch(opcion){
=======
    switch(opcion){ 
>>>>>>> 3e7f8e92b68c76d2c0b64e1a452ba855229a1f2d
        case 1:{
            string nombre;
            cout<< "escriba su nombre " ; cin>>nombre;
            data.setName(nombre);
            break;

        }
        case 2 :{
            string apellido;
            cout<< "escriba su apellido "; cin>>apellido;
            data.setLastName(apellido);
            break;

        }
        case 3:{
            int edad;
            cout<<"digite edad" ; cin>>edad;
            if(edad<0){
                cout<<"edad invalida. " <<endl;
                return;
            }
            data.setEdad(edad);
            break;
            
        }
        case 4:{
            char genero;
            cout<<"digite genero (H/M) "; cin>>genero;
            if(genero != 'H' && genero != 'M'){
                cout << "Genero no valido." << endl;
                return;
            }
            data.setGenero(genero);
            break;
            
        }
        case 5:{
            int estado;
            cout<<"estado de carcel: " <<endl;
            cout<<"1.Encarcelado" <<endl;
            cout<<"0.Libre" <<endl;
            cin>>estado;

            if(estado !=0 && estado !=1){
                cout<<"opcion invalida " <<endl;
                return;
            }
            data.setInJail(estado==1);
            break;
        }

        case 6:{
            int estado;
            cout<<"estado de vida: " <<endl;
            cout<<"1.vivo" <<endl;
            cout<<"0.muerto" <<endl;
            cin>>estado;

            if(estado !=0 && estado !=1){
                cout<<"opcion invalida " <<endl;
                return;
            }
            data.setIsDead(estado==0);
            break;
            
        }
        case 7:{
            int estado;
            cout<<"El miembro fue jefe: " <<endl;
            cout<<"1.Si" <<endl;
            cout<<"0.No" <<endl;
            cin>>estado;

            if(estado !=0 && estado !=1){
                cout<<"opcion invalida " <<endl;
                return;
            }
            data.setWasBoss(estado==1);
            break;
            
        }
        case 8:{
            int estado;
            cout<<"Es jefe actualmente: " <<endl;
            cout<<"1.Si" <<endl;
            cout<<"0.No" <<endl;
            cin>>estado;

            if(estado !=0 && estado !=1){
                cout<<"opcion invalida " <<endl;
                return;
            }
            data.setIsBoss(estado==1);
            break;
            
        }
        case 9: {
            cout << "Regresando al Menu..." << endl;
            return;
            
        }
        default:
            cout<<"opcion incorrecta. " <<endl;
            return;

    }

    cout<< "dato correctamente cambiados " <<endl;
}

void arbolFamilia::Estatus(int id){
    Node<miembros>* actual = buscarMiembro(id);

    if(actual==NULL){
        cout<<"No se encontro al miembro" <<endl;
        return;
    }

    miembros data=actual->getData();

    cout<<"  ESTADO DEL MIEMBRO "  <<endl;
    cout<< "ID" <<data.getId() <<endl;
    cout<< "Nombre" << data.getName() << " " <<data.getLastName() <<endl;
    cout<< "Edad" << data.getEdad() <<endl; 
    
    //estado de vida 
    if(data.getIsDead()){
        cout<<"Estado: Muerto" <<endl; 
    }
    else{
        cout<<"Estado: Vivo" <<endl; 
    }

    //estado de carcel
    if(data.getInJail()){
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
    mostrarLineaSucesion(root, 0, 8);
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

void arbolFamilia::mostrarFamilia(){
    mostrarFamilia(root, 0, 8);
}
    void arbolFamilia::mostrarFamilia(Node<miembros>* actual, int nivel, int espacio){

        if (actual == NULL){
            return;
        }
        espacio += 8;

        mostrarFamilia(actual->getRight(), nivel + 1, espacio);
        cout << endl;
        for (int i = 8; i < espacio; i++){
            cout << " ";
        }

        cout << actual->getData().getName()
            << " (Id: " << actual->getData().getId() << ")" << endl;

        mostrarFamilia(actual->getLeft(), nivel + 1, espacio);
    }


