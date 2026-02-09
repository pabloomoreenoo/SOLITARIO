#pragma once
#include "colores.h"
#include "Tablero.h"
#include "Movimiento.h"

const int DEFAULT_COLOR = -1;
typedef int tMatrizFichas[MAXDIM * MAXDIM][DIM];

class Juego {
private:
	Tablero tablero;
	int f_meta, c_meta;
	Estado estado;
	int n_fichas;
	void ejecuta_movimiento(const Movimiento& mov);
	void nuevo_estado();
	bool hay_ganador() const;
	bool hay_movimientos() const;

	
	//MÉTODOS PARA PINTAR EL TABLERO
	void color_fondo(int color) const;
	void pinta_cabecera() const;
	void pinta_linea(char esquinaIzda, char cruce, char esquinaDer) const;
	void pinta_borde_celda(int fila) const;
	void pinta_centro_celda(int fila) const;


	//METODOS IMPLEMENTADOS PARA LA PARTE 2
	bool movimiento_inverso(); 
	int eligeFila(); 
	int eligeCol(); 
	void eligeFicha(int& fila, int& col); 
	bool pos_invertible(int f, int c);
	void ejecuta_movimiento_inverso(const Movimiento& mov);
	void creaTableroAleatorio(); 

public:
	Juego();
	Juego(int movimientos); 
	bool posicion_valida(int f, int c) const;
	void cargar(ifstream& entrada);
	void posibles_movimientos(Movimiento& mov) const;
	Estado valor_estado() const;
	void jugar(const Movimiento& mov);
	void mostrar() const;
	void salvarJuego(ofstream& salida); 
};