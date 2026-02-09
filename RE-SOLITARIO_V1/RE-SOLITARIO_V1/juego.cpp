#include"juego.h"


using namespace std; 

// funciones privadas
void Juego::ejecuta_movimiento(const Movimiento& mov) {
    int fila = mov.valor_fila();
    int columna = mov.valor_columna();
    Direccion d = mov.valor_dir_activa();
    tablero.fijar_valor_celda(fila, columna, VACIA);

    fila += DIRS[d][0];
    columna += DIRS[d][1]; 
    tablero.fijar_valor_celda(fila, columna, VACIA); 

    fila += DIRS[d][0];
    columna += DIRS[d][1];
    tablero.fijar_valor_celda(fila, columna, FICHA);

    n_fichas--; 
}

void Juego::nuevo_estado() {
    if (hay_ganador()) {
        estado = GANADOR; 
    }
    else if (hay_movimientos()) {
        estado = JUGANDO; 
    }
    else {
        estado = BLOQUEO; 
    }
}

bool Juego::hay_ganador() const {
    return n_fichas == 1 && tablero.valor_celda(f_meta, c_meta) == FICHA;
}

bool Juego::hay_movimientos() const {
    bool fin = false; 

    int i = 0; 
    while (i < tablero.valor_num_filas() && !fin) {
        int j = 0; 
        while (j < tablero.valor_num_columnas() && !fin) {
            if (posicion_valida(i, j)) {
              Movimiento mov = Movimiento(i, j);
              posibles_movimientos(mov);

             if (mov.valor_num_dirs() >= 1) fin = true;
            }
          j++;
        } 
     i++;
    }
    return fin;
}

int Juego::eligeFila() {
    srand(time(NULL)); 
    int fila = rand() % tablero.valor_num_filas(); 
    return fila; 
}

int Juego::eligeCol() {
    srand(time(NULL));
    int col = rand() % tablero.valor_num_columnas();
    return col;
}

void Juego::eligeFicha(int& fila, int& col) {
    tMatrizFichas fichas; 
    int cont = 0; 

    if (n_fichas == 1) {
        fila = f_meta; 
        col = c_meta; 
    }
    else {
        for (int i = 0; i < tablero.valor_num_filas(); i++) {
            for (int j = 0; j < tablero.valor_num_columnas(); j++) {
                if (tablero.valor_celda(i, j) == FICHA) {
                    fichas[cont][0] = i; 
                    fichas[cont][1] = j; 
                    cont++; 
                }
            }
        }

        srand(time(NULL)); 
        int i = rand() % n_fichas; 
        fila = fichas[i][0]; 
        col = fichas[i][1]; 
    }

}

bool Juego::pos_invertible(int f, int c) {
    return tablero.correcta(f, c) && tablero.valor_celda(f, c) == VACIA || tablero.valor_celda(f, c) == NULA; 
}

void Juego::ejecuta_movimiento_inverso(const Movimiento& mov) {
    int fila = mov.valor_fila(); 
    int col = mov.valor_columna(); 
    Direccion d = mov.valor_dir_activa(); 
    tablero.fijar_valor_celda(fila, col, VACIA);

    fila += DIRS[d][0]; 
    col += DIRS[d][1]; 

    tablero.fijar_valor_celda(fila, col, FICHA); 

    fila += DIRS[d][0]; 
    col += DIRS[d][1]; 

    tablero.fijar_valor_celda(fila, col, FICHA); 

    n_fichas++; 
    
}

bool Juego::movimiento_inverso() {
    int f, c; 
    eligeFicha(f, c); 

    Movimiento mov = Movimiento(f, c);

    bool posible = false; 

    for (int i = 0; i < NUMDIR; i++) {
        int fila = mov.valor_fila(); 
        int columna = mov.valor_columna(); 

        fila += DIRS[i][0]; 
        columna += DIRS[i][1]; 

        if (pos_invertible(fila, columna)) {
            fila += DIRS[i][0]; 
            columna += DIRS[i][1]; 
            if (pos_invertible(fila, columna)) {
                mov.insertar_dir(Direccion(i)); 
                posible = true; 
            }
        }
    }

    if (posible) {
        srand(time(NULL)); 
        int i = rand() % mov.valor_num_dirs(); 
        Direccion d = mov.valor_direccion(i); 
        mov.fijar_dir_activa(d); 

        ejecuta_movimiento_inverso(mov); 
    }
    return posible; 
}

void Juego::creaTableroAleatorio() {

    srand(time(NULL));
    int fila = 4 + rand() % (MAXDIM + 1 - 4); 
    int col = 4 + rand() % (MAXDIM + 1 - 4);

    tablero = Tablero(fila, col); 

    f_meta = eligeFila(); 
    c_meta = eligeCol(); 
    tablero.fijar_valor_celda(f_meta, c_meta, FICHA); 
    n_fichas++; 
}


// METODOS PARA PINTAR EL TABLERO

void Juego::color_fondo(int color) const {
    if (color == DEFAULT_COLOR)
        cout << RESET;
    else if (color == NULA)
        cout << BG_BLACK;
    else if (color == FICHA)
        cout << BG_LBLUE;
    else // color == VACIA
        cout << BG_ORANGE;
}

void Juego::pinta_cabecera() const {
    cout << setw(2) << "    "; // margen inicial
    cout << setw(5) << 1;
    for (int i = 2; i <= tablero.valor_num_columnas(); i++) {
        cout << setw(7) << i;
    }
    cout << endl;
}

void Juego::pinta_linea(char esquinaIzda, char cruce, char esquinaDer) const {
    cout << "    "; // margen inicial
    cout << esquinaIzda;
    for (int i = 0; i < tablero.valor_num_columnas() - 1; i++) {
        cout << string(6, char(196)) << cruce;
    }
    cout << string(6, char(196)) << esquinaDer << endl;
}


void Juego::pinta_borde_celda(int fila) const {
    cout << "    "; // margen inicial
    for (int k = 0; k < tablero.valor_num_columnas(); k++) { // cada columna
        cout << char(179);
        color_fondo(tablero.valor_celda(fila, k));
        cout << "      ";
        color_fondo(DEFAULT_COLOR);
    }
    cout << char(179) << endl; // lateral derecho
}

void Juego::pinta_centro_celda(int fila) const {
    cout << "  " << setw(2) << fila + 1; // margen inicial
    for (int k = 0; k < tablero.valor_num_columnas() - 1; k++) { // cada columna
        cout << char(179);
        // el color de fondo depende del contenido
        color_fondo(tablero.valor_celda(fila, k));

        if (fila == f_meta && k == c_meta) { // meta
            cout << YELLOW;
            cout << "  " << char(219) << char(219) << "  ";
        }
        else {
            cout << "      ";
        }
        color_fondo(DEFAULT_COLOR);
    }
    cout << char(179) << endl; // lateral derecho
}



// funciones publicas
Juego::Juego() {

}

Juego::Juego(int movimientos) {
    n_fichas = 0; 
    creaTableroAleatorio(); 
    bool movOk = true; 
    int mov = 0; 
    while (mov < movimientos && movOk) {
        movOk = movimiento_inverso(); 
        mov++; 
       // mostrar();  para que se muestren los pasos de generacion del tablero
    }
   
    estado = JUGANDO; 
}


bool Juego::posicion_valida(int f, int c) const {
    return (tablero.correcta(f, c) && tablero.valor_celda(f, c) == FICHA);
}

void Juego::posibles_movimientos(Movimiento& mov) const {
    for (int i = 0; i < NUMDIR; i++) {
        int fila = mov.valor_fila();
        int col = mov.valor_columna();

        fila += DIRS[i][0];
        col += DIRS[i][1];

        if (posicion_valida(fila, col)) {
            fila += DIRS[i][0];
            col += DIRS[i][1];
            if (tablero.correcta(fila, col) && tablero.valor_celda(fila, col) == VACIA){
                mov.insertar_dir(Direccion(i)); 
            }  
        }
    }
}

Estado Juego::valor_estado() const {
    return estado; 
}

void Juego::jugar(const Movimiento& mov) {
    ejecuta_movimiento(mov); 
    nuevo_estado(); 
}

void Juego::cargar(ifstream& entrada) {
    int filas, cols; 
    entrada >> filas >> cols; 
    
   
    tablero = Tablero(filas, cols); 
    n_fichas = 0; 
    
    for (int i = 0; i < filas; i++) {
        for (int j = 0; j < cols; j++) {
            int valor; 
            entrada >> valor; 
            tablero.fijar_valor_celda(i, j, Celda(valor)); 

            if (Celda(valor) == FICHA) {
                n_fichas++; 
            }
        }
    }

    estado = JUGANDO; 
    entrada >> f_meta >> c_meta; 
}

void Juego::mostrar() const {
   // system("cls"); // borrar consola
    cout << RESET;

    cout << setw(10) << "    ";
    cout << setw(5) << YELLOW << "Numero de fichas: " << n_fichas << endl;
    cout << RESET;
    cout << endl;

    // borde superior
    pinta_cabecera();
    pinta_linea(char(218), char(194), char(191));
    // para cada fila
    for (int fil = 0; fil < tablero.valor_num_filas(); fil++) {
        // primera línea
        pinta_borde_celda(fil);
        // segunda línea, con la meta posiblemente
        pinta_centro_celda(fil);
        // tercera línea
        pinta_borde_celda(fil);
        // separación entre filas
        if (fil < tablero.valor_num_filas() - 1) {
            pinta_linea(char(195), char(197), char(180));
        }
        else {
            pinta_linea(char(192), char(193), char(217));
        }
    }
    cout << RESET; 
}


void Juego::salvarJuego(ofstream& salida) {
    int f = tablero.valor_num_filas();
    int c = tablero.valor_num_columnas(); 

    salida << f << " " << c << endl; 

    for (int i = 0; i < f; i++) {
        for (int j = 0; j < c; j++) {
            Celda celda = tablero.valor_celda(i, j); 
            int valor = celdaToInt(celda); 
            salida << valor << " "; 
        }
        salida << endl; 
    }
    salida << f_meta << " " <<  c_meta << endl;
}

