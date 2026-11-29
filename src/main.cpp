#include <iostream>
#include <fstream>
#include <sstream>
#include <string>
#include "arbol.h"
#include "sucesion_jefe.h"

using namespace std;

int main() {
    arbolFamilia familia;
	Sucesion sucesion(familia);
    ifstream archivo("bin/datos.csv");
    if (!archivo.is_open()) {
    	archivo.clear();
    	archivo.open("datos.csv");
	}
	
	if (archivo.is_open()) {
		string linea;
		getline(archivo, linea);
		
		int cargados = 0;
		while (getline(archivo, linea)) {
			if (linea.empty()) continue;
			
			stringstream ss(linea);
			string campo, nombre, apellido, generoStr;
			int id, edad, id_boss, dead, jail, was_b, is_b;
			
			getline(ss, campo, ','); id = stoi(campo);
			getline(ss, nombre, ',');
			getline(ss, apellido, ',');
			getline(ss, generoStr, ',');
			getline(ss, campo, ','); edad = stoi(campo);
			getline(ss, campo, ','); id_boss = stoi(campo);
			getline(ss, campo, ','); dead = stoi(campo);
			getline(ss, campo, ','); jail = stoi(campo);
			getline(ss, campo, ','); was_b = stoi(campo);
			getline(ss, campo, ','); is_b = stoi(campo);
			
			char gen = generoStr.empty() ? 'H' : generoStr[0];
			miembros m(id, nombre, apellido, gen, edad, id_boss,
						dead == 1, jail == 1, was_b == 1, is_b == 1);
			familia.InsertarMiembros(m);
			cargados++;
		}
		archivo.close();
		cout << "CSV cargado desde main (" << cargados << " registros)." << endl;		
	} else {
		cout << "No se encontro CSV. Cargando respaldo inicial..." << endl;
								// id, nombre, apellido , genero , edad , id boss, is_dead , in_jail , was_boss, is boss
		familia.InsertarMiembros(miembros(1, "Vito", "Corleone", 'H', 68, -1, false, false, true, true));
		familia.InsertarMiembros(miembros(2, "Santino", "Corleone", 'H', 40, 1, false, false, false, false));
		familia.InsertarMiembros(miembros(3, "Michael", "Corleone", 'H', 38, 1, false, false, false, false));
		familia.InsertarMiembros(miembros(4, "Fredo", "Corleone", 'H', 42, 2, false, false, false, false));
		familia.InsertarMiembros(miembros(5, "Vincent", "Mancini", 'H', 25, 3, false, false, false, false));
	}
	
    familia.mostrarLineaSucesion();

    int opcion = 0;
    while (true) {
        cout << "\n================ MENU FAMILIA ================" << endl;
        cout << "1. Mostrar linea de sucesion (vivos, padre e hijos)" << endl;
        cout << "2. Modificar datos de un miembro" << endl;
        cout << "3. Verificar y asignar sucesion del jefe" << endl;
		cout << "4. Mostrar estatus de un miembro" <<endl;
        cout << "5. Salir" << endl;
        cout << "Elige una opcion: ";
        cin >> opcion;

        if (opcion == 1) {
            familia.mostrarLineaSucesion();
		
        } else if (opcion == 2) {
            int id;
            cout << "Ingresa el ID del miembro a editar: ";
            cin >> id;
            familia.modificaDato(id);
            sucesion.actualizarSucesionJefe();
        } else if (opcion == 3) {
            sucesion.actualizarSucesionJefe();
		
        } else if (opcion == 4){
			int id;
			cout<< "Ingrese el ID del miembro: ";
			cin >> id;
			familia.Estatus(id);

		}else if (opcion == 5) {
            cout << "Cerrando sistema..." << endl;
            break;
        } else {
            cout << "Opcion no valida." << endl;
        }
    }

    return 0;
}
