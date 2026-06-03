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