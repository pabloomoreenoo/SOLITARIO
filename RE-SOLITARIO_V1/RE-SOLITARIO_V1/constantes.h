#pragma once
#include<iostream>
#include<fstream>
#include<iomanip>
#include<string>
#include<time.h>

using namespace std; 

const int NO_LOGIN = -1; 
const int NUMDIR = 4;
const int DIM = 2;
const int DIRS[NUMDIR][DIM] = { -1,0,1,0,0,-1,0,1 };
const int MAXDIM = 10;
const int NUM_JUEGOS = 10; 
const int NUM_JUGADORES = 5; 
typedef enum { ARRIBA, ABAJO, IZQUIERDA, DERECHA, INDETERMINADA } Direccion;
typedef enum { JUGANDO, GANADOR, BLOQUEO } Estado;
typedef enum { NULA, VACIA, FICHA } Celda;

string dirToString(Direccion d);
int celdaToInt(Celda c); 