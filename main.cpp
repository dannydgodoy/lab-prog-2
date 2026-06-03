#include <iostream>
#include <cstring>
#include "estructuras.h"

using namespace std;

void inicializarSistema(SistemaDeportivo* s, Torneo torneo);
void liberarSistema(SistemaDeportivo* s);
Equipo* agregarEquipo(SistemaDeportivo* s, const char* nombre, const char* ciudad, const char* entrenador);

int main() {
    SistemaDeportivo miSistema;
    Torneo torneoApertura = {"Liga Apertura 2026", "Fútbol", "GRUPOS", "2026-05-01", "2026-12-15"};

    cout << "Iniciando sistema..." << endl;
    inicializarSistema(&miSistema, torneoApertura);
    
    cout << "\nIntentando registrar un equipo..." << endl;
    
    Equipo* resultado = agregarEquipo(&miSistema, "FC Barcelona", "Barcelona", "Hansi Flick");
    
    if (resultado == nullptr) {
        cout << "ERROR: No se pudo registrar el equipo. Nombre duplicado." << endl;
    } else {
        cout << "¡EXITO! Equipo registrado:" << endl;
        cout << "- ID: " << resultado->id << endl;
        cout << "- Nombre: " << resultado->nombre << endl;
        cout << "- Ciudad: " << resultado->ciudad << endl;
        cout << "- Entrenador: " << resultado->entrenador << endl;
    }

    cout << "\nLiberando memoria y cerrando sistema..." << endl;
    liberarSistema(&miSistema);
    
    return 0;
}
 

 
 
 
 
 
 
 

 

 
 
 
 
