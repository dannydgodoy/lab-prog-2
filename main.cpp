#include <iostream>
#include <limits>
#include <cstring>
#include "estructuras.h"

using namespace std;


//  PROTOTIPOS DE LA CAPA DE LÓGICA 

void inicializarSistema(SistemaDeportivo* s, Torneo torneo);
void liberarSistema(SistemaDeportivo* s);

// Equipos
Equipo* agregarEquipo(SistemaDeportivo* s, const char* nombre, const char* ciudad, const char* entrenador);
Equipo* buscarEquipoPorID(SistemaDeportivo* s, int id);
Equipo** buscarEquiposPorNombre(SistemaDeportivo* s, const char* subcadena, int* cantidad);
Equipo** listarEquipos(SistemaDeportivo* s, int* cantidad);
bool actualizarEquipo(SistemaDeportivo* s, int id, Equipo equipoActualizado);
bool eliminarEquipo(SistemaDeportivo* s, int id);

// Jugadores
Jugador* agregarJugador(SistemaDeportivo* s, int idEquipo, const char* nombre, const char* cedula, const char* posicion, int edad, int numeroDorsal);
Jugador* buscarJugadorPorID(SistemaDeportivo* s, int id);
Jugador** buscarJugadoresPorNombre(SistemaDeportivo* s, const char* subcadena, int* cantidad);
Jugador** listarJugadores(SistemaDeportivo* s, int* cantidad);
Jugador** listarJugadoresPorEquipo(SistemaDeportivo* s, int idEquipo, int* cantidad);
bool actualizarJugador(SistemaDeportivo* s, int id, Jugador jugadorActualizado);
bool eliminarJugador(SistemaDeportivo* s, int id);

// Partidos
Partido* agregarPartido(SistemaDeportivo* s, int idLocal, int idVisitante, const char* fecha, const char* descripcion);
Partido* buscarPartidoPorID(SistemaDeportivo* s, int id);
Partido** listarPartidos(SistemaDeportivo* s, int* cantidad);
bool actualizarPartido(SistemaDeportivo* s, int id, int puntosLocal, int puntosVisitante, const char* estado);
bool eliminarPartido(SistemaDeportivo* s, int id);



//  CAPA DE PRESENTACIÓN: EQUIPOS 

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
            cout << "ADVERTENCIA: No se pudo eliminar el equipo. Verifique que no tenga partidos asociados." << endl;
        }
    } else {
        cout << "Eliminacion cancelada." << endl;
    }
}



//  CAPA DE PRESENTACIÓN: JUGADORES 

void mostrarJugador(Jugador* jugador, SistemaDeportivo* s) {
    if (jugador == nullptr) return;
    cout << "\n--- Datos del Jugador ---" << endl;
    cout << "ID: " << jugador->id << endl;
    cout << "Nombre: " << jugador->nombre << endl;
    cout << "Cedula: " << jugador->cedula << endl;

    Equipo* eq = buscarEquipoPorID(s, jugador->idEquipo);
    if (eq != nullptr) {
        cout << "Equipo: " << eq->nombre << endl;
    } else {
        cout << "Equipo: [ID " << jugador->idEquipo << " no encontrado]" << endl;
    }

    cout << "Posicion: " << jugador->posicion << endl;
    cout << "Edad: " << jugador->edad << " anos" << endl;
    cout << "Dorsal: " << jugador->numeroDorsal << endl;
    cout << "Fecha de Registro: " << jugador->fechaRegistro << endl;
    cout << "-------------------------\n" << endl;
}

void mostrarListaJugadores(Jugador** jugadores, int cantidad, SistemaDeportivo* s) {
    for (int i = 0; i < cantidad; i++) {
        cout << "ID: " << jugadores[i]->id << " | " << jugadores[i]->nombre;
        Equipo* eq = buscarEquipoPorID(s, jugadores[i]->idEquipo);
        if (eq != nullptr) cout << " (Equipo: " << eq->nombre << ")";
        cout << " - Pos: " << jugadores[i]->posicion << " - Dorsal: " << jugadores[i]->numeroDorsal << endl;
    }
}

void menuRegistrarJugador(SistemaDeportivo* s) {
    int idEquipo, edad, dorsal;
    char nombre[100], cedula[20], posicion[20];

    cout << "\n--- REGISTRAR NUEVO JUGADOR ---" << endl;
    if (s->numEquipos == 0) {
        cout << "ERROR: Debe registrar al menos un equipo antes de agregar jugadores." << endl;
        return;
    }

    cout << "Ingrese el ID del equipo al que pertenece: ";
    cin >> idEquipo;

    Equipo* eq = buscarEquipoPorID(s, idEquipo);
    if (eq == nullptr) {
        cout << "ERROR: No existe ningun equipo con ID " << idEquipo << "." << endl;
        return;
    }

    cout << "Ingrese el nombre completo del jugador: ";
    cin.ignore(numeric_limits<streamsize>::max(), '\n');
    cin.getline(nombre, 100);
    cout << "Ingrese la cedula: ";
    cin.getline(cedula, 20);
    cout << "Ingrese la posicion (PORTERO, DEFENSA, MEDIOCAMPISTA, DELANTERO): ";
    cin.getline(posicion, 20);
    cout << "Ingrese la edad: ";
    cin >> edad;
    cout << "Ingrese el numero de dorsal (1-99): ";
    cin >> dorsal;

    Jugador* resultado = agregarJugador(s, idEquipo, nombre, cedula, posicion, edad, dorsal);
    if (resultado == nullptr) {
        cout << "ERROR: No se pudo registrar el jugador. Verifique que la cedula no este duplicada o el dorsal en uso." << endl;
        return;
    }
    cout << "\nExito: El jugador se ha registrado correctamente." << endl;
    mostrarJugador(resultado, s);
}

void menuListarJugadores(SistemaDeportivo* s) {
    cout << "\n--- LISTADO DE TODOS LOS JUGADORES ---" << endl;
    int cantidad = 0;
    Jugador** lista = listarJugadores(s, &cantidad); 
    if (lista == nullptr || cantidad == 0) {
        cout << "No hay jugadores registrados en el sistema." << endl;
        return;
    }
    mostrarListaJugadores(lista, cantidad, s); 
    delete[] lista;
}

void menuListarJugadoresPorEquipo(SistemaDeportivo* s) {
    int idEquipo;
    cout << "\n--- JUGADORES POR EQUIPO ---" << endl;
    cout << "Ingrese el ID del equipo: ";
    cin >> idEquipo;

    Equipo* eq = buscarEquipoPorID(s, idEquipo);
    if (eq == nullptr) {
        cout << "ERROR: No existe ningun equipo con ID " << idEquipo << "." << endl;
        return;
    }

    int cantidad = 0;
    Jugador** lista = listarJugadoresPorEquipo(s, idEquipo, &cantidad); 
    if (lista == nullptr || cantidad == 0) {
        cout << "El equipo '" << eq->nombre << "' no tiene jugadores registrados." << endl;
        return;
    }
    
    cout << "\nJugadores del equipo " << eq->nombre << ":" << endl;
    mostrarListaJugadores(lista, cantidad, s); 
    delete[] lista;
}

void menuBuscarJugador(SistemaDeportivo* s) {
    char subcadena[100];
    cout << "\n--- BUSCAR JUGADOR ---" << endl;
    cout << "Ingrese parte del nombre a buscar: ";
    cin.ignore(numeric_limits<streamsize>::max(), '\n');
    cin.getline(subcadena, 100);

    int cantidad = 0;
    Jugador** resultados = buscarJugadoresPorNombre(s, subcadena, &cantidad);
    if (resultados == nullptr || cantidad == 0) {
        cout << "No se encontraron jugadores que coincidan con '" << subcadena << "'." << endl;
        return;
    }

    cout << "\nSe encontraron " << cantidad << " jugador(es):" << endl;
    for (int i = 0; i < cantidad; i++) {
        mostrarJugador(resultados[i], s); 
    }
    delete[] resultados;
}

void menuActualizarJugador(SistemaDeportivo* s) {
    int id;
    cout << "\n--- ACTUALIZAR JUGADOR ---" << endl;
    cout << "Ingrese el ID del jugador a modificar: ";
    cin >> id;

    Jugador* jug = buscarJugadorPorID(s, id);
    if (jug == nullptr) {
        cout << "ERROR: No existe ningun jugador con ID " << id << "." << endl;
        return;
    }

    Jugador datosNuevos;
    cout << "Jugador encontrado: " << jug->nombre << endl;
    cout << "Ingrese el nuevo nombre: ";
    cin.ignore(numeric_limits<streamsize>::max(), '\n');
    cin.getline(datosNuevos.nombre, 100);
    cout << "Ingrese la nueva posicion: ";
    cin.getline(datosNuevos.posicion, 20);
    cout << "Ingrese la nueva edad: ";
    cin >> datosNuevos.edad;
    cout << "Ingrese el nuevo dorsal: ";
    cin >> datosNuevos.numeroDorsal;

    char confirmacion;
    cout << "\n¿Guardar cambios? (S/N): ";
    cin >> confirmacion;

    if (toupper(confirmacion) == 'S') {
        bool exito = actualizarJugador(s, id, datosNuevos);
        if (exito) {
            cout << "Exito: Jugador actualizado correctamente." << endl;
        } else {
            cout << "ERROR: El dorsal " << datosNuevos.numeroDorsal << " ya esta ocupado en su equipo." << endl;
        }
    } else {
        cout << "Actualizacion cancelada." << endl;
    }
}

void menuEliminarJugador(SistemaDeportivo* s) {
    int id;
    char confirmacion;
    cout << "\n--- ELIMINAR JUGADOR ---" << endl;
    cout << "Ingrese el ID del jugador a eliminar: ";
    cin >> id;

    Jugador* jug = buscarJugadorPorID(s, id);
    if (jug == nullptr) {
        cout << "ERROR: No existe ningun jugador con ID " << id << "." << endl;
        return;
    }

    cout << "Jugador encontrado: " << jug->nombre << ". ¿Seguro que desea eliminarlo? (S/N): ";
    cin >> confirmacion;

    if (toupper(confirmacion) == 'S') {
        eliminarJugador(s, id);
        cout << "Exito: Jugador eliminado correctamente." << endl;
    } else {
        cout << "Eliminacion cancelada." << endl;
    }
}


//  CAPA DE PRESENTACIÓN: PARTIDOS 
void mostrarPartido(Partido* p, SistemaDeportivo* s) {
    if (p == nullptr) return;
    cout << "\n--- Detalles del Partido ---" << endl;
    cout << "ID: " << p->id << " | Fecha: " << p->fecha << endl;
    cout << "Descripcion: " << p->descripcion << endl;
    cout << "Estado: " << p->estado << endl;
    
    // Cruce de punteros para mostrar los nombres reales
    Equipo* eqLocal = buscarEquipoPorID(s, p->idEquipoLocal);
    Equipo* eqVisit = buscarEquipoPorID(s, p->idEquipoVisitante);
    
    const char* nombreLocal = (eqLocal != nullptr) ? eqLocal->nombre : "[ELIMINADO]";
    const char* nombreVisitante = (eqVisit != nullptr) ? eqVisit->nombre : "[ELIMINADO]";

    cout << "\n  " << nombreLocal << " [" << p->puntosLocal << "] vs [" << p->puntosVisitante << "] " << nombreVisitante << "\n";
    cout << "----------------------------\n" << endl;
}

void menuRegistrarPartido(SistemaDeportivo* s) {
    int idLocal, idVisitante;
    char fecha[11], descripcion[200];

    cout << "\n--- REGISTRAR NUEVO PARTIDO ---" << endl;
    if (s->numEquipos < 2) {
        cout << "ERROR: Debe registrar al menos 2 equipos en el sistema para crear un partido." << endl;
        return;
    }

    cout << "Ingrese el ID del equipo LOCAL: ";
    cin >> idLocal;
    cout << "Ingrese el ID del equipo VISITANTE: ";
    cin >> idVisitante;

    cout << "Ingrese la fecha del partido (YYYY-MM-DD): ";
    cin.ignore(numeric_limits<streamsize>::max(), '\n');
    cin.getline(fecha, 11);
    cout << "Ingrese una descripcion (ej. Fase de Grupos - Jornada 1): ";
    cin.getline(descripcion, 200);

    Partido* resultado = agregarPartido(s, idLocal, idVisitante, fecha, descripcion);
    
    if (resultado == nullptr) {
        cout << "ERROR: No se pudo registrar el partido. Verifique que ambos equipos existan y no sean el mismo." << endl;
        return;
    }

    cout << "\nExito: Partido registrado correctamente." << endl;
    mostrarPartido(resultado, s);
}

void menuListarPartidos(SistemaDeportivo* s) {
    cout << "\n--- LISTADO DE PARTIDOS ---" << endl;
    int cantidad = 0;
    Partido** lista = listarPartidos(s, &cantidad);

    if (lista == nullptr || cantidad == 0) {
        cout << "No hay partidos registrados en el sistema." << endl;
        return;
    }

    for (int i = 0; i < cantidad; i++) {
        mostrarPartido(lista[i], s);
    }
    delete[] lista;
}

void menuActualizarPartido(SistemaDeportivo* s) {
    int id, ptosLocal, ptosVisitante;
    char estado[12];

    cout << "\n--- ACTUALIZAR RESULTADO DE PARTIDO ---" << endl;
    cout << "Ingrese el ID del partido a actualizar: ";
    cin >> id;

    Partido* p = buscarPartidoPorID(s, id);
    if (p == nullptr) {
        cout << "ERROR: No existe ningun partido con ID " << id << "." << endl;
        return;
    }

    mostrarPartido(p, s);

    cout << "Ingrese los puntos/goles del equipo LOCAL: ";
    cin >> ptosLocal;
    cout << "Ingrese los puntos/goles del equipo VISITANTE: ";
    cin >> ptosVisitante;
    cout << "Ingrese el estado (PROGRAMADO, EN JUEGO, FINALIZADO): ";
    cin.ignore(numeric_limits<streamsize>::max(), '\n');
    cin.getline(estado, 12);

    char confirmacion;
    cout << "\n¿Guardar cambios? (S/N): ";
    cin >> confirmacion;

    if (toupper(confirmacion) == 'S') {
        actualizarPartido(s, id, ptosLocal, ptosVisitante, estado);
        cout << "Exito: Resultado del partido actualizado correctamente." << endl;
    } else {
        cout << "Actualizacion cancelada." << endl;
    }
}

void menuEliminarPartido(SistemaDeportivo* s) {
    int id;
    char confirmacion;
    cout << "\n--- ELIMINAR PARTIDO ---" << endl;
    cout << "Ingrese el ID del partido a eliminar: ";
    cin >> id;

    Partido* p = buscarPartidoPorID(s, id);
    if (p == nullptr) {
        cout << "ERROR: No existe ningun partido con ID " << id << "." << endl;
        return;
    }

    mostrarPartido(p, s);
    cout << "¿Seguro que desea eliminar este partido? (S/N): ";
    cin >> confirmacion;

    if (toupper(confirmacion) == 'S') {
        eliminarPartido(s, id);
        cout << "Exito: Partido eliminado correctamente." << endl;
    } else {
        cout << "Eliminacion cancelada." << endl;
    }
}


// ==========================================
// --- MENÚS PRINCIPALES ---
// ==========================================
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
        
        if (cin.fail()) {
            cin.clear();
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            opcion = -1;
        }
        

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

void menuGestionJugadores(SistemaDeportivo* s) {
    int opcion;
    do {
        cout << "\n===========================================" << endl;
        cout << "        GESTION DE JUGADORES               " << endl;
        cout << "===========================================" << endl;
        cout << "  1. Registrar jugador                     " << endl;
        cout << "  2. Buscar jugador                        " << endl;
        cout << "  3. Actualizar jugador                    " << endl;
        cout << "  4. Listar jugadores (todos)              " << endl;
        cout << "  5. Listar jugadores por equipo           " << endl;
        cout << "  6. Eliminar jugador                      " << endl;
        cout << "  0. Volver al menu principal              " << endl;
        cout << "===========================================" << endl;
        cout << "Seleccione una opcion: ";
        cin >> opcion;
        
        if (cin.fail()) {
            cin.clear();
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            opcion = -1;
        }
        

        switch (opcion) {
            case 1: menuRegistrarJugador(s); break;
            case 2: menuBuscarJugador(s); break;
            case 3: menuActualizarJugador(s); break;
            case 4: menuListarJugadores(s); break;
            case 5: menuListarJugadoresPorEquipo(s); break;
            case 6: menuEliminarJugador(s); break;
            case 0: cout << "Volviendo al menu principal..." << endl; break;
            default: cout << "Opcion invalida. Intente de nuevo." << endl;
        }
    } while (opcion != 0);
}

void menuGestionPartidos(SistemaDeportivo* s) {
    int opcion;
    do {
        cout << "\n===========================================" << endl;
        cout << "         GESTION DE PARTIDOS               " << endl;
        cout << "===========================================" << endl;
        cout << "  1. Registrar partido                     " << endl;
        cout << "  2. Listar todos los partidos             " << endl;
        cout << "  3. Actualizar resultado                  " << endl;
        cout << "  4. Eliminar partido                      " << endl;
        cout << "  0. Volver al menu principal              " << endl;
        cout << "===========================================" << endl;
        cout << "Seleccione una opcion: ";
        cin >> opcion;
        
        if (cin.fail()) {
            cin.clear();
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            opcion = -1;
        }
        

        switch (opcion) {
            case 1: menuRegistrarPartido(s); break;
            case 2: menuListarPartidos(s); break;
            case 3: menuActualizarPartido(s); break;
            case 4: menuEliminarPartido(s); break;
            case 0: cout << "Volviendo al menu principal..." << endl; break;
            default: cout << "Opcion invalida. Intente de nuevo." << endl;
        }
    } while (opcion != 0);
}

// ==========================================
// --- PUNTO DE ENTRADA ---
// ==========================================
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
        cout << "  2. Gestion de Jugadores                  " << endl;
        cout << "  3. Gestion de Partidos                   " << endl;
        cout << "  4. Tabla de Posiciones  (En construccion)" << endl;
        cout << "  0. Salir                                 " << endl;
        cout << "===========================================" << endl;
        cout << "Seleccione una opcion: ";
        cin >> opcion;
    
        if (cin.fail()) {
            cin.clear();
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            opcion = -1;
        }
        
        switch (opcion) {
            case 1: menuGestionEquipos(&miSistema); break;
            case 2: menuGestionJugadores(&miSistema); break;
            case 3: menuGestionPartidos(&miSistema); break;
            case 4: cout << "\n[!] Funcion en desarrollo para proximos dias.\n"; break;
            case 0: cout << "\nCerrando sistema..." << endl; break;
            default: cout << "Opcion invalida. Intente de nuevo." << endl;
        }
    } while (opcion != 0);

    liberarSistema(&miSistema);
    cout << "Memoria dinamica liberada con exito." << endl;
    
    return 0;
    }