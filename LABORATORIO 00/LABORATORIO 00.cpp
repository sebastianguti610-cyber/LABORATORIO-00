
// BATALLA NAVAL - Programación Orientada a Objetos en C++
// IDE: Visual Studio | Estándar: C++17
// Compilar: Crear proyecto "Console App" y pegar este código


#include <iostream>
#include <vector>
#include <string>
#include <cstdlib>
#include <ctime>
using namespace std;

// CLASE 1: Celda
// Responsabilidad: estado de una sola celda

class Celda {
public:
    // PROPIEDADES (encapsuladas con valores iniciales)
    bool tieneBarco = false;  // ¿hay barco aquí?
    bool atacada   = false;  // ¿fue disparada?
    int  indiceBarco = -1;   // índice en vector de barcos
    char simboloVacio = '~'; // agua no atacada

    // MÉTODO: obtener símbolo visual
    char obtenerSimbolo(bool revelar) const {
        if (atacada)
            return tieneBarco ? 'X' : 'O'; // X=impacto O=fallo
        if (revelar && tieneBarco)
            return 'B'; // mostrar barco propio
        return simboloVacio; // agua desconocida
    }

    // MÉTODO: procesar ataque, retorna true si hay impacto
    bool atacar() {
        atacada = true;
        return tieneBarco;
    }
};


// CLASE 2: Barco
// Responsabilidad: vida y estado del buque

class Barco {
private:
    int tamano;    // celdas que ocupa
    int impactos;  // impactos recibidos
public:
    string nombre; // nombre del barco

    // CONSTRUCTOR: inicializa el barco
    Barco(string n, int t) : nombre(n), tamano(t), impactos(0) {}

    // MÉTODO: registra un impacto
    void recibirImpacto() { impactos++; }

    // MÉTODO: verifica si fue hundido
    bool estaHundido() const { return impactos >= tamano; }

    // GETTER (encapsulamiento)
    int getTamano() const { return tamano; }
};


// CLASE 3: Tablero
// Responsabilidad: gestionar cuadrícula y flota

class Tablero {
private:
    Celda celdas[10][10]; // COMPOSICIÓN: Tablero TIENE Celdas
    vector<Barco> barcos; // flota dinámica
    string nombre;

    // MÉTODO PRIVADO: validar posición antes de colocar
    bool posicionValida(int f, int c, int t, bool h) const {
        for (int i = 0; i < t; i++) {
            int fi = f + (h ? 0 : i);
            int ci = c + (h ? i : 0);
            if (fi >= 10 || ci >= 10) return false; // fuera de límites
            if (celdas[fi][ci].tieneBarco) return false; // colisión
        }
        return true;
    }

public:
    Tablero(string n) : nombre(n) {}

    // MÉTODO: colocar barco en el tablero
    bool colocarBarco(int f, int c, int tam,
                       bool horiz, string nom) {
        if (!posicionValida(f, c, tam, horiz)) return false;
        barcos.emplace_back(nom, tam); // agrega barco al vector
        int idx = barcos.size() - 1;
        for (int i = 0; i < tam; i++) {
            int fi = f + (horiz ? 0 : i);
            int ci = c + (horiz ? i : 0);
            celdas[fi][ci].tieneBarco   = true;
            celdas[fi][ci].indiceBarco  = idx; // vincula celda→barco
        }
        return true;
    }

    // MÉTODO: procesar ataque entrante
    // Retorna: -1=repetido 0=agua 1=impacto 2=hundido
    int atacar(int f, int c) {
        Celda& cel = celdas[f][c];
        if (cel.atacada) return -1; // ya disparado aquí
        bool impacto = cel.atacar();
        if (impacto) {
            barcos[cel.indiceBarco].recibirImpacto();
            if (barcos[cel.indiceBarco].estaHundido()) return 2;
            return 1;
        }
        return 0;
    }

    // MÉTODO: mostrar tablero en consola
    void mostrar(bool revelar) const {
        cout << "\n  Tablero de " << nombre << "\n";
        cout << "   1 2 3 4 5 6 7 8 9 10\n";
        for (int f = 0; f < 10; f++) {
            cout << (char)('A' + f) << " ";
            for (int c = 0; c < 10; c++)
                cout << celdas[f][c].obtenerSimbolo(revelar) << " ";
            cout << "\n";
        }
    }

    // MÉTODO: condición de victoria
    bool flotaHundida() const {
        for (const auto& b : barcos)
            if (!b.estaHundido()) return false;
        return true;
    }

    string getNombre() const { return nombre; }
};

// CLASE 4: Jugador
// Responsabilidad: acciones del participante

class Jugador {
private:
    string nombre;
    Tablero tablero; // COMPOSICIÓN: Jugador TIENE un Tablero
    int disparosRealizados = 0;

    // Coloca un barco pidiendo datos al usuario
    void pedirYColocar(string nomBarco, int tam) {
        char fila; int col; char dir;
        bool ok = false;
        while (!ok) {
            cout << "\nColocar " << nomBarco << " (tam:" << tam << ")\n";
            cout << "Fila (A-J): "; cin >> fila;
            cout << "Columna (1-10): "; cin >> col;
            cout << "Dirección H(orizontal) o V(ertical): "; cin >> dir;
            int f = toupper(fila) - 'A';
            bool h = toupper(dir) == 'H';
            ok = tablero.colocarBarco(f, col - 1, tam, h, nomBarco);
            if (!ok) cout << "Posición inválida, intente de nuevo.\n";
        }
    }

public:
    Jugador(string n) : nombre(n), tablero(n) {}

    // MÉTODO: colocar los 4 barcos de la flota
    void colocarFlota() {
        tablero.mostrar(true);
        pedirYColocar("Portaaviones", 4);
        tablero.mostrar(true);
        pedirYColocar("Crucero", 3);
        tablero.mostrar(true);
        pedirYColocar("Destructor", 3);
        tablero.mostrar(true);
        pedirYColocar("Submarino", 2);
    }

    // MÉTODO: colocar flota de IA aleatoriamente
    void colocarFlotaIA() {
        vector<pair<string,int>> tipos = {
            {"Portaaviones",4},{"Crucero",3},
            {"Destructor",3},{"Submarino",2}
        };
        for (auto& [nom, tam] : tipos) {
            bool ok = false;
            while (!ok) {
                int f = rand() % 10;
                int c = rand() % 10;
                bool h = rand() % 2;
                ok = tablero.colocarBarco(f, c, tam, h, nom);
            }
        }
    }

    // MÉTODO: turno del humano
    void realizarAtaque(Tablero& objetivo) {
        char fila; int col;
        int res = -1;
        while (res == -1) {
            cout << "\nTu turno - Fila (A-J): "; cin >> fila;
            cout << "Columna (1-10): ";     cin >> col;
            int f = toupper(fila) - 'A';
            res = objetivo.atacar(f, col - 1);
            if (res == -1) cout << "Ya disparaste ahí, elige otra.\n";
        }
        disparosRealizados++;
        if      (res == 2) cout << "¡HUNDISTE un barco!\n";
        else if (res == 1) cout << "¡IMPACTO!\n";
        else               cout << "Agua.\n";
    }

    // MÉTODO: turno de la IA
    void atacarIA(Tablero& objetivo) {
        int res = -1;
        while (res == -1) {
            int f = rand() % 10;
            int c = rand() % 10;
            res = objetivo.atacar(f, c);
        }
        disparosRealizados++;
        cout << "IA disparó: ";
        if      (res == 2) cout << "¡Hundió un barco tuyo!\n";
        else if (res == 1) cout << "Impactó uno de tus barcos.\n";
        else               cout << "Falló en el agua.\n";
    }

    Tablero& getTablero()         { return tablero; }
    string    getNombre() const  { return nombre; }
    int       getDisparos() const { return disparosRealizados; }
};


// CLASE 5: Juego — orquestador principal

class Juego {
private:
    Jugador jugador1;
    Jugador jugador2;
    int turno = 0;

public:
    Juego() : jugador1("Tú"), jugador2("IA") {}

    // MÉTODO: iniciar partida completa
    void iniciar() {
        srand((unsigned)time(nullptr));
        cout << "=== BATALLA NAVAL ===\n";
        cout << "Coloca tu flota:\n";
        jugador1.colocarFlota();
        cout << "\nIA coloca su flota...\n";
        jugador2.colocarFlotaIA();

        // Bucle principal: alternar turnos hasta que alguien gane
        while (true) {
            turno++;
            cout << "\n====== TURNO " << turno << " ======\n";

            // Mostrar tablero enemigo (sin revelar barcos)
            jugador2.getTablero().mostrar(false);
            jugador1.realizarAtaque(jugador2.getTablero());
            if (jugador2.getTablero().flotaHundida()) break;

            jugador2.atacarIA(jugador1.getTablero());
            if (jugador1.getTablero().flotaHundida()) break;
        }
        mostrarResultado();
    }

    void mostrarResultado() {
        cout << "\n=== FIN DE LA PARTIDA ===\n";
        if (jugador2.getTablero().flotaHundida())
            cout << "¡GANASTE en " << turno << " turnos!\n";
        else
            cout << "La IA ganó. ¡Inténtalo de nuevo!\n";
    }
};


// FUNCIÓN PRINCIPAL: punto de entrada del programa

int main() {
    Juego partida;  // objeto instanciado desde Juego
    partida.iniciar();
    return 0;
}