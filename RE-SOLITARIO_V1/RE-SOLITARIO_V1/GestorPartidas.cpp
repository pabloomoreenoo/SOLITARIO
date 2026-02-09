#include"GestorPartidas.h"

GestorPartidas::GestorPartidas() {
	jugador_activo = NO_LOGIN; 
	
} //crea un gestor vacío

GestorPartidas::~GestorPartidas() {
	for (int i = 0; i < jugadores.valor_cont(); i++) {
		Jugador *jugador = jugadores.valor_jugador(i); 
		for (int j = 0; j < jugador->valor_cont(); j++) {
			Juego* partida = jugador->valor_juego(j);
			delete partida; 
			partida = NULL; 
		}
		delete jugador; 
		jugador = NULL; 
	}
}

void GestorPartidas::cargar(ifstream& entrada) {
	int num_jugadores, num_partidas; 
	entrada >> num_jugadores; 
	for (int i = 0; i < num_jugadores; i++) {
		string id_jugador;
		entrada >> id_jugador; 
		Jugador* jug = new Jugador(id_jugador);
		jugadores.insertar_ord(jug, i); 
		
		entrada >> num_partidas;  

		for (int j = 0; j < num_partidas; j++) { 
			Juego* juego = new Juego();
			juego->cargar(entrada);
			jug->insertar_final(juego); 
		}
		
	}
	
}

void GestorPartidas::salvar(ofstream& salida) {
	int num_jugadores = jugadores.valor_cont(); 
	salida << num_jugadores; 
	salida << endl; 
	for (int i = 0; i < num_jugadores; i++) {
		Jugador* jug = jugadores.valor_jugador(i); 
		string id = jug->valor_idJugador(); 
		salida << id; 
		salida << endl; 
		int num_partidas = jug->valor_cont(); 
		salida << num_partidas; 
		salida << endl; 
		for (int j = 0; j < num_partidas; j++) {
			Juego* juego = jug->valor_juego(j); 
			juego->salvarJuego(salida);
		}
	}
}


void GestorPartidas::login(const string& idJugador) {
	Jugador* jug = new Jugador(idJugador); 
	int pos; 
	bool no_existe = jugadores.insertar_ord(jug, pos); 
	if (!no_existe) {
		delete jug; 
		jug = NULL; 
	}
	jugador_activo = pos; 
}

void GestorPartidas::logout() {
	Jugador *jug = jugadores.valor_jugador(jugador_activo); 
	if (tiene_juegos()) {
		for (int i = 0; i < jug->valor_cont(); i++) {
			eliminar_juego(i);
		}
	}

	delete jug;
	jug = NULL;
	jugadores.eliminar(jugador_activo);
}

bool GestorPartidas::tiene_juegos() const {
	return !(jugadores.no_tiene_juegos(jugador_activo)); 
}

void GestorPartidas::mostrar_juegos() const {
	Jugador* jug = jugadores.valor_jugador(jugador_activo); 
	for (int i = 0; i < jug->valor_cont(); i++) {
		Juego* juego = jug->valor_juego(i); 
		cout << YELLOW << i + 1 << ".--------------------------------------------" << endl;
		juego->mostrar();

		cout << endl << endl << endl; 
	}
}

int GestorPartidas::insertar_juego_aleatorio(int movimientos) {
	Juego *juego = new Juego(movimientos); 
	Jugador *jug = jugadores.valor_jugador(jugador_activo); 
	jug->insertar_final(juego); 
	return jug->valor_cont(); 
}

Juego* GestorPartidas::valor_juego(int j) {
	Jugador* jug = jugadores.valor_jugador(jugador_activo); 
	return jug->valor_juego(j); 
}

void GestorPartidas::eliminar_juego(int j) {
	Juego* juego = valor_juego(j); 
	delete juego; 
	juego = NULL;
	Jugador* jug = jugadores.valor_jugador(jugador_activo); 
	jug->eliminar(j); 
}

int GestorPartidas::numPartidasJug() {
	
	return jugadores.damePartidasJugador(jugador_activo); 
}
