#include"ListaOrdenadaJugadores.h"


ListaOrdJugadores::ListaOrdJugadores() {
	cont = 0; 
}

ListaOrdJugadores::~ListaOrdJugadores() {
	cont = 0;
}

bool ListaOrdJugadores::insertar_ord(Jugador* jug, int& pos) {

	bool b = buscaJugador(jug->valor_idJugador(), this->jugadores, pos);
	if (!b) {
		jugadores[pos] = jug;
		cont++;
		return true; 
	}
	else {
		return false;
	}
}

void ListaOrdJugadores::eliminar(int pos) {
	for (int i = pos; i < cont - 1; i++){
		jugadores[i] = jugadores[i + 1]; 
	}
	cont--; 
}

int ListaOrdJugadores::valor_cont() const {
	return cont;
}

Jugador* ListaOrdJugadores::valor_jugador(int i) const {
	return jugadores[i]; 
}

bool ListaOrdJugadores::no_tiene_juegos(int p) const {
	return jugadores[p]->no_tiene_juegos(); 
}

bool ListaOrdJugadores::no_tiene_jugadores() const {
	return cont == 0; 
}

void ListaOrdJugadores::eliminar_final() {
	cont--; 
}

bool ListaOrdJugadores::buscaJugador(string id, Jugador* jugadores[], int& pos) {
	pos = cont; 
	int i = 0; 
	bool e = false; 
	while (i < cont && !e) {
		if (jugadores[i]->valor_idJugador() == id) {
			e = true; 
			pos = i; 
		}
		i++; 
	}
	return e; 
};

int ListaOrdJugadores::damePartidasJugador(int i) {
	return jugadores[i]->valor_cont(); 
}
