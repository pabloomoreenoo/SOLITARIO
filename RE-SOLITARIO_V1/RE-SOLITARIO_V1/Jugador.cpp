#include"Jugador.h"

Jugador::Jugador(string idUs) {
	idJugador = idUs; 
	cont = 0; 
}

Jugador::~Jugador() {
	idJugador = ""; 
	cont = 0; 
}

void Jugador::insertar_final(Juego* j) {
	partidas[cont] = j; 
	cont++; 
}

string Jugador::valor_idJugador() const {
	return idJugador; 
}

int Jugador::valor_cont() const {
	return cont; 
}

Juego* Jugador::valor_juego(int i) const {
	return partidas[i]; 
}

bool Jugador::no_tiene_juegos() const {
	return cont == 0;
}

void Jugador::eliminar(int p) {
	for (int i = p; i < cont-1; i++) {
		partidas[i] = partidas[i + 1]; 
	}
	cont--; 
}
