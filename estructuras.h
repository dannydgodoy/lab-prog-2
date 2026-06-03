#ifndef ESTRUCTURAS_H
#define ESTRUCTURAS_H

struct Torneo {
    char nombre[100];       
    char deporte[50];       
    char formato[20];       
    char fechaInicio[11];   
    char fechaFin[11];      
};

struct Equipo {
    int  id;                
    char nombre[100];       
    char ciudad[100];       
    char entrenador[100];   
    int  puntos;            
    int  victorias;         
    int  empates;           
    int  derrotas;          
    int  puntosAFavor;      
    int  puntosEnContra;    
    char fechaRegistro[11]; 
};

struct Jugador {
    int  id;                
    int  idEquipo;          
    char nombre[100];       
    char cedula[20];        
    char posicion[20];      
    int  edad;              
    int  numeroDorsal;      
    char fechaRegistro[11]; 
};

struct Partido {
    int  id;                  
    int  idEquipoLocal;       
    int  idEquipoVisitante;   
    int  puntosLocal;         
    int  puntosVisitante;     
    char fecha[11];           
    char estado[12];          
    char descripcion[200];    
};


struct SistemaDeportivo {
    Torneo torneo;              
    
    Equipo* equipos;           
    int      numEquipos;        
    int      capacidadEquipos;  
    
    Jugador* jugadores;         
    int      numJugadores;      
    int      capacidadJugadores;
    
    Partido* partidos;          
    int      numPartidos;       
    int      capacidadPartidos; 
    
    int siguienteIdEquipo;      
    int siguienteIdJugador;     
    int siguienteIdPartido;     
};

#endif




























































