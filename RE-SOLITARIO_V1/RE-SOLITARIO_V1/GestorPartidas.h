#pragma once
#include"ListaOrdenadaJugadores.h"
#include"checkML.h"

class GestorPartidas {
private:
	int jugador_activo; // posición del jugador que ha hecho login
	ListaOrdJugadores jugadores;
public:
	GestorPartidas(); // crea un gestor vacío
	~GestorPartidas();
	void cargar(ifstream& entrada);
	void salvar(ofstream& salida);
	void login(const string& idJugador);
	void logout();
	bool tiene_juegos() const;
	void mostrar_juegos() const;
	int insertar_juego_aleatorio(int movimientos);
	Juego* valor_juego(int j);
	void eliminar_juego(int j);
	int numPartidasJug(); 
};
