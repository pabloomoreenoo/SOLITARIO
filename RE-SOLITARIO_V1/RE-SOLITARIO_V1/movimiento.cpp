#include"movimiento.h"

Movimiento::Movimiento(int f, int c) {
	fila = f; 
	columna = c; 
	cont = 0; 
	dir_activa = INDETERMINADA; 
}

int Movimiento::valor_fila() const {
	return fila; 
}

int Movimiento::valor_columna() const {
	return columna; 
}

Direccion Movimiento::valor_dir_activa() const {
	return dir_activa; 
}

void Movimiento::fijar_dir_activa(Direccion d) {
	dir_activa = d; 
}

void Movimiento::insertar_dir(Direccion d) {
	direcciones[cont] = d; 
	cont++; 
}

int Movimiento::valor_num_dirs() const {
	return cont; 
}

Direccion Movimiento::valor_direccion(int i) const {
	return direcciones[i]; 
}

