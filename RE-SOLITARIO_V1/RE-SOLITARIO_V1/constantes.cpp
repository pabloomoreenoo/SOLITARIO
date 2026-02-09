#include"constantes.h"



string dirToString(Direccion d) {

	string s;
	switch (d) {
	case ARRIBA:
		s = "ARRIBA";
		break;
	case ABAJO:
		s = "ABAJO";
		break;
	case IZQUIERDA:
		s = "IZQUIERDA";
		break;
	case DERECHA:
		s = "DERECHA";
		break;
	case INDETERMINADA:
		s = "INDETERMINADA";
		break;
	}
	return s;

}

int celdaToInt(Celda c) {
	int v; 
	switch (c) {
	case NULA: 
		v = 0; 
		break; 
	case VACIA:
		v = 1; 
		break; 
	case FICHA:
		v = 2; 
		break; 
	}
	return v;
}