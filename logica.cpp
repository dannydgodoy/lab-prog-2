#include <iostream>
#include <cstring>
#include "estructuras.h"

using namespace std;


//    INICIALIZACIÓN Y LIBERACIÓN 

void inicializarSistema(SistemaDeportivo* s, Torneo torneo) {
    s->torneo = torneo;
    
    s->capacidadEquipos = 10;
    s->numEquipos = 0;
    s->equipos = new Equipo[s->capacidadEquipos];
    
    s->capacidadJugadores = 20;
    s->numJugadores = 0;
    s->jugadores = new Jugador[s->capacidadJugadores];
    
    s->capacidadPartidos = 10;
    s->numPartidos = 0;
    s->partidos = new Partido[s->capacidadPartidos];
    
    s->siguienteIdEquipo = 1;
    s->siguienteIdJugador = 1;
    s->siguienteIdPartido = 1;
}

void liberarSistema(SistemaDeportivo* s) {
    delete[] s->equipos;
    delete[] s->jugadores;
    delete[] s->partidos;
}


//   LÓGICA DE EQUIPOS 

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
        if (strcmp(s->equipos[i].nombre, nombre) == 0) return nullptr;
    }
    if (s->numEquipos == s->capacidadEquipos) {
        redimensionarEquipos(s);
    }
    int pos = s->numEquipos;
    s->equipos[pos].id = s->siguienteIdEquipo++;
    strcpy(s->equipos[pos].nombre, nombre);
    strcpy(s->equipos[pos].ciudad, ciudad);
    strcpy(s->equipos[pos].entrenador, entrenador);
    strcpy(s->equipos[pos].fechaRegistro, "2026-06-03");
    s->numEquipos++;
    return &s->equipos[pos];
}

Equipo* buscarEquipoPorID(SistemaDeportivo* s, int id) {
    for (int i = 0; i < s->numEquipos; i++) {
        if (s->equipos[i].id == id) return &s->equipos[i];
    }
    return nullptr;
}

Equipo** buscarEquiposPorNombre(SistemaDeportivo* s, const char* subcadena, int* cantidad) {
    *cantidad = 0;
    for (int i = 0; i < s->numEquipos; i++) {
        if (strstr(s->equipos[i].nombre, subcadena) != nullptr) (*cantidad)++;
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
    strcpy(eq->nombre, equipoActualizado.nombre);
    strcpy(eq->ciudad, equipoActualizado.ciudad);
    strcpy(eq->entrenador, equipoActualizado.entrenador);
    return true;
}

bool eliminarEquipo(SistemaDeportivo* s, int id) {
    int pos = -1;
    for (int i = 0; i < s->numEquipos; i++) {
        if (s->equipos[i].id == id) { pos = i; break; }
    }
    if (pos == -1) return false;
    for (int i = pos; i < s->numEquipos - 1; i++) {
        s->equipos[i] = s->equipos[i + 1];
    }
    s->numEquipos--;
    return true;
}


 // LÓGICA DE JUGADORES

void redimensionarJugadores(SistemaDeportivo* s) {
    int nuevaCapacidad = s->capacidadJugadores * 2;
    Jugador* nuevosJugadores = new Jugador[nuevaCapacidad]; 
    for (int i = 0; i < s->numJugadores; i++) {
        nuevosJugadores[i] = s->jugadores[i];
    }
    delete[] s->jugadores; 
    s->jugadores = nuevosJugadores; 
    s->capacidadJugadores = nuevaCapacidad;
}

Jugador* agregarJugador(SistemaDeportivo* s, int idEquipo, const char* nombre, const char* cedula, const char* posicion, int edad, int numeroDorsal) {
    Equipo* eq = buscarEquipoPorID(s, idEquipo);
    if (eq == nullptr) return nullptr; 
    for (int i = 0; i < s->numJugadores; i++) {
        if (strcmp(s->jugadores[i].cedula, cedula) == 0) return nullptr; 
    }
    for (int i = 0; i < s->numJugadores; i++) {
        if (s->jugadores[i].idEquipo == idEquipo && s->jugadores[i].numeroDorsal == numeroDorsal) return nullptr;
    }
    if (s->numJugadores == s->capacidadJugadores) redimensionarJugadores(s);
    
    int pos = s->numJugadores; 
    s->jugadores[pos].id = s->siguienteIdJugador++;
    s->jugadores[pos].idEquipo = idEquipo;
    strcpy(s->jugadores[pos].nombre, nombre); 
    strcpy(s->jugadores[pos].cedula, cedula); 
    strcpy(s->jugadores[pos].posicion, posicion);
    s->jugadores[pos].edad = edad;
    s->jugadores[pos].numeroDorsal = numeroDorsal;
    strcpy(s->jugadores[pos].fechaRegistro, "2026-06-03"); 
    
    s->numJugadores++; 
    return &s->jugadores[pos]; 
}

Jugador* buscarJugadorPorID(SistemaDeportivo* s, int id) {
    for (int i = 0; i < s->numJugadores; i++) {
        if (s->jugadores[i].id == id) return &s->jugadores[i];
    }
    return nullptr;
}

Jugador** buscarJugadoresPorNombre(SistemaDeportivo* s, const char* subcadena, int* cantidad) {
    *cantidad = 0;
    for (int i = 0; i < s->numJugadores; i++) {
        if (strstr(s->jugadores[i].nombre, subcadena) != nullptr) (*cantidad)++;
    }
    if (*cantidad == 0) return nullptr;
    Jugador** lista = new Jugador*[*cantidad];
    int pos = 0;
    for (int i = 0; i < s->numJugadores; i++) {
        if (strstr(s->jugadores[i].nombre, subcadena) != nullptr) {
            lista[pos++] = &s->jugadores[i];
        }
    }
    return lista;
}

Jugador** listarJugadores(SistemaDeportivo* s, int* cantidad) {
    *cantidad = s->numJugadores;
    if (*cantidad == 0) return nullptr;
    Jugador** lista = new Jugador*[*cantidad];
    for (int i = 0; i < s->numJugadores; i++) {
        lista[i] = &s->jugadores[i];
    }
    return lista;
}

Jugador** listarJugadoresPorEquipo(SistemaDeportivo* s, int idEquipo, int* cantidad) {
    *cantidad = 0;
    for (int i = 0; i < s->numJugadores; i++) {
        if (s->jugadores[i].idEquipo == idEquipo) (*cantidad)++;
    }
    if (*cantidad == 0) return nullptr;
    Jugador** lista = new Jugador*[*cantidad];
    int pos = 0;
    for (int i = 0; i < s->numJugadores; i++) {
        if (s->jugadores[i].idEquipo == idEquipo) {
            lista[pos++] = &s->jugadores[i];
        }
    }
    return lista;
}

bool actualizarJugador(SistemaDeportivo* s, int id, Jugador jugadorActualizado) {
    Jugador* jug = buscarJugadorPorID(s, id);
    if (jug == nullptr) return false;
    for (int i = 0; i < s->numJugadores; i++) {
        if (s->jugadores[i].idEquipo == jug->idEquipo && 
            s->jugadores[i].numeroDorsal == jugadorActualizado.numeroDorsal && 
            s->jugadores[i].id != id) {
            return false; 
        }
    }
    strcpy(jug->nombre, jugadorActualizado.nombre);
    strcpy(jug->posicion, jugadorActualizado.posicion);
    jug->edad = jugadorActualizado.edad;
    jug->numeroDorsal = jugadorActualizado.numeroDorsal;
    return true;
}

bool eliminarJugador(SistemaDeportivo* s, int id) {
    int pos = -1;
    for (int i = 0; i < s->numJugadores; i++) {
        if (s->jugadores[i].id == id) { pos = i; break; }
    }
    if (pos == -1) return false;
    for (int i = pos; i < s->numJugadores - 1; i++) {
        s->jugadores[i] = s->jugadores[i + 1];
    }
    s->numJugadores--;
    return true;

}
// LÓGICA DE PARTIDOS ---


void redimensionarPartidos(SistemaDeportivo* s) {
    int nuevaCapacidad = s->capacidadPartidos * 2;
    Partido* nuevosPartidos = new Partido[nuevaCapacidad];
    for (int i = 0; i < s->numPartidos; i++) {
        nuevosPartidos[i] = s->partidos[i];
    }
    delete[] s->partidos;
    s->partidos = nuevosPartidos;
    s->capacidadPartidos = nuevaCapacidad;
}

Partido* agregarPartido(SistemaDeportivo* s, int idLocal, int idVisitante, const char* fecha, const char* descripcion) {
    Equipo* eqLocal = buscarEquipoPorID(s, idLocal);
    Equipo* eqVisitante = buscarEquipoPorID(s, idVisitante);

    if (eqLocal == nullptr || eqVisitante == nullptr) return nullptr; // Uno o ambos no existen
    if (idLocal == idVisitante) return nullptr; // No pueden jugar contra sí mismos

    if (s->numPartidos == s->capacidadPartidos) {
        redimensionarPartidos(s);
    }

    int pos = s->numPartidos;
    s->partidos[pos].id = s->siguienteIdPartido++;
    s->partidos[pos].idEquipoLocal = idLocal;
    s->partidos[pos].idEquipoVisitante = idVisitante;
    s->partidos[pos].puntosLocal = 0; // Arrancan 0-0
    s->partidos[pos].puntosVisitante = 0;
    strcpy(s->partidos[pos].fecha, fecha);
    strcpy(s->partidos[pos].estado, "PROGRAMADO"); 
    strcpy(s->partidos[pos].descripcion, descripcion);

    s->numPartidos++;
    return &s->partidos[pos];
}

Partido* buscarPartidoPorID(SistemaDeportivo* s, int id) {
    for (int i = 0; i < s->numPartidos; i++) {
        if (s->partidos[i].id == id) return &s->partidos[i];
    }
    return nullptr;
}

Partido** listarPartidos(SistemaDeportivo* s, int* cantidad) {
    *cantidad = s->numPartidos;
    if (*cantidad == 0) return nullptr;

    Partido** lista = new Partido*[*cantidad];
    for (int i = 0; i < s->numPartidos; i++) {
        lista[i] = &s->partidos[i];
    }
    return lista;
}

bool actualizarPartido(SistemaDeportivo* s, int id, int puntosLocal, int puntosVisitante, const char* estado) {
    Partido* p = buscarPartidoPorID(s, id);
    if (p == nullptr) return false;

    p->puntosLocal = puntosLocal;
    p->puntosVisitante = puntosVisitante;
    strcpy(p->estado, estado);

    return true;
}

bool eliminarPartido(SistemaDeportivo* s, int id) {
    int pos = -1;
    for (int i = 0; i < s->numPartidos; i++) {
        if (s->partidos[i].id == id) { pos = i; break; }
    }
    if (pos == -1) return false;

    for (int i = pos; i < s->numPartidos - 1; i++) {
        s->partidos[i] = s->partidos[i + 1];
    }
    s->numPartidos--;
    return true;
}