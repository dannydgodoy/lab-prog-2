#include <iostream>
#include <limits>
#include <cstring>
#include "estructuras.h"

using namespace std;

// --- PROTOTIPOS DE LÓGICA ---
void inicializarSistema(SistemaDeportivo* s, Torneo torneo);
void liberarSistema(SistemaDeportivo* s);
Equipo* agregarEquipo(SistemaDeportivo* s, const char* nombre, const char* ciudad, const char* entrenador);
Equipo* buscarEquipoPorID(SistemaDeportivo* s, int id);
Equipo** buscarEquiposPorNombre(SistemaDeportivo* s, const char* subcadena, int* cantidad);
Equipo** listarEquipos(SistemaDeportivo* s, int* cantidad);
bool actualizarEquipo(SistemaDeportivo* s, int id, Equipo equipoActualizado);
bool eliminarEquipo(SistemaDeportivo* s, int id);

// --- CAPA DE PRESENTACIÓN: FUNCIONES DE EQUIPOS ---

void mostrarEquipo(Equipo* equipo) {
    if (equipo == nullptr) return;
    cout << "\n--- Datos del Equipo ---" << endl;
    cout << "ID: " << equipo->id << endl;
    cout << "Nombre: " << equipo->nombre << endl;
    cout << "Ciudad: " << equipo->ciudad << endl;
    cout << "Entrenador: " << equipo->entrenador << endl;
    cout << "Fecha de Registro: " << equipo->fechaRegistro << endl;
    cout << "------------------------\n" << endl;
}

void menuRegistrarEquipo(SistemaDeportivo* s) {
    char nombre[100], ciudad[100], entrenador[100];

    cout << "\n--- REGISTRAR NUEVO EQUIPO ---" << endl;
    cout << "Ingrese el nombre del equipo: ";
    cin.ignore(numeric_limits<streamsize>::max(), '\n');
    cin.getline(nombre, 100);

    cout << "Ingrese la ciudad de origen: ";
    cin.getline(ciudad, 100);

    cout << "Ingrese el nombre del entrenador: ";
    cin.getline(entrenador, 100);

    Equipo* resultado = agregarEquipo(s, nombre, ciudad, entrenador);

    if (resultado == nullptr) {
        cout << "ERROR: Ya existe un equipo con el nombre '" << nombre << "'." << endl;
        return;
    }

    cout << "\nExito: El equipo se ha registrado correctamente." << endl;
    mostrarEquipo(resultado);
}

void menuListarEquipos(SistemaDeportivo* s) {
    cout << "\n--- LISTADO DE EQUIPOS ---" << endl;
    
    int cantidad = 0;
    Equipo** lista = listarEquipos(s, &cantidad); 
    
    if (lista == nullptr || cantidad == 0) {
        cout << "No hay equipos registrados en el sistema." << endl;
        return;
    }
    
    for (int i = 0; i < cantidad; i++) {
        cout << "ID: " << lista[i]->id << " | " << lista[i]->nombre 
             << " (Ciudad: " << lista[i]->ciudad << ") - Entrenador: " << lista[i]->entrenador << endl;
    }
    
    delete[] lista; 
}

void menuBuscarEquipo(SistemaDeportivo* s) {
    char subcadena[100];
    cout << "\n--- BUSCAR EQUIPO ---" << endl;
    cout << "Ingrese parte del nombre a buscar: ";
    cin.ignore(numeric_limits<streamsize>::max(), '\n');
    cin.getline(subcadena, 100);

    int cantidad = 0;
    Equipo** resultados = buscarEquiposPorNombre(s, subcadena, &cantidad);

    if (resultados == nullptr || cantidad == 0) {
        cout << "No se encontraron equipos que coincidan con '" << subcadena << "'." << endl;
        return;
    }

    cout << "\nSe encontraron " << cantidad << " equipo(s):" << endl;
    for (int i = 0; i < cantidad; i++) {
        mostrarEquipo(resultados[i]); 
    }

    delete[] resultados; 
}

void menuActualizarEquipo(SistemaDeportivo* s) {
    int id;
    cout << "\n--- ACTUALIZAR EQUIPO ---" << endl;
    cout << "Ingrese el ID del equipo a modificar: ";
    cin >> id;

    Equipo* eq = buscarEquipoPorID(s, id);
    if (eq == nullptr) {
        cout << "ERROR: No existe ningun equipo con ID " << id << "." << endl;
        return;
    }

    Equipo datosNuevos;
    cout << "Equipo encontrado: " << eq->nombre << endl;
    cout << "Ingrese el nuevo nombre: ";
    cin.ignore(numeric_limits<streamsize>::max(), '\n');
    cin.getline(datosNuevos.nombre, 100);

    cout << "Ingrese la nueva ciudad: ";
    cin.getline(datosNuevos.ciudad, 100);

    cout << "Ingrese el nuevo entrenador: ";
    cin.getline(datosNuevos.entrenador, 100);

    char confirmacion;
    cout << "\n¿Guardar cambios? (S/N): ";
    cin >> confirmacion;

    if (toupper(confirmacion) == 'S') {
        actualizarEquipo(s, id, datosNuevos);
        cout << "Exito: Equipo actualizado correctamente." << endl;
    } else {
        cout << "Actualizacion cancelada." << endl;
    }
}

void menuEliminarEquipo(SistemaDeportivo* s) {
    int id;
    char confirmacion;
    cout << "\n--- ELIMINAR EQUIPO ---" << endl;
    cout << "Ingrese el ID del equipo a eliminar: ";
    cin >> id;

    Equipo* eq = buscarEquipoPorID(s, id);
    if (eq == nullptr) {
        cout << "ERROR: No existe ningun equipo con ID " << id << "." << endl;
        return;
    }

    cout << "Equipo encontrado: " << eq->nombre << ". ¿Seguro que desea eliminarlo? (S/N): ";
    cin >> confirmacion;

    if (toupper(confirmacion) == 'S') {
        bool exito = eliminarEquipo(s, id);
        if (exito) {
            cout << "Exito: Equipo eliminado correctamente." << endl;
        } else {
            cout << "ERROR: No se pudo eliminar el equipo. Verifique que no tenga partidos asociados." << endl;
        }
    } else {
        cout << "Eliminacion cancelada." << endl;
    }
}

// --- MENÚS ---

void menuGestionEquipos(SistemaDeportivo* s) {
    int opcion;
    do {
        cout << "\n===========================================" << endl;
        cout << "          GESTION DE EQUIPOS               " << endl;
        cout << "===========================================" << endl;
        cout << "  1. Registrar equipo                      " << endl;
        cout << "  2. Buscar equipo                         " << endl;
        cout << "  3. Actualizar equipo                     " << endl;
        cout << "  4. Listar equipos                        " << endl;
        cout << "  5. Eliminar equipo                       " << endl;
        cout << "  0. Volver al menu principal              " << endl;
        cout << "===========================================" << endl;
        cout << "Seleccione una opcion: ";
        cin >> opcion;

        switch (opcion) {
            case 1: menuRegistrarEquipo(s); break;
            case 2: menuBuscarEquipo(s); break;
            case 3: menuActualizarEquipo(s); break;
            case 4: menuListarEquipos(s); break;
            case 5: menuEliminarEquipo(s); break;
            case 0: cout << "Volviendo al menu principal..." << endl; break;
            default: cout << "Opcion invalida. Intente de nuevo." << endl;
        }
    } while (opcion != 0);
}

// --- PUNTO DE ENTRADA ---
int main() {
    SistemaDeportivo miSistema;
    
    Torneo miTorneo = {"Liga Apertura 2026", "Futbol", "GRUPOS", "2026-06-01", "2026-12-15"};
    inicializarSistema(&miSistema, miTorneo);

    int opcion;
    do {
        cout << "\n===========================================" << endl;
        cout << "    SISTEMA DE GESTION DE TORNEOS          " << endl;
        cout << "    Torneo: " << miSistema.torneo.nombre << endl;
        cout << "    Deporte: " << miSistema.torneo.deporte << " | Formato: " << miSistema.torneo.formato << endl;
        cout << "===========================================" << endl;
        cout << "  1. Gestion de Equipos                    " << endl;
        cout << "  2. Gestion de Jugadores (En construccion)" << endl;
        cout << "  3. Gestion de Partidos  (En construccion)" << endl;
        cout << "  4. Tabla de Posiciones  (En construccion)" << endl;
        cout << "  0. Salir                                 " << endl;
        cout << "===========================================" << endl;
        cout << "Seleccione una opcion: ";
        cin >> opcion;

        switch (opcion) {
            case 1: menuGestionEquipos(&miSistema); break;
            case 2: case 3: case 4: cout << "\n[!] Funcion en desarrollo para proximos dias.\n"; break;
            case 0: cout << "\nCerrando sistema..." << endl; break;
            default: cout << "Opcion invalida. Intente de nuevo." << endl;
        }
    } while (opcion != 0);

    liberarSistema(&miSistema);
    cout << "Memoria dinamica liberada con exito." << endl;
    
    return 0;
}