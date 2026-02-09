#include "colores.h"
#include"juego.h"
#include"constantes.h"
#include"GestorPartidas.h"
#include <iomanip>
#include <iostream>

using namespace std;

/*
* Esto es un ejemplo de cómo pintar un tablero constante
* con el mismo formato que aparece en el enunciado de la
* práctica.
* Las funciones que aparecen a continuación hacen uso de
* varias constantes, para el tablero y sus dimensiones,
* o la posición de la meta.
* En la práctica, esas funciones seguramente sean métodos
* de una clase con acceso a esos datos del juego.
*/

Movimiento leer_movimiento(Juego* solitario, bool& seguir);
void elegirDireccion(Movimiento& mov);
void muestraResultado(Juego* solitario, string& s, bool& jugar, GestorPartidas &gp, int indice);
void ejecucionDeJuego(Juego* solitario);
int menu();


int main() {
	_CrtSetDbgFlag(_CRTDBG_ALLOC_MEM_DF | _CRTDBG_LEAK_CHECK_DF);
	GestorPartidas gp;
	ifstream archivo;
	ofstream salida;
	bool termina = false;
	string idJug, s1;
	int indiceJuego;

	while (!termina) {
		archivo.open("partidas.txt");
		if (!archivo.is_open()) {
			cout << "No se ha encontrado el archivo deseado " << endl;
		}
		else {
			gp.cargar(archivo);
			cout << "Usuario (FIN para terminar): " << endl;
			cin >> idJug;
			if (idJug == "FIN") {
				termina = true;
			}
			else {
				gp.login(idJug);

				Juego* solitario;
				if (gp.tiene_juegos()) {
					cout << ROSE << "---------------- PARTIDAS DISPONIBLES ----------------" << endl;
					cout << RESET;
					int num_partidas = gp.numPartidasJug();
					gp.mostrar_juegos();

					int op;
					do {
						cout << "Elije una partida o 0 para crear una nueva aleatoria: ";
						cin >> op;
					} while (op < 0 || op > num_partidas);


					system("cls"); //borra consola

					if (op == 0) {
						int n;
						cout << "Introduzca el numero de movimientos del que desea disponer" << endl;
						cin >> n;

						int i = gp.insertar_juego_aleatorio(n);
						indiceJuego = i - 1;
						//gp.mostrar_juegos();

						system("cls"); //borra consola

						solitario = gp.valor_juego(indiceJuego);
						ejecucionDeJuego(solitario);

					}
					else {

						indiceJuego = op - 1;
						solitario = gp.valor_juego(indiceJuego);
						ejecucionDeJuego(solitario);

					}
				}
				else {
					int n;
					cout << "Introduzca el numero de movimientos del que desea disponer" << endl;
					cin >> n;
					int i = gp.insertar_juego_aleatorio(n);
					//gp.mostrar_juegos();
					indiceJuego = i - 1;
					solitario = gp.valor_juego(indiceJuego);
					ejecucionDeJuego(solitario);

				}
				muestraResultado(solitario, s1, termina, gp, indiceJuego);
			}
		}
	}
	cout << "A contunuacion, cerramos sesion con su usuario" << endl; 
	gp.logout(); 
	salida.open("partidas.txt");
	if (salida.is_open()) {
		gp.salvar(salida);
	}

	cout << "usuario '" << idJug << "' desregistrado" << endl; 

	return 0; 
}

void ejecucionDeJuego(Juego* solitario) {

	bool seguir = true; 
	solitario->mostrar();

	do {
		
		Movimiento movimiento = leer_movimiento(solitario, seguir);
		if (seguir) {
			solitario->jugar(movimiento);
			solitario->mostrar();
		}
		
	} while (solitario->valor_estado() == JUGANDO && seguir);
}


Movimiento leer_movimiento(Juego* solitario, bool& seguir) {

	int fila, col;
	Movimiento mov = Movimiento(0, 0);
	cout << "Selecciona una FICHA (fila y columna, 0 para salir):";
	cin >> fila;
	if (fila == 0) {
		seguir = false;
	}
	else {
		cin >> col;
		fila--;
		col--;
		cout << endl;
		mov = Movimiento(fila, col);



		while (mov.valor_dir_activa() == INDETERMINADA && seguir) {

			if (solitario->posicion_valida(fila, col)) {

				solitario->posibles_movimientos(mov);

				if (mov.valor_num_dirs() == 0) {
					cout << "Selecciona una FICHA (fila y columna, 0 para salir): ";
					cin >> fila;
					if (fila == 0) {
						seguir = false;
					}
					else {
						cin >> col;
						fila--;
						col--;
						cout << endl;
						mov = Movimiento(fila, col);
					}

				}
				else if (mov.valor_num_dirs() == 1) {
					Direccion d = mov.valor_direccion(0);
					mov.fijar_dir_activa(d);
				}
				else {
					elegirDireccion(mov);
				}

			}
			else {
				cout << "Selecciona una FICHA (fila y columna, 0 para salir): ";
				cin >> fila;
				if (fila == 0) {
					seguir = false;
				}
				else {
					cin >> col;
					fila--;
					col--;
					cout << endl;
					mov = Movimiento(fila, col);
				}

			}
		}
	}
	return mov;
}

void elegirDireccion(Movimiento& mov) {

	int op;
	do {

		cout << "Selecciona direccion: " << endl;

		for (int i = 0; i < mov.valor_num_dirs();i++) {
			cout << i + 1 << " - " << dirToString(mov.valor_direccion(i)) << endl;
		}

		cin >> op;

	} while (op < 1 || op > mov.valor_num_dirs());

	mov.fijar_dir_activa(mov.valor_direccion(op - 1));

}


void muestraResultado(Juego* solitario, string& s, bool& jugar, GestorPartidas& gp, int indice) {
	ofstream salida; 
	if (solitario->valor_estado() == BLOQUEO) {

		cout << endl;
		cout << setw(10) << "    ";
		cout << RED << setw(10) << "NO PUEDES MOVER FICHAS. HAS PERDIDO" << endl;
		cout << endl;
		cout << RESET;
		gp.eliminar_juego(indice);

	}
	else if (solitario->valor_estado() == JUGANDO) {
		cout << "PARTIDA SIN TERMINAR " << endl; 
	}
	else {

		cout << endl;
		cout << setw(10) << "    ";
		cout << GREEN << setw(10) << "!!!! HAS GANADO !!!!" << endl;
		cout << endl;
		cout << RESET;
		gp.eliminar_juego(indice);
		 
	}

	salida.open("partidas.txt");
	if (salida.is_open()) {
		gp.salvar(salida);
	}

	cout << "JUGAR OTRA PARTIDA (SI O NO) : ";
	cin >> s;
	cout << endl;

	if (s == "SI" || s == "si") {
		jugar = false; 
	}
	else jugar = true;

	system("cls");
}


int menu() {
	int opcion;
	do {
		cout << ROSE << "-------* MENU SOLITARIO ------*-" << endl;
		cout << RESET;
		cout << setw(5) << "    " << endl;
		cout << setw(5) << LGREEN << "1. Cargar tablero de un fichero de texto." << endl;
		cout << setw(5) << "2. Cargar tablero aleatoriamente." << endl;
		cout << RESET << endl;
		cout << ROSE << "Elija una opcion: ";
		cin >> opcion;
		cout << RESET << endl;
	} while (opcion < 0 && opcion > 1);

	return opcion;
}