#include <iostream>
#include <cstring>
#include "estructuras.h"

using namespace std;


void inicializarSistema(SistemaDeportivo* s, Torneo torneo) {
    s->torneo = torneo;

    s->capacidadEquipos = 4;
    s->equipos = new Equipo[s->capacidadEquipos];
    s->numEquipos = 0;
    s->siguienteIdEquipo = 1;

    s->capacidadJugadores = 4;
    s->jugadores = new Jugador[s->capacidadJugadores];
    s->numJugadores = 0;
    s->siguienteIdJugador = 1;

    s->capacidadPartidos = 4;
    s->partidos = new Partido[s->capacidadPartidos];
    s->numPartidos = 0;
    s->siguienteIdPartido = 1;
}

void liberarSistema(SistemaDeportivo* s) {
    delete[] s->equipos;
    delete[] s->jugadores;
    delete[] s->partidos;

    s->equipos = nullptr;
    s->jugadores = nullptr;
    s->partidos = nullptr;
}


void redimensionarEquipos(SistemaDeportivo* s) {
    int nuevaCapacidad = s->capacidadEquipos * 2;
    Equipo* nuevosEquipos = new Equipo[nuevaCapacidad]; 
    
    for (int i = 0; i < s->numEquipos; i++) {
        nuevosEquipos[i] = s->equipos[i];
    }
    
    delete[] s->equipos; 
    s->equipos = nuevosEquipos; 
    s->capacidadEquipos = nuevaCapacidad;
}


Equipo* agregarEquipo(SistemaDeportivo* s, const char* nombre, const char* ciudad, const char* entrenador) {
    
    for (int i = 0; i < s->numEquipos; i++) {
        if (strcmp(s->equipos[i].nombre, nombre) == 0) {
            return nullptr; 
        }
    }

    if (s->numEquipos == s->capacidadEquipos) {
        redimensionarEquipos(s);
    }

    int pos = s->numEquipos; 
    
    s->equipos[pos].id = s->siguienteIdEquipo;
    strcpy(s->equipos[pos].nombre, nombre);
    strcpy(s->equipos[pos].ciudad, ciudad);
    strcpy(s->equipos[pos].entrenador, entrenador);
    
    s->equipos[pos].puntos = 0;
    s->equipos[pos].victorias = 0;
    s->equipos[pos].empates = 0;
    s->equipos[pos].derrotas = 0;
    s->equipos[pos].puntosAFavor = 0;
    s->equipos[pos].puntosEnContra = 0;
    strcpy(s->equipos[pos].fechaRegistro, "2026-06-02"); 

    s->numEquipos++;
    s->siguienteIdEquipo++;

    return &s->equipos[pos]; 

}

// --- BÚSQUEDA Y LISTADO DE EQUIPOS ---

// Retorna puntero al equipo con ese ID, o nullptr si no existe [cite: 140, 141]
Equipo* buscarEquipoPorID(SistemaDeportivo* s, int id) {
    for (int i = 0; i < s->numEquipos; i++) {
        if (s->equipos[i].id == id) {
            return &s->equipos[i]; // Retornamos la dirección de memoria exacta
        }
    }
    return nullptr;
}

Equipo** buscarEquiposPorNombre(SistemaDeportivo* s, const char* subcadena, int* cantidad) {
    *cantidad = 0;
    
    // 1. Primero contamos cuántos coinciden para saber de qué tamaño crear el arreglo dinámico
    for (int i = 0; i < s->numEquipos; i++) {
        if (strstr(s->equipos[i].nombre, subcadena) != nullptr) {
            (*cantidad)++;
        }
    }
    
    if (*cantidad == 0) return nullptr;
    
    Equipo** lista = new Equipo*[*cantidad];
    int pos = 0;
    
    for (int i = 0; i < s->numEquipos; i++) {
        if (strstr(s->equipos[i].nombre, subcadena) != nullptr) {
            lista[pos++] = &s->equipos[i];
        }
    }
    return lista;
}

Equipo** listarEquipos(SistemaDeportivo* s, int* cantidad) {
    *cantidad = s->numEquipos;
    if (*cantidad == 0) return nullptr;
    
    Equipo** lista = new Equipo*[*cantidad];
    for (int i = 0; i < s->numEquipos; i++) {
        lista[i] = &s->equipos[i];
    }
    return lista;
}


bool actualizarEquipo(SistemaDeportivo* s, int id, Equipo equipoActualizado) {
    Equipo* eq = buscarEquipoPorID(s, id);
    if (eq == nullptr) return false;
    
    // Solo actualizamos los datos básicos permitidos
    strcpy(eq->nombre, equipoActualizado.nombre);
    strcpy(eq->ciudad, equipoActualizado.ciudad);
    strcpy(eq->entrenador, equipoActualizado.entrenador);
    
    return true; // Éxito
}

bool eliminarEquipo(SistemaDeportivo* s, int id) {
    Equipo* eq = buscarEquipoPorID(s, id);
    if (eq == nullptr) return false;
    
    for (int i = 0; i < s->numPartidos; i++) {
        if (s->partidos[i].idEquipoLocal == id || s->partidos[i].idEquipoVisitante == id) {
            return false; // Rechaza la eliminación
        }
    }
    
    int posicionArreglo = -1;
    for (int i = 0; i < s->numEquipos; i++) {
        if (s->equipos[i].id == id) {
            posicionArreglo = i;
            break;
        }
    }
    
    for (int i = posicionArreglo; i < s->numEquipos - 1; i++) {
        s->equipos[i] = s->equipos[i + 1];
    }
    
    s->numEquipos--; // Reducimos el contador lógico
    return true;
}

