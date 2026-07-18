/*en Dev-C++ agregar -lwinmm en opciones de linkeo
 */
#include <thread>
#include <iostream>
#include <windows.h>
#include <mmsystem.h>
#include <cstdlib>
#include <ctime>
#include <string>
#include <conio.h>

using namespace std;

// ============================================================
//  CONSTANTES DE TECLAS
// ============================================================
const int TECLA_UP = 72;
const int TECLA_DOWN = 80;
const int TECLA_LEFT = 75;
const int TECLA_RIGHT = 77;
const int TECLA_ENTER = 13;

// ============================================================
//  ESTRUCTURAS
// ============================================================
struct Jugador {
    string nombre;
    int vidas;
    int vidasMax;
};

struct Oponente {
    int vidas;
    int vidasMax;
};

struct Cargador {
    int totalBalas;
    int balasReales;      // 1 = real (roja), 0 = fogueo (azul)
    int balas[8];         // array de balas mezcladas
    int indice;           // bala actual
};

struct Opciones {
    bool lupa;        // desvela colores
    bool sierra;      // doble dano
    bool esposas;     // quita turno al oponente
    bool hamburguesa; // restaura 2 vidas
};

// ============================================================
//  VARIABLES GLOBALES
// ============================================================
Jugador jugador;
Oponente oponente;
Cargador cargador;
Opciones opciones;
int rondaActual = 1;
int rondasTotales = 2;
bool sierraActiva = false;
bool esposaActiva = false;
bool lupaActiva   = false;
bool activarAnimacionM = false;
// ============================================================
//  FUNCIONES UTILES
// ============================================================

//Optimizamos el codigo usando el operador ternario o condicional con la estructura [condicion ? valor_si_es_verdadero : valor_si_es_falso]

//uso del _kbhit(): Proviene de la biblioteca <conio.h>; comprueba si se ha pulsado una tecla en la consola sin detener el programa, devuelve un valor booleano.

void gotoxy(int x, int y) {
    COORD coord;
    coord.X = x;
    coord.Y = y;
    SetConsoleCursorPosition(GetStdHandle(STD_OUTPUT_HANDLE), coord);
}
	//Color del texto y del fondo
void color(int col) {
    SetConsoleTextAttribute(GetStdHandle(STD_OUTPUT_HANDLE), col);
}

void reproducirMusica(string archivo) {
    string cmd = "open \"" + archivo + "\" type mpegvideo alias musica";
    mciSendString(cmd.c_str(), NULL, 0, NULL);
    mciSendString("play musica repeat", NULL, 0, NULL);
}

void detenerMusica() {
    mciSendString("stop musica", NULL, 0, NULL);
    mciSendString("close musica", NULL, 0, NULL);
}

void reproducirEfecto(string archivo) {
    string cmd = "open \"" + archivo + "\" type mpegvideo alias efecto";
    mciSendString(cmd.c_str(), NULL, 0, NULL);
    mciSendString("play efecto", NULL, 0, NULL);
}

void detenerEfecto() {
    mciSendString("stop efecto", NULL, 0, NULL);
    mciSendString("close efecto", NULL, 0, NULL);
}

void configurarVentana() {
	system("mode con: cols=120 lines=40");

    // Titulo de ventana
    SetConsoleTitle(TEXT("BUCKSHOT_ROULETTE"));
}

void limpiarPantalla() {
    system("cls");
}

void esperarContinuar() {
    color(7);
    gotoxy(35, 38);
    cout << "[ Presiona cualquier tecla para continuar... ]";
    while (!_kbhit()) Sleep(50);
    _getch();
}

void esperarEnter() {
    color(7);
    gotoxy(40, 38);
    cout << "[ Presiona ENTER para continuar ]";
    int tecla;
    do {
        while (!_kbhit()) Sleep(50);
        tecla = _getch();
        if (tecla == 0 || tecla == 224) _getch(); // limpiar tecla especial
    } while (tecla != TECLA_ENTER);
}
//Dibujar borde
void dibujarBorde() {
    color(8); // gris oscuro
    for (int x = 0; x < 120; x++) {
        gotoxy(x, 0);  cout << "=";
        gotoxy(x, 39); cout << "=";
    }
    for (int y = 1; y < 39; y++) {
        gotoxy(0, y);   cout << "|";
        gotoxy(119, y); cout << "|";
    }
    color(7);
}


// ============================================================
//  FUNCION: Leer tecla de flecha (tecla especial que tiene dos codigos) o enter
// ============================================================
int leerTecla() {
    while (!_kbhit()) Sleep(30);
    int c = _getch();
    if (c == 0 || c == 224) {
        c = _getch();
        return c; // codigo especial: 72=up, 80=down, 75=left, 77=right
    }
    return c; // enter=13, esc=27, etc.
}
// ============================================================
//  ESCENARIO 1b: PRIMER PLANO DEL ESPEJO
// ============================================================
void escenario1b() {
    limpiarPantalla();
    dibujarBorde();
    color(11); // cyan brillante
    gotoxy(45, 0);
    cout << "=== ESPEJO DEL BANO ===";

    color(7);
    // Marco del espejo
gotoxy(50, 1); cout << "                       ░░░▒▒▒▒▒▒░░                        " << endl;
gotoxy(50, 2); cout << "                   ░░▒▒▒▒▒▒▒▓▓▓▒▒▒▒▒░                     " << endl;
gotoxy(50, 3); cout << "                ░░▒▒▒▒▒▓▒▒▓▓▓▓▓▓▓▓▒▒▒░░                   " << endl;
gotoxy(50, 4); cout << "               ░░░▒▒▒▒▓▓▓▓▓▓▓▓▓▓▒▓▓▒▒▒▒░                  " << endl;
gotoxy(50, 5); cout << "              ░░▒▒▒▒░▒▒▒▒▓▓▓▓▓▓▓▒▒▒▒▒░░░░                 " << endl;
gotoxy(50, 6); cout << "                       ░▒▒▒▓▒▓▓▒▒▒                        " << endl;
gotoxy(50, 7); cout << "                     ░▒▒▒▒▒▓▒▒▒▒▒▒▒░░                     " << endl;
gotoxy(50, 8); cout << "                 ▒▒▒▒▒▒░▒▒▒▓▓▓▒▒░░ ░▒▒▓▒▓░                " << endl;
gotoxy(50, 9); cout << "              ░░▓▓▓▓▓▓▒▒▒▒▒▓▓▓▒░  ▒▒░     ░░░             " << endl;
gotoxy(50, 10); cout << "    ▒▒▒░    ░░░▓▓▓▒▓▓▓▓▒▒▒▒▓▓▒▒░ ░░░▒▓▓▓░░░               " << endl;
gotoxy(50, 11); cout << "   ▒▒▒▓▒░   ░▒▓▓░▒░ ░▓▓▓▒░▓▓▓▒▒░  ▓▓▓▓▓░░▓▓░      ░░░     " << endl;
gotoxy(50, 12); cout << "   ░░▒▓▒▒░ ░▒▓▓▓▒  ░░▓▓▓▒░▓▓▓▒▒░░▒▓▓▓▒ ░  ▒▓▓░   ░▒▒░     " << endl;
gotoxy(50, 13); cout << "   ░░░▒▓▒░░ ░▒▓▓▓▓▓▓▓▓░░▒▒▓▓▓▒▒▒░░▓▓▓▓▒  ▓▓▓▒░  ░▒▒▒      " << endl;
gotoxy(50, 14); cout << "    ░ ░▒▒░░░   ░░░░░░ ░▒▒▓▓▓▓▓▒▒▒▒ ░▒▓▓▓▓▒▒░   ░░▒░       " << endl;
gotoxy(50, 15); cout << "    ░ ░▒▒░░░░░░░░░░░░▒▒▓▓▓▓▓▓▓▓▒▒▒░        ░░  ░░▒░       " << endl;
gotoxy(50, 16); cout << "      ▒▒░░ ░░▒▒▒▒▒▒░▒░▒▒▒▓▓▓▓▓▓▒░ ▒   ░░░░      ░░        " << endl;
gotoxy(50, 17); cout << "      ░░     ░░░░░░░░▒▒ ░▒▓▓▓▓▒░                          " << endl;
gotoxy(50, 18); cout << "             ░░░░░▒▒▒▒▒▒▒▒▒▒▒░       ░░░     ░░           " << endl;
gotoxy(50, 19); cout << "            ░░░▒▓▓▓▒▒▒▒▒▒░░▒  ░░░  ░▒▒▒▒▒    ░            " << endl;
gotoxy(50, 20); cout << "            ░▒▒▒▓▓▓▓▓▒▒▒▒▒▒▒░░▒▒▒▒░▒▓▓▓▒▒░                " << endl;
gotoxy(50, 21); cout << "            ░▒▒▒▒▓▓▓▒▒▒▒▒▒▒▒▓▓▓▓▒▒▒▒▒▒▒▒▒░                " << endl;
gotoxy(50, 22); cout << "            ░░▒▒▒▒▒▒▒▒▒▒▒░ ░        ░░░▒░░                " << endl;
gotoxy(50, 23); cout << "               ░▒▒▒▒▒░  ░░▒▒▒▒▒▒▒░                        " << endl;
gotoxy(50, 24); cout << "                ░░▒▒▒▒▒░▒▒▒▒░░░░░░░░                      " << endl;
gotoxy(50, 25); cout << "                  ░▒▒▒░░░░▒▒▒░                            " << endl;
gotoxy(50, 26); cout << "                   ░░▒▒░▒▒▒▓▓▓▒░                          " << endl;
gotoxy(50, 27); cout << "                     ░░░░▒▒▒▓▓▒▒░                         " << endl;
gotoxy(50, 28); cout << "                        ░░▒▒▒▒▒░                          " << endl;
	Sleep(1000);
    color(6); // amarillo
    gotoxy(2, 1);cout << "(La musica retumba desde afuera...)";
    Sleep(2500);
    gotoxy(2, 3);cout << "(Pareces nervioso...)";
    Sleep(1500);
    gotoxy(2, 5);cout << "*sniff* *sniff*";
    Sleep(1700);
    gotoxy(2, 7);cout << "¡Puaj!... alguien se vomitó en el lavadero.";
	Sleep(2000);
    esperarEnter();
}

// ============================================================
//  ESCENARIO 1: EL BANO DE LA DISCOTECA
// ============================================================
// Retorna: 2 = ir a escenario 2
void escenario1() {
    // 0 = puerta, 1 = espejo
    int seleccion = 0;
    bool salir = false;

    while (!salir) {
    	reproducirMusica("bano.mp3");
        limpiarPantalla();
        dibujarBorde();

        color(11);
        gotoxy(42, 2);
        cout << "=== EL BANO DE LA DISCOTECA ===";

        color(7);
        // Layout del escenario (placeholder)

	gotoxy(1, 1);  cout << " ___________________________________________________________    |    |    ____________________";
	gotoxy(1, 2);  cout << "/  _______________________________________________________  \\   |    |   / __________________ \\";
	gotoxy(1, 3);  cout << "| |                                                       | |   |    |  | |                  | |";
	gotoxy(1, 4);  cout << "| | ▄▀▀█▄   ▄▀▀▀█▄    ▄▀▀▄▀▀▀▄  ▄▀▀█▄   ▄▀▀█▀▄    ▄▀▀█▄▄  | |   |    |  | |                  | |";
	gotoxy(1, 5);  cout << "| |▐ ▄▀ ▀▄    ▄▀  ▀▄ █   █   █ ▐ ▄▀ ▀▄ █   █  █  █ ▄▀   █ | |   |    |  | |                  | |";
	gotoxy(1, 6);  cout << "| |  █▄▄▄█   █▄▄▄▄   ▐  █▀▀█▀    █▄▄▄█ ▐   █  ▐  ▐ █    █ | |   |    |  | |                  | |";
	gotoxy(1, 7);  cout << "| | ▄▀   █  █    ▐    ▄▀    █   ▄▀   █     █       █    █ | |   |    |  | |                  | |";
	gotoxy(1, 8);  cout << "| |█   ▄▀   █        █     █   █   ▄▀   ▄▀▀▀▀▀▄   ▄▀▄▄▄▄▀ | |   |    |  | |                  | |";
	gotoxy(1, 9);  cout << "| |▐   ▐   █         ▐     ▐   ▐   ▐   █       █ █     ▐  | |   |    |  | |                  | |";
	gotoxy(1, 10); cout << "|_|_______________________________________________________|_|   |    |  | |                  | |";
	gotoxy(1, 11); cout << "                                                                |    |  | |                  | |";
	gotoxy(1, 12); cout << "       ,-.            ,-.                                       |____|  | |                  | |";
	gotoxy(1, 13); cout << "      | + |          | + |                                       |  |   | |                  | |";
	gotoxy(1, 14); cout << "      |_|_|          |_|_|         ,---------,                   |  |   | |                  | |";
	gotoxy(1, 15); cout << "   __/     \\________/     \\_______/    +      \\________/         |  |   | |          ,--.    | |";
	gotoxy(1, 16); cout << "  /  ___  ___________  ___  ________\\__,______,________/         |  |   | |          |==|    | |";
	gotoxy(1, 17); cout << " (  ( o )(___________)( o )(________________)          |         |  |   | |          '--'    | |";
	gotoxy(1, 18); cout << "  \\  \\_/_______________\\_/____________________________/|         |  |   | |                  | |";
	gotoxy(1, 19); cout << "   \\________________________________________________/  |         |  |   | |                  | |";
	gotoxy(1, 20); cout << "    |        |         |          |         |          |         |  |   | |__________________| |";
	gotoxy(1, 21); cout << "    |        |         |          |         |          |         |  |   |/____________________\\|";
	gotoxy(1, 22); cout << "    |        |         |          |         |          |         |  |                            ";
	gotoxy(1, 23); cout << "____|________|_________|__________|_________|__________|_________|__|_________________________________________________";
	gotoxy(1, 24); cout << " /    /    /    /    /    /    /    /    /    /    /    /    /    /    /    /    /    /    /    /    /    /    /    / ";
	gotoxy(1, 25); cout << "/    /    /    /    /    /    /    /    /    /    /    /    /    /    /    /    /    /    /    /    /    /    /    /  ";

        // Resaltar seleccion
        if (seleccion == 1) { // espejo
            color(14); // amarillo brillante
		gotoxy(1, 1);  cout << " ___________________________________________________________  ";
		gotoxy(1, 2);  cout << "/  _______________________________________________________  \\ ";
		gotoxy(1, 3);  cout << "| |                                                       | |  ";
		gotoxy(1, 4);  cout << "| | ▄▀▀█▄   ▄▀▀▀█▄    ▄▀▀▄▀▀▀▄  ▄▀▀█▄   ▄▀▀█▀▄    ▄▀▀█▄▄  | |  ";
		gotoxy(1, 5);  cout << "| |▐ ▄▀ ▀▄    ▄▀  ▀▄ █   █   █ ▐ ▄▀ ▀▄ █   █  █  █ ▄▀   █ | |  ";
		gotoxy(1, 6);  cout << "| |  █▄▄▄█   █▄▄▄▄   ▐  █▀▀█▀    █▄▄▄█ ▐   █  ▐  ▐ █    █ | |  ";
		gotoxy(1, 7);  cout << "| | ▄▀   █  █    ▐    ▄▀    █   ▄▀   █     █       █    █ | |  ";
		gotoxy(1, 8);  cout << "| |█   ▄▀   █        █     █   █   ▄▀   ▄▀▀▀▀▀▄   ▄▀▄▄▄▄▀ | |  ";
		gotoxy(1, 9);  cout << "| |▐   ▐   █         ▐     ▐   ▐   ▐   █       █ █     ▐  | | ";
		gotoxy(1, 10); cout << "|_|_______________________________________________________|_|";
        } else { // puerta
            color(14);
		gotoxy(71, 1);  cout << "    ____________________";
		gotoxy(71, 2);  cout << "   / __________________ \\";
		gotoxy(71, 3);  cout << "  | |                  | |";
		gotoxy(71, 4);  cout << "  | |                  | |";
		gotoxy(71, 5);  cout << "  | |                  | |";
		gotoxy(71, 6);  cout << "  | |                  | |";
		gotoxy(71, 7);  cout << "  | |                  | |";
		gotoxy(71, 8);  cout << "  | |                  | |";
		gotoxy(71, 9);  cout << "  | |                  | |";
		gotoxy(71, 10); cout << "  | |                  | |";
		gotoxy(71, 11); cout << "  | |                  | |";
		gotoxy(71, 12); cout << "  | |                  | |";
		gotoxy(71, 13); cout << "  | |                  | |";
		gotoxy(71, 14); cout << "  | |                  | |";
		gotoxy(71, 15); cout << "  | |          ,--.    | |";
		gotoxy(71, 16); cout << "  | |          |==|    | |";
		gotoxy(71, 17); cout << "  | |          '--'    | |";
		gotoxy(71, 18); cout << "  | |                  | |";
		gotoxy(71, 19); cout << "  | |                  | |";
		gotoxy(71, 20); cout << "  | |__________________| |";
		gotoxy(71, 21); cout << "  |/____________________\\|";
        }

        color(7);
        gotoxy(10, 26);
        cout << "Usa  <--  -->  para moverte | ENTER para interactuar | ESC para salir";

        // Indicadores
        color(seleccion == 1 ? 14 : 8);
        gotoxy(15, 25); cout << "[ ESPEJO ]";
        color(7);
        gotoxy(25, 25); cout << "                    ";
        color(seleccion == 0 ? 14 : 8);
        gotoxy(55, 25); cout << "[ PUERTA ]";
        color(7);

        int tecla = leerTecla();

        switch (tecla) {
            case TECLA_LEFT:
                seleccion = 1; // espejo
                break;
            case TECLA_RIGHT:
                seleccion = 0; // puerta
                break;
            case TECLA_ENTER:
                if (seleccion == 1) {
                    escenario1b(); // ir al espejo y volver
                } else {
                    salir = true; // ir a escenario 2
					detenerMusica();
                }
                break;
        }
    }
}

// ============================================================
//  ESCENARIO 2b: VISTA DE LA MULTITUD BAILANDO
// ============================================================
void escenario2b() {
    limpiarPantalla();
    dibujarBorde();

    do{
    color(7);
	gotoxy(1, 1);  cout << "                          .    . ///";
	gotoxy(1, 2);  cout << "                      ____J)   (//<_";
	gotoxy(1, 3);  cout << "                       -__ \\   Y .--'";
	gotoxy(1, 4);  cout << "                          \\ ` / /";
	gotoxy(1, 5);  cout << "                           ` / '   |\\  __";
	gotoxy(1, 6);  cout << "                            ' /. (`  `)  `-.";
	gotoxy(1, 7);  cout << "                           (  `. /  o2 _    \\";
	gotoxy(1, 8);  cout << "                a8.         \\   `-.--.  `- /";
	gotoxy(1, 9);  cout << "                888          \\_.   ) `._.'";
	gotoxy(1, 10); cout << "               88P'        +_.)_   .              88a.";
	gotoxy(1, 11); cout << "     8a       888( .a88   *_.'  `==)             888888a";
	gotoxy(1, 12); cout << "     `8ba.ad8888888888P    `...-'  '            888888888";
	gotoxy(1, 13); cout << "       Y888P88888             )  ./            88888888888";
	gotoxy(1, 14); cout << "           a88888             (   (           88P 88888 88)";
	gotoxy(1, 15); cout << "          888888              *_.' \\          P  888888 8P";
	gotoxy(1, 16); cout << "         88Y'888           .-  )  ` \\            888888";
	gotoxy(1, 17); cout << "       a88\"   88          (_.-'  ) ) )          888888";
	gotoxy(1, 18); cout << "      888'    Y88     .-\"\" `. .-'.' .          a88 `88a";
	gotoxy(1, 19); cout << "       Y8b.    `88   '       )   .-'          8P8   `88a";
	gotoxy(1, 20); cout << "     aa8888     888. \\ ' _._.--\"\" `         888P      Y8P";
	gotoxy(1, 21); cout << "                      `.   `. `-.  `                    \"";
	gotoxy(1, 22); cout << "                        `.   `   `._)";
	gotoxy(1, 23); cout << "                          `.  `. '( )";
	gotoxy(1, 24); cout << "    ___________________     `.--)`|_\\   ___________________________";
	gotoxy(1, 25); cout << "                          __//_ \\";
	gotoxy(1, 26); cout << "                        (:___/ #_\\";
	
	Sleep(400);
	limpiarPantalla();
	gotoxy(1, 1);  cout << "                                  ///_.         ";
	gotoxy(1, 2);  cout << "                                 (|/)         " ;
	gotoxy(1, 3);  cout << "                      \\\\\\       //          ";
	gotoxy(1, 4);  cout << "                       \\  \\)   //                 ";
	gotoxy(1, 5);  cout << "                         \\ ` ' /  |\\  __";
	gotoxy(1, 6);  cout << "                          \\ / /  (`  ))  `-.";
	gotoxy(1, 7);  cout << "                           \\ \\ . /  o2 _    \\";
	gotoxy(1, 8);  cout << "                            \\   `-.--.  `- /";
	gotoxy(1, 9);  cout << "           556               \\_.   ) `._.'";
	gotoxy(1, 10); cout << "          585468           +_.)_   .          445  8a.";
	gotoxy(1, 11); cout << "            74888( .      *_.'  `==)           456 6888";
	gotoxy(1, 12); cout << "         .ad8888888        `...-'  '             88888888";
	gotoxy(1, 13); cout << "       Y888P888889278         )  ./              888888888";
	gotoxy(1, 14); cout << "     445   a88888  346        (   (               88888 88)";
	gotoxy(1, 15); cout << "    45    888888              *_.' \\             88888 8P";
	gotoxy(1, 16); cout << "         88Y'888           .-  )  ` \\            88888";
	gotoxy(1, 17); cout << "       a88\"   88          (_.-'  ) ) )          888888";
	gotoxy(1, 18); cout << "      888'    Y88     .-\"\" `. .-'.' .          a88 `88a";
	gotoxy(1, 19); cout << "       Y8b.    `88   '       )   .-'          8P8   `88a";
	gotoxy(1, 20); cout << "     aa8888     888. \\ ' _._.--\"\" `       457      Y8P";
	gotoxy(1, 21); cout << "                      `.   `. `-.  `                    \"";
	gotoxy(1, 22); cout << "                        `.   `   `._)";
	gotoxy(1, 23); cout << "                          `.  `. '( )";
	gotoxy(1, 24); cout << "    ___________________     `.--)`|_\\   ___________________________";
	gotoxy(1, 25); cout << "                          __//_ \\";
	gotoxy(1, 26); cout << "                        (:___/ #_\\";
	Sleep(400);
	if (kbhit()==true) break;
	}while(true);
	cin.ignore();
    esperarEnter();
}

// ============================================================
//  ESCENARIO 2: PASADIZO ELEVADO
// ============================================================
void escenario2() {
    // 0 = puerta, 1 = ver gente bailar
    int seleccion = 0;
    bool salir = false;

    while (!salir) {
    	reproducirMusica("discoteca.mp3");
        limpiarPantalla();
        dibujarBorde();

        color(11);
        gotoxy(40, 2);
        cout << "=== PASADIZO ELEVADO ===";

        color(7);
        // Layout del pasadizo
	gotoxy(1, 1);  cout << "   .''''................................-----                                                           ";
	gotoxy(1, 2);  cout << "   |.,,.________________________________',..|                           ....                             ";
	gotoxy(1, 3);  cout << "   |.',|%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%#|.,'|                          'cdkkc.                           ";
	gotoxy(1, 4);  cout << "    |;.,|'',,,,,,,,,,,,,,,,,,;;;;;;iill#|.,'|                         .:dkOKO,                           ";
	gotoxy(1, 5);  cout << "    |.,,|',,,,,;;,,,,,,,,,,,,,,,,;;;;;;#|.,,|                   ..',;:o00kxko.                           ";
	gotoxy(1, 6);  cout << "    |.,,|',;;,,;,,,,,,,,,,,,,,,,,,,,;;;#|.',|                ..;oxkkkO0d;;:.                             ";
	gotoxy(1, 7);  cout << "    |.',|',,,,,,;,,,,,,,,,;;;,,,,,,,;;;#|',.|                .,;:cc:lk0d.                               ";
	gotoxy(1, 8);  cout << "    |.',|'',,,,,,,;;,,,,,,,,;,,,,,,,,.;#|.,.|               ..''::;cdxkl.                               ";
	gotoxy(1, 9);  cout << "    | .,|'',;,,;,,,,,,,,,,;;;;,,,,;;,.;#|.,.|             .....''';kKkc.                                ";
	gotoxy(1, 10); cout << "    | .,|,',;,,,,,,,,,,,,,,;;;,,,,,,,.;#|.,'|            ....'''..cO0l.                                 ";
	gotoxy(1, 11); cout << "     |.,,|',;,,,,,;;,,,,,,,,;;;;;,,,,,.;#|.,'|            ..',;;,,,,cooc:c:.                             ";
	gotoxy(1, 12); cout << "     |.',|',,,,,,,,,,,,,,,,,,,,,,,,''..;#|.,,|--------..',;;;;::,...';;,.                             ";
	gotoxy(1, 13); cout << "     |.',|'',,,,,;;;;,,,,,;;;;,,,,,'''.;#|.',|______,,,..';:::cll;,'.   asd;                               ";
	gotoxy(1, 14); cout << "     | .,|'',,,,,,;;;;;;;;;,,,,,,,,,,,,;#|.',|     |´´| ..,lodkO0Xk,.''..  ;dsa.                            ";
	gotoxy(1, 15); cout << "      |;.,|'',,,,;,,;;;;;,,,,,,,,,,,,.,.;#|.,.|    |´´|  ..,codkk0N0; _________ O$$;.                       ";
	gotoxy(1, 16); cout << "      |.,,|',,,,,;,,;;;;;;,,,,,,,,,,,.,.;#|.,.|    |´´|  .'.,:lodxKKc.    ¬¬¬¬¬¬¬¬¬¬¬___                    ";
	gotoxy(1, 17); cout << "      |.',|',,;,,,,,,,;;;;,,,,,,,,,,,,.';#|.,'|____|,,|..'..':ccokOl.   | '|''' '''''''.---__               ";
	gotoxy(1, 18); cout << "      |.',|'',,,,,,,,;;;,,,,,,,,,,,,.,,';#|.,'|____|,,|..'...;ccldkc.   |''|         |....'''---.__         ";
	gotoxy(1, 19); cout << "      |..;|',,,,,;;;;,,,,,,,,,,,,,,,,.,';#|.',|    |..|.....',clodxc.   |.'|         |,.| ---...'''''...      ";
	gotoxy(1, 20); cout << "      |.,'|',,;;,,;;,,,,,,,,,,,,,,,,,.,,;#|',.|    |..|..'''..:lloxc......'|         |;'|       --....''''....";
	gotoxy(1, 21); cout << "      |.,,|',,,,,;,,,,,,,,,,,,,,,,,,,.,,;#|.,.|    |,,|.'';'..;ld0O; .....'.         |,'|             ¬¬¬...''' ";
	gotoxy(1, 22); cout << "      |.',|',,,,,,,,,,,,,,,,,,,,,,,,,.,';#|...|____|;.';;l .:dOKd.     |..''..       |,'|                  |...";
	gotoxy(1, 23); cout << "      |.',|'';,,;,,,,,,____...........          \\...;c    'ldOKl.      |.....'''..   |,.|                  |.,.";
	gotoxy(1, 24); cout << "      | .'|..........       \\         \\        \\....   .;odxkc.        |.,|  ¬..'''. |',|                  |.:.";
	gotoxy(1, 25); cout << "      \\          \\         \\         \\       ..l.    .,cldo' \\         |.,|      ¬..., .|                  |:,.";
	gotoxy(1, 26); cout << "       \\          \\         \\         \\     .sa'     ..;ldl.   \\       |.,|         ¬..,,'.__              |.:,";
	gotoxy(1, 27); cout << "        \\          \\         \\         \\    .jMc:,_.  .;loc;-_   \\     | '|          |....',,,.._          |;,.";
	gotoxy(1, 28); cout << "         \\          \\         \\         \\    ´´´\\    .,ldd;..      \\   ||;|          |.:|    ¬ ¬.',;,..__  |;.,";
  

        // Resaltar seleccion
        if (seleccion == 0) { // puerta
            color(14);
			gotoxy(1, 1);  cout << "   .''''................................-----";
			gotoxy(1, 2);  cout << "   |.,,.________________________________',..|";
			gotoxy(1, 3);  cout << "   |.',|%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%#|.,'|";
			gotoxy(1, 4);  cout << "    |;.,|'',,,,,,,,,,,,,,,,,,;;;;;;iill#|.,'|";
			gotoxy(1, 5);  cout << "    |.,,|',,,,,;;,,,,,,,,,,,,,,,,;;;;;;#|.,,|";
			gotoxy(1, 6);  cout << "    |.,,|',;;,,;,,,,,,,,,,,,,,,,,,,,;;;#|.',|";
			gotoxy(1, 7);  cout << "    |.',|',,,,,,;,,,,,,,,,;;;,,,,,,,;;;#|',.|";
			gotoxy(1, 8);  cout << "    |.',|'',,,,,,,;;,,,,,,,,;,,,,,,,,.;#|.,.|";
			gotoxy(1, 9);  cout << "    | .,|'',;,,;,,,,,,,,,,;;;;,,,,;;,.;#|.,.|";
			gotoxy(1, 10); cout << "    | .,|,',;,,,,,,,,,,,,,,;;;,,,,,,,.;#|.,'|";
			gotoxy(1, 11); cout << "     |.,,|',;,,,,,;;,,,,,,,,;;;;;,,,,,.;#|.,'|";
			gotoxy(1, 12); cout << "     |.',|',,,,,,,,,,,,,,,,,,,,,,,,''..;#|.,,|";
			gotoxy(1, 13); cout << "     |.',|'',,,,,;;;;,,,,,;;;;,,,,,'''.;#|.',|";
			gotoxy(1, 14); cout << "     | .,|'',,,,,,;;;;;;;;;,,,,,,,,,,,,;#|.',|";
			gotoxy(1, 15); cout << "      |;.,|'',,,,;,,;;;;;,,,,,,,,,,,,.,.;#|.,.|";
			gotoxy(1, 16); cout << "      |.,,|',,,,,;,,;;;;;;,,,,,,,,,,,.,.;#|.,.|";
			gotoxy(1, 17); cout << "      |.',|',,;,,,,,,,;;;;,,,,,,,,,,,,.';#|.,'|";
			gotoxy(1, 18); cout << "      |.',|'',,,,,,,,;;;,,,,,,,,,,,,.,,';#|.,'|";
			gotoxy(1, 19); cout << "      |..;|',,,,,;;;;,,,,,,,,,,,,,,,,.,';#|.',|";
			gotoxy(1, 20); cout << "      |.,'|',,;;,,;;,,,,,,,,,,,,,,,,,.,,;#|',.|";
			gotoxy(1, 21); cout << "      |.,,|',,,,,;,,,,,,,,,,,,,,,,,,,.,,;#|.,.|";
			gotoxy(1, 22); cout << "      |.',|',,,,,,,,,,,,,,,,,,,,,,,,,.,';#|...|";
			gotoxy(1, 23); cout << "      |.',|'';,,;,,,,,,____...........";
			gotoxy(1, 24); cout << "      | .'|..........";
        } else { // ver gente
        	color(14);
			gotoxy(71, 15); cout << "_________";
			gotoxy(71, 16); cout << "    ¬¬¬¬¬¬¬¬¬¬¬___                    ";
			gotoxy(71, 17); cout << "  | '|''' '''''''.---__               ";
			gotoxy(71, 18); cout << "  |''|         |....'''---.__         ";
			gotoxy(71, 19); cout << "  |.'|         |,.| ---...'''''...      ";
			gotoxy(69, 20); cout << "......'|         |;'|       --....''''....";
			gotoxy(69, 21); cout << " .....'.         |,'|             ¬¬¬...''' ";
			gotoxy(69, 22); cout << "   |..''..       |,'|                  |...";
			gotoxy(69, 23); cout << "   |.....'''..   |,.|                  |.,.";
			gotoxy(69, 24); cout << "   |.,|  ¬..'''. |',|                  |.:.";
			gotoxy(69, 25); cout << "   |.,|      ¬..., .|                  |:,.";
			gotoxy(69, 26); cout << "   |.,|         ¬..,,'.__              |.:,";
			gotoxy(69, 27); cout << "   | '|          |....',,,.._          |;,.";
			gotoxy(69, 28); cout << "   ||;|          |.:|    ¬ ¬.',;,..__  |;.,";
        }

        color(seleccion == 0 ? 14 : 8);
        gotoxy(20, 29); cout << "[ PUERTA (avanzar) ]";
        color(seleccion == 1 ? 14 : 8);
        gotoxy(55, 29); cout << "[ VER GENTE BAILAR ]";
        color(7);

        int tecla = leerTecla();

        switch (tecla) {
            case TECLA_RIGHT:
                seleccion = 1;
                break;
            case TECLA_LEFT:
                seleccion = 0;
                break;
            case TECLA_ENTER:
                if (seleccion == 1) {
                    escenario2b();
                } else {
                    salir = true;
                    detenerMusica();
                }
                break;
        }
    }
}

// ============================================================
//  FUNCION: Inicializar cargador para la ronda
// ============================================================
void inicializarCargador() {
    // Entre 2 y 8 balas, entre 1 y 3 reales
    cargador.totalBalas = 2 + rand() % 7; // 2..8
    if (cargador.totalBalas < 2) cargador.totalBalas = 2;

    int maxReales = cargador.totalBalas - 1;
    if (maxReales > 3) maxReales = 3;
    cargador.balasReales = 1 + rand() % maxReales; // 1..3

    // Llenar array: 1=real, 0=fogueo
    for (int i = 0; i < cargador.totalBalas; i++) {
        cargador.balas[i] = 0; // fogueo por defecto
    }
    // Poner reales aleatoriamente
    int colocadas = 0;
    while (colocadas < cargador.balasReales) {
        int pos = rand() % cargador.totalBalas;
        if (cargador.balas[pos] == 0) {
            cargador.balas[pos] = 1;
            colocadas++;
        }
    }
    cargador.indice = 0;
}

// ============================================================
//  FUNCION: Mostrar cargador (balas)
// ============================================================
void mostrarCargador(int startX, int startY, bool revelar) {
    gotoxy(startX, startY);
    color(7);
    cout << "Cargador: ";
    for (int i = 0; i < cargador.totalBalas; i++) {
        if (i == cargador.indice) {
            color(15); // blanco brillante - bala actual
            cout << "[";
        }
        if (i < cargador.indice) {
            color(8); // disparada
            cout << "x ";
        } else {
            if (revelar || lupaActiva) {
                if (cargador.balas[i] == 1) {
                    color(12); cout << "R "; // roja = real
                } else {
                    color(9);  cout << "A "; // azul = fogueo
                }
            } else {
                color(7); cout << "? ";
            }
        }
        if (i == cargador.indice) {
            color(15);
            cout << "]";
        }
    }
    color(7);
}

// ============================================================
//  FUNCION: Mostrar vidas
// ============================================================
void mostrarVidas(int x, int y, int vidas, int vidasMax, string nombre) {
    gotoxy(x, y);
    color(7);
    cout << nombre << ": ";
    for (int i = 0; i < vidasMax; i++) {
        if (i < vidas) {
            color(12); // rojo
            cout << "<3 ";
        } else {
            color(8);
            cout << "-- ";
        }
    }
    color(7);
}

// ============================================================
//  FUNCION: Pantalla de resultado de disparo
// ============================================================
void mostrarResultadoDisparo(bool esReal, bool disparo_a_si_mismo, int danio) {
    limpiarPantalla();
    dibujarBorde();
	reproducirEfecto("tension.mp3");
	
    color(11);
    gotoxy(30, 2);
    Sleep(100);
    cout << "Sostienes la escopeta... Tu corazon late a mil.";
    Sleep(3000);
    detenerEfecto();
    if (esReal) {
        color(12); // rojo
        gotoxy(35, 8);
        cout << "*** BALA REAL ***";
        gotoxy(35, 10);
        if (disparo_a_si_mismo) {
        	reproducirEfecto("disparoAMI.mp3");
            cout << "...";
            gotoxy(35, 12);
            cout << "Perdiste " << danio << " vida(s).";
            Sleep(1000);
            detenerEfecto();
        } else {
        	reproducirEfecto("disparoAEL.mp3");
            cout << "¡Carajo!... eso estuvo cerca.";
            gotoxy(35, 21);
            cout << "El oponente perdio " << danio << " vida(s).";
            Sleep(1000);
            detenerEfecto();
        }
    } else {
    	reproducirEfecto("fogeo.mp3");
        color(9); // azul
        gotoxy(35, 10);
        cout << "*Click*... solo ruido.";
        gotoxy(35, 12);
        cout << "El turno pasa.";
        Sleep(1500);
        detenerEfecto();
    }

    color(7);
    // Mostrar vidas actuales
    mostrarVidas(25, 15, jugador.vidas, jugador.vidasMax, jugador.nombre);
    mostrarVidas(25, 17, oponente.vidas, oponente.vidasMax, "Oponente");
    mostrarCargador(25, 20, true); // revelar la bala disparada

    Sleep(2000);
    esperarContinuar();
}

// ============================================================
//  FUNCION: Vista de la mesa (opciones)
// ============================================================
// Retorna true si el jugador quiere disparar (cambio de perspectiva)
bool vistaMesa() {
    // Opciones disponibles
    string nombresOpciones[4] = {"[LUPA]", "[SIERRA]", "[ESPOSAS]", "[HAMBURGESA]"};
    bool disponibles[4] = {opciones.lupa, opciones.sierra, opciones.esposas, opciones.hamburguesa};
    int selMesa = -1;

    // Encontrar primera opcion disponible
    for (int i = 0; i < 4; i++) {
        if (disponibles[i]) { selMesa = i; break; }
    }

    bool salirMesa = false;

    while (!salirMesa) {
        limpiarPantalla();
        dibujarBorde();

        color(11);
        gotoxy(40, 2);
        cout << "=== VISTA DE LA MESA ===";

        color(7);
        gotoxy(10, 4);
        cout << "Objetos disponibles sobre la mesa:";

        // Dibujar las 4 opciones en fila
        int posX[4] = {10, 35, 60, 85};
        int posY_obj = 7;

        for (int i = 0; i < 4; i++) {
            if (!disponibles[i]) {
                color(8); // gris - consumida
                gotoxy(posX[i], posY_obj);     cout << "+--------+";
                gotoxy(posX[i], posY_obj + 1); cout << "|        |";
                gotoxy(posX[i], posY_obj + 2); cout << "| (vacio)|";
                gotoxy(posX[i], posY_obj + 3); cout << "|        |";
                gotoxy(posX[i], posY_obj + 4); cout << "+--------+";
                gotoxy(posX[i], posY_obj + 5); cout << " [USADO] ";
            } else {
                if (selMesa == i) {
                    color(14); // amarillo - seleccionado
                } else {
                    color(7);
                }
                gotoxy(posX[i], posY_obj);     cout << "+--------+";
                gotoxy(posX[i], posY_obj + 1); cout << "|        |";
                gotoxy(posX[i], posY_obj + 2); cout << "|  obj   |"; // placeholder grafico
                gotoxy(posX[i], posY_obj + 3); cout << "|        |";
                gotoxy(posX[i], posY_obj + 4); cout << "+--------+";
                gotoxy(posX[i], posY_obj + 5);
                cout << nombresOpciones[i];
            }
        }
        color(7);

        // Descripcion de la opcion seleccionada
        gotoxy(10, 16);
        color(7);
        cout << "                                                             ";
        gotoxy(10, 16);
        if (selMesa >= 0 && disponibles[selMesa]) {
            switch (selMesa) {
                case 0: color(11); cout << "LUPA: Desvela el color de las balas del cargador."; break;
                case 1: color(12); cout << "SIERRA: Corta la pistola - siguiente disparo hace 2 danos."; break;
                case 2: color(13); cout << "ESPOSAS: El oponente pierde su siguiente turno."; break;
                case 3: color(10); cout << "HAMBURGESA: Restaura 2 vidas (maximo " + to_string(jugador.vidasMax) + ")."; break;
            }
        }
        color(7);

        // Vidas y cargador
        mostrarVidas(10, 20, jugador.vidas, jugador.vidasMax, jugador.nombre);
        mostrarVidas(10, 22, oponente.vidas, oponente.vidasMax, "Oponente");
        mostrarCargador(10, 24, lupaActiva);

        gotoxy(5, 30);
        color(6);
        cout << "Flechas <-/-> para seleccionar | ENTER para usar el objeto";
        gotoxy(5, 31);
        cout << "Flecha [ARRIBA] para cambiar perspectiva y disparar";

        // Leer tecla
        int tecla = leerTecla();

        switch (tecla) {
            case TECLA_LEFT:
                // Buscar anterior disponible
                {
                    int ant = selMesa;
                    do {
                        ant = (ant - 1 + 4) % 4;
                    } while (!disponibles[ant] && ant != selMesa);
                    if (disponibles[ant]) selMesa = ant;
                }
                break;
            case TECLA_RIGHT:
                {
                    int sig = selMesa;
                    do {
                        sig = (sig + 1) % 4;
                    } while (!disponibles[sig] && sig != selMesa);
                    if (disponibles[sig]) selMesa = sig;
                }
                break;
            case TECLA_ENTER:
                if (selMesa >= 0 && disponibles[selMesa]) {
                    // Usar objeto
                    switch (selMesa) {
                        case 0: // Lupa
                            lupaActiva = true;
                            disponibles[selMesa] = false;
                            opciones.lupa = false;
                            color(11);
                            gotoxy(10, 35);
                            cout << "Usaste la LUPA. Ahora puedes ver el color de las balas!";
                            Sleep(1500);
                            break;
                        case 1: // Sierra
                            sierraActiva = true;
                            disponibles[selMesa] = false;
                            opciones.sierra = false;
                            color(12);
                            gotoxy(10, 35);
                            cout << "Usaste la SIERRA. El proximo disparo hara el doble de dano!";
                            Sleep(1500);
                            break;
                        case 2: // Esposas
                            esposaActiva = true;
                            disponibles[selMesa] = false;
                            opciones.esposas = false;
                            color(13);
                            gotoxy(10, 35);
                            cout << "Usaste las ESPOSAS. El oponente pierde su siguiente turno!";
                            Sleep(1500);
                            break;
                        case 3: // Hamburguesa
                            {
                                int restaurar = 2;
                                int vidasAntes = jugador.vidas;
                                jugador.vidas += restaurar;
                                if (jugador.vidas > jugador.vidasMax) jugador.vidas = jugador.vidasMax;
                                int restauradas = jugador.vidas - vidasAntes;
                                disponibles[selMesa] = false;
                                opciones.hamburguesa = false;
                                color(10);
                                gotoxy(10, 35);
                                if (restauradas > 0)
                                    cout << "Usaste la HAMBURGESA. +" << restauradas << " vida(s) restaurada(s)!";
                                else
                                    cout << "Usaste la HAMBURGESA. Ya tienes vidas al maximo!";
                                Sleep(1500);
                            }
                            break;
                    }
                    // Actualizar seleccion si la actual ya no esta disponible
                    if (!disponibles[selMesa]) {
                        selMesa = -1;
                        for (int i = 0; i < 4; i++) {
                            if (disponibles[i]) { selMesa = i; break; }
                        }
                    }
                }
                break;
            case TECLA_UP:
                salirMesa = true; // cambiar a perspectiva del oponente
                break;
        }
    }
    return true; // volver a vista del oponente
}

// ============================================================
//  FUNCION: Vista del oponente (disparo)
// ============================================================
// Retorna: 1 = dispararse a si mismo, 2 = disparar al oponente, 3 = ir a mesa
int vistaOponente() {
    limpiarPantalla();
    dibujarBorde();

    color(11);
    gotoxy(40, 2);
    cout << "=== PRIMERA PERSONA - TU TURNO ===";

    color(7);
    // Placeholder: oponente en la oscuridad
    gotoxy(30, 5);  cout << "~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~";
    gotoxy(30, 6);  cout << "  (la oscuridad... algo se mueve al frente...)";
    gotoxy(30, 7);  cout << "~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~";
    gotoxy(30, 9);  cout << "          +---------------------------+";
    gotoxy(30, 10); cout << "          |                           |";
    gotoxy(30, 11); cout << "          |   ( O_O )  <- oponente   |";
    gotoxy(30, 12); cout << "          |    / | \\                  |";
    gotoxy(30, 13); cout << "          |                           |";
    gotoxy(30, 14); cout << "          +---------------------------+";

    // Vidas
    mostrarVidas(10, 18, jugador.vidas, jugador.vidasMax, jugador.nombre);
    mostrarVidas(10, 20, oponente.vidas, oponente.vidasMax, "Oponente");
    mostrarCargador(10, 22, lupaActiva);

    // Estado activo de items
    color(6);
    gotoxy(10, 25);
    cout << "Estado: ";
    if (sierraActiva) { color(12); cout << "[SIERRA x2] "; }
    if (esposaActiva) { color(13); cout << "[ESPOSAS act.] "; }
    color(7);

    // Instrucciones
    color(6);
    gotoxy(5, 25);
    cout << "Presiona  1  para dispararte a TI MISMO";
    gotoxy(5, 27);
    cout << "Presiona  2  para disparar al OPONENTE";
    gotoxy(5, 29);
    cout << "Flecha [ABAJO] para ver la mesa de objetos";

    color(7);

    int tecla;
    do {
        while (!_kbhit()) Sleep(30);
        tecla = _getch();
        if (tecla == 0 || tecla == 224) {
            tecla = _getch();
            if (tecla == TECLA_DOWN) return 3; // ir a mesa
        }
    } while (tecla != '1' && tecla != '2');

    return tecla - '0'; // 1 o 2
}

// ============================================================
//  FUNCION: Turno del jugador
// ============================================================
void turnoJugador() {
    bool turnoCompleto = false;

    while (!turnoCompleto) {
        int accion = vistaOponente();

        if (accion == 3) {
            // Ir a la mesa
            vistaMesa();
            // Volver a vista oponente
            continue;
        }

        // Disparar
        if (cargador.indice >= cargador.totalBalas) {
            // Cargador vacio, recargar
            inicializarCargador();
        }

        int balaActual = cargador.balas[cargador.indice];
        cargador.indice++;

        int danio = sierraActiva ? 2 : 1;
        sierraActiva = false; // se consume

        bool esReal = (balaActual == 1);
        bool disparoASiMismo = (accion == 1);

        if (esReal) {
            if (disparoASiMismo) {
                jugador.vidas -= danio;
                if (jugador.vidas < 0) jugador.vidas = 0;
            } else {
                oponente.vidas -= danio;
                if (oponente.vidas < 0) oponente.vidas = 0;
            }
        }

        mostrarResultadoDisparo(esReal, disparoASiMismo, danio);
        turnoCompleto = true;

        // Si bala de fogueo y se disparo a si mismo -> turno extra (regla de RR)
        if (!esReal && disparoASiMismo) {
            color(10);
            gotoxy(30, 10);
            cout << "Bala de fogueo en ti mismo: Ganas un turno extra!";
            Sleep(1500);
            turnoCompleto = false; // turno extra
        }
    }
}

// ============================================================
//  FUNCION: Turno del oponente (IA)
// ============================================================
void turnoOponente() {
    if (esposaActiva) {
        esposaActiva = false;
        limpiarPantalla();
        dibujarBorde();
        color(13);
        gotoxy(30, 15);
        cout << "El oponente intenta moverse... pero esta esposado!";
        gotoxy(30, 17);
        cout << "El oponente pierde su turno.";
        Sleep(2000);
        esperarContinuar();
        return;
    }

    limpiarPantalla();
    dibujarBorde();
	Sleep(1000);
    color(9);
    gotoxy(40, 2);
    cout << "=== TURNO DEL OPONENTE ===";
	Sleep(1500);
    color(7);
    gotoxy(30, 10);
    cout << "El oponente reflexiona...";
    Sleep(1500);

    if (cargador.indice >= cargador.totalBalas) {
        inicializarCargador();
    }

    int balaActual = cargador.balas[cargador.indice];
    cargador.indice++;

    // IA simple: 50% disparar a jugador, 50% a si mismo
    bool disparaAJugador = (rand() % 2 == 0);
    bool esReal = (balaActual == 1);

    gotoxy(30, 12);
    if (disparaAJugador) {
        cout << "El oponente apunta hacia TI...";
    } else {
        cout << "El oponente se apunta a si mismo...";
    }
    Sleep(1500);

    if (esReal) {
        if (disparaAJugador) {
            jugador.vidas -= 1;
            if (jugador.vidas < 0) jugador.vidas = 0;
            color(12);
            gotoxy(30, 15);
            cout << "BALA REAL! Te han disparado! Pierdes 1 vida.";
        } else {
            oponente.vidas -= 1;
            if (oponente.vidas < 0) oponente.vidas = 0;
            color(12);
            gotoxy(30, 15);
            cout << "BALA REAL! El oponente se mojo. El pierde 1 vida.";
        }
    } else {
        color(9);
        gotoxy(30, 15);
        cout << "Bala de fogueo. Solo un click. No pasa nada.";

        if (!disparaAJugador) {
            // Turno extra para el oponente (bala de fogueo en si mismo)
            Sleep(1000);
            gotoxy(30, 17);
            color(13);
            cout << "El oponente gana un turno extra!";
            Sleep(1500);

            // Segundo disparo del oponente
            if (cargador.indice >= cargador.totalBalas) {
                inicializarCargador();
            }
            int bala2 = cargador.balas[cargador.indice];
            cargador.indice++;
            bool esReal2 = (bala2 == 1);
            bool disparo2 = (rand() % 2 == 0);

            gotoxy(30, 19);
            color(7);
            if (disparo2) {
                cout << "El oponente apunta de nuevo hacia TI...";
            } else {
                cout << "El oponente vuelve a apuntarse...";
            }
            Sleep(1000);

            if (esReal2 && disparo2) {
                jugador.vidas -= 1;
                if (jugador.vidas < 0) jugador.vidas = 0;
                color(12);
                gotoxy(30, 21);
                cout << "Bala real en el turno extra! Pierdes 1 vida.";
            } else if (esReal2 && !disparo2) {
                oponente.vidas -= 1;
                if (oponente.vidas < 0) oponente.vidas = 0;
                color(12);
                gotoxy(30, 21);
                cout << "Bala real en turno extra. El oponente pierde 1 vida.";
            } else {
                color(9);
                gotoxy(30, 21);
                cout << "Fogueo de nuevo. El turno termina.";
            }
        }
    }

    color(7);
    mostrarVidas(25, 25, jugador.vidas, jugador.vidasMax, jugador.nombre);
    mostrarVidas(25, 27, oponente.vidas, oponente.vidasMax, "Oponente");

    Sleep(1500);
    esperarContinuar();
}

// ============================================================
//  FUNCION: Iniciar nueva ronda
// ============================================================
void iniciarRonda() {
    // Calcular vidas del oponente segun ronda
    oponente.vidasMax = 4 + rondaActual; // ronda 1: 5, ronda 2: 6, ...
    oponente.vidas = oponente.vidasMax;

    jugador.vidasMax = 5;
    jugador.vidas = 5;

    // Restaurar opciones
    opciones.lupa       = true;
    opciones.sierra     = true;
    opciones.esposas    = true;
    opciones.hamburguesa = true;

    lupaActiva   = false;
    sierraActiva = false;
    esposaActiva = false;

    // Nuevo cargador
    inicializarCargador();

    limpiarPantalla();
    dibujarBorde();
    color(14);
    gotoxy(40, 10);
    cout << "=== RONDA " << rondaActual << " de " << rondasTotales << " ===";

    gotoxy(30, 13);
    color(7);
    cout << jugador.nombre << ": " << jugador.vidasMax << " vidas";
    gotoxy(30, 15);
    cout << "Oponente: " << oponente.vidasMax << " vidas";

    gotoxy(30, 18);
    color(10);
    cout << "Los objetos de la mesa se han restaurado.";

    Sleep(2000);
    esperarContinuar();
}

// ============================================================
//  FUNCION: Pantalla de fin de ronda
// ============================================================
void finDeRonda(bool ganoJugador) {
    limpiarPantalla();
    dibujarBorde();

    if (ganoJugador) {
        color(10);
        gotoxy(35, 12);
        cout << "El oponente llego a 0 vidas! Ganaste esta ronda!";
    } else {
        color(12);
        gotoxy(35, 12);
        cout << "Llegaste a 0 vidas. Perdiste esta ronda...";
    }

    gotoxy(35, 15);
    color(7);
    cout << "Ronda " << rondaActual << " de " << rondasTotales << " completada.";

    rondaActual++;

    Sleep(2000);
    esperarContinuar();
}

// ============================================================
//  ESCENARIO FINAL
// ============================================================
void escenarioFinal() {
    limpiarPantalla();
    dibujarBorde();
    reproducirMusica("narracion.mp3");

//--------------------------------------------------------------------
system("cls");

Sleep(1500);
color(6);
gotoxy(52, 6); cout << "¡Enhorabuena!";
Sleep(2000);
color(7);
gotoxy(39, 10); cout << "Al Fin has dado muerte al Dealer.";
Sleep(2500);

gotoxy(17, 15); cout << "El hedor de la polvora aun mora en el aire. Ninguna ovacion os recibe;";
gotoxy(26, 17); cout << "ningun jubilo corona vuestra victoria.";
Sleep(8200);

system("cls");

//--------------------------------------------------------------------

gotoxy(20, 7); cout << "Sobre la mesa descansa un maletin de cuero, entreabierto, henchido";
gotoxy(26, 9); cout << "de billetes aun tibios y maculados de sangre.";
Sleep(8200);

gotoxy(56, 14); cout << "No dudais.";
Sleep(1000);

gotoxy(56, 17); cout << "Lo tomais.";
Sleep(1000);

gotoxy(40, 21); cout << "Tornais el rostro hacia la salida.";
Sleep(3200);

system("cls");

//--------------------------------------------------------------------

gotoxy(13, 5); cout << "Al cruzar el balcon de la sala, tropezais con un caballero que";
gotoxy(16, 7); cout << "hasta entonces reposaba inmovil, apoyado sobre la barandilla";
gotoxy(26, 9); cout << "como estatua olvidada.";
Sleep(10000);

gotoxy(14, 14); cout << "Al posar sus ojos sobre el maletin, su semblante se trueca";
gotoxy(42, 16); cout << "en espanto.";
Sleep(3200);

gotoxy(31, 20); cout << "Con subita violencia os aferra del brazo.";
Sleep(4600);


system("cls");

//--------------------------------------------------------------------

gotoxy(13, 7); cout << "\"!Necio!... !Solo hay una manera de poner fin a esta condena!...\"";
gotoxy(18, 10); cout << "\"!Entregadme el maldito maletin!\"";
Sleep(7200);

gotoxy(43, 15); cout << "No atendeis a sus voces.";
Sleep(1200);

gotoxy(52, 18); cout << "Forcejeais.";
Sleep(1000);

gotoxy(33, 21); cout << "Vuestra desesperacion vence a la suya.";
Sleep(3000);


system("cls");

//--------------------------------------------------------------------

gotoxy(43, 7); cout << "Un solo empellon basta.";
Sleep(2400);

gotoxy(39, 11); cout << "El hombre pierde pie.";
Sleep(2300);

gotoxy(17, 15); cout << "Su cuerpo rebasa la barandilla y es tragado por el vacio.";
Sleep(4200);

gotoxy(33, 20); cout << "Esperais el estruendo de su caida...";
Sleep(2900);

gotoxy(46, 23); cout << "Mas jamas llega.";
Sleep(1400);


system("cls");

//--------------------------------------------------------------------

gotoxy(28, 7); cout << "Sin volver la vista atras, alcanzais la puerta.";
Sleep(2800);

gotoxy(45, 11); cout << "La abris con manos temblorosas.";
Sleep(3000);


system("cls");

//--------------------------------------------------------------------

gotoxy(53, 6); cout << "No hay pasillo.";
Sleep(1500);

gotoxy(54, 10); cout << "No hay calle.";
Sleep(1500);

gotoxy(51, 14); cout << "No hay libertad.";
Sleep(1500);

gotoxy(26, 19); cout << "Tan solo una oscuridad sin termino.";
Sleep(2800);


system("cls");

//--------------------------------------------------------------------

gotoxy(53, 7); cout << "Un paso basta.";
Sleep(1500);

gotoxy(37, 11); cout << "El suelo desaparece bajo vuestros pies.";
Sleep(2700);

gotoxy(56, 16); cout << "Caeis.";
Sleep(1200);

gotoxy(20, 21); cout << "En el ultimo instante vuestra diestra alcanza la perilla.";
Sleep(3900);


system("cls");

//--------------------------------------------------------------------

gotoxy(28, 7); cout << "Quedais suspendido entre la nada y el abismo.";
Sleep(2500);

gotoxy(46, 12); cout << "El maletin...";
Sleep(1600);

gotoxy(47, 15); cout << "Resbala.";
Sleep(1400);

gotoxy(55, 18); cout << "Cae.";
Sleep(900);

gotoxy(55, 20); cout << "Cae.";
Sleep(900);

gotoxy(55, 22); cout << "Cae...";
Sleep(900);

system("cls");

//--------------------------------------------------------------------

gotoxy(27, 14); cout << "Ningun sonido anuncia su fin.";
Sleep(2500);

system("cls");

//--------------------------------------------------------------------

gotoxy(22, 7); cout << "Con inmenso esfuerzo tornáis a incorporaros.";
Sleep(2600);

gotoxy(48, 12); cout << "Cerrais la puerta.";
Sleep(1600);

gotoxy(54, 17); cout << "Y entonces...";
Sleep(1800);

gotoxy(48, 21); cout << "Comprendeis.";
Sleep(1800);


system("cls");

//--------------------------------------------------------------------

gotoxy(49, 7); cout << "No hubo recompensa.";
Sleep(2400);

gotoxy(46, 11); cout << "Nunca la hubo.";
Sleep(2400);

gotoxy(20, 16); cout << "El maletin jamas fue premio alguno.";
Sleep(3900);

gotoxy(31, 21); cout << "Fue la postrera jugada del Dealer.";
Sleep(3800);


system("cls");

//--------------------------------------------------------------------

gotoxy(18, 8); cout << "La última bala disparada por un hombre ya difunto.";
Sleep(3900);

gotoxy(17, 14); cout << "Pues al tomar aquello que no os pertenecia, quebrantasteis";
gotoxy(24, 16); cout << "por vuestra propia voluntad el unico pacto";
gotoxy(36, 18); cout << "que aun os protegia.";
Sleep(8900);


system("cls");

//--------------------------------------------------------------------

gotoxy(46, 5); cout << "Sobre la mesa...";
Sleep(1800);

gotoxy(38, 10); cout << "El contrato permanecia intacto.";
Sleep(1800);

gotoxy(19, 15); cout << "En su angulo inferior, ocultas bajo diminutas letras, rezaban";
gotoxy(48, 17); cout << "sus ultimas palabras:";
Sleep(7100);


system("cls");

//--------------------------------------------------------------------

gotoxy(8,6);  cout << "\"Quien suscribe el presente acepta participar en el Juego";
gotoxy(10,8); cout << "con la sola condicion de alcanzar la victoria.\"";

gotoxy(11,12); cout << "\"Cumplida esta, recobrara unicamente aquello que le fue";
gotoxy(30,14); cout << "arrebatado: su libertad.\"";

Sleep(13500);

gotoxy(51,20); cout << "Nada mas.";
Sleep(900);

gotoxy(50,22); cout << "Nada menos.";
Sleep(900);

system("cls");

//--------------------------------------------------------------------

gotoxy(41,8); cout << "El oro no figuraba";
gotoxy(49,10); cout << "en el acuerdo.";
Sleep(1800);

gotoxy(51,15); cout << "La codicia...";
Sleep(1500);

gotoxy(46,18); cout << "Tampoco.";
Sleep(1000);

system("cls");

//--------------------------------------------------------------------

gotoxy(19,8); cout << "El Dealer no necesitó mataros.";
Sleep(2000);

gotoxy(39,14); cout << "Basto con dejaros elegir.";
Sleep(2000);

system("cls");

//--------------------------------------------------------------------

gotoxy(46,5); cout << "Alzais la mirada.";
Sleep(1800);

gotoxy(16,10); cout << "Ya no os halláis junto a la puerta.";

Sleep(2800);

gotoxy(18,15); cout << "Descansais apoyado sobre la misma barandilla. Donde aquel desconocido aguardaba.";
Sleep(4200);

gotoxy(31,20); cout << "El mismo humo espeso.";
Sleep(2000);

gotoxy(35,25); cout << "La misma musica distante.";
Sleep(2000);

gotoxy(33,28); cout << "El mismo vacío bajo vuestros pies.";
Sleep(2400);


system("cls");

//--------------------------------------------------------------------

gotoxy(40,8); cout << "Extraniamente...";
Sleep(1000);

gotoxy(25,14); cout << "Recordais haber permanecido alli desde siempre.";
Sleep(3800);


system("cls");

//--------------------------------------------------------------------

gotoxy(28,8); cout << "Con manos que ya no sentis vuestras...";
Sleep(2200);

gotoxy(47,13); cout << "Sacais un cigarrillo.";
Sleep(1900);

gotoxy(51,18); cout << "Lo encendeis.";
Sleep(1900);

gotoxy(54,22); cout << "Esperais.";
Sleep(1200);


system("cls");

//--------------------------------------------------------------------

gotoxy(28,7); cout << "Algun dia otro desdichado vencera al Dealer.";
Sleep(2500);

gotoxy(25,13); cout << "Hallara el mismo maletin.";
Sleep(2000);

gotoxy(27,18); cout << "Creera haber escapado.";
Sleep(1900);


system("cls");

//--------------------------------------------------------------------

gotoxy(20,8); cout << "Y cuando corra desesperado hacia aquella puerta...";
Sleep(3500);

gotoxy(17,15); cout << "Vos le suplicareis entre gritos:";

Sleep(1700);

gotoxy(10,21); cout << "\"!Solo hay una manera de acabar con esto!... !Entregadme el maldito maletin!\"";

Sleep(5000);


system("cls");

//--------------------------------------------------------------------

gotoxy(37,9); cout << "Mas sabeis que no os escuchara.";
Sleep(1800);

gotoxy(43,16); cout << "Porque...";
Sleep(1000);

gotoxy(34,20); cout << "Vos tampoco escuchasteis.";
Sleep(6500);

system("cls");
    esperarContinuar();
}

// ============================================================
//  ESCENARIO 3: INTRODUCCION AL DUELO
// ============================================================
void escenario3Intro() {
    // Dialogo inicial del oponente
    limpiarPantalla();
    dibujarBorde();
	reproducirMusica("bano.mp3");
    color(11);
    gotoxy(40, 2);
    cout << "=== EL ENCUENTRO ===";

    color(7);
    // Placeholder del escenario (callejon/cuarto oscuro)
gotoxy(10, 1); cout << "                       ░▒▒ ░░▓▒                         " << endl;
gotoxy(10, 2); cout << "               ░░░▒▓▓▓▒▒▒▒▒▒▓▒▒░      ░  ░              " << endl;
gotoxy(10, 3); cout << "            ▒▒▓▓▓▒▓▓▓▓█▒▒▒▓███▒▒▒    ░▒▓▓▓▒▓▒           " << endl;
gotoxy(10, 4); cout << "         ░▒▒▒▒▒▒▒▒▒▒█████▓▓████▒▒░  ░▒▓▓██▓█▓▓▓░        " << endl;
gotoxy(10, 5); cout << "       ░▒▒▒▒▒░░░░    ▒▒▓▓▓▓▓█▓▒▒▒▒░ ░▒▒▒▓▓████▓▓▒░      " << endl;
gotoxy(10, 6); cout << "      ▒▒▒▒▒░         ░▓▒▓▒▒▒▒▒▒▒▒▒▒░░░ ░░░░░░▒▒▒▒▓▒     " << endl;
gotoxy(10, 7); cout << "    ░▒▒▒▒▒▒           ▒▒▓▒▒▒▒░▒▒▒▒▒▒░       ░▒▓█▒▓▒▒    " << endl;
gotoxy(10, 8); cout << "    ▒▒▓▒▒▒░░░         ░▒▒▒▒▒▒▒▒▒▒▒▒▒         ▒▒▓▓▒▒▒▒░  " << endl;
gotoxy(10, 9); cout << "   ░▒▒▒▓▒▒▒░▒         ▒░▒▒▓▓██▓▒▓▒▒▒         ░▒▓▒▒▒▒▒▒  " << endl;
gotoxy(10, 10); cout << "  ░▒▒▓▓▒▒░ ░         ░▒████████▓▒▒▒▒          ▒▒▓▓▒▒▒▒  " << endl;
gotoxy(10, 11); cout << "  ░▒▓▒▒▒▓▒▒          ░██████████▒▒▒▒▒       ▒░░░▒▒▒▒▒░░ " << endl;
gotoxy(10, 12); cout << "  ▒██▓▓▓▓▓▒▒▒░░░░░▒▒▒▒██████████▒▒▒▒▒░▒▒▒▒   ░░▒▒▒▒▒▒▒░ " << endl;
gotoxy(10, 13); cout << " ░▒▓▓▓▒▒▓████████▓▓▓▒▒▓██████████▓▓▒▒▓▒▒▒▒▒▒░░░▒▒▒▒▒▒░  " << endl;
gotoxy(10, 14); cout << " ▒▒▒░░░░▒▓▓████████████████████████▒▒▒▒▒▓▓▓▒▒▒▒▓▒▒▒▓▒░░ " << endl;
gotoxy(10, 15); cout << " ▓▒░     ░████████████████████████▓▒▒▒▒▒▒▒▒▒▓▒▒▒▒▒▒▓▓▒░ " << endl;
gotoxy(10, 16); cout << " ▒▒░    ░  ▒██████████▓▓████████▒▒▒▒▒▒▒▒▓▓▓▓▒░    ░▒▒▒░ " << endl;
gotoxy(10, 17); cout << " ▒▓░     ░██▒▒▒▒▓██████▓▓▒▒▓███▓▒▒▒▒▓███▓▓▒        ░░▒░ " << endl;
gotoxy(10, 18); cout << " ▒▓░     ████▒▒░░▒▒▓████████▓▓▒▒▒▒▓▓▓▓▒▒░░▓▒       ░▒▒░ " << endl;
gotoxy(10, 19); cout << "  ▓▓░   █░▓█▓██░░  ░░▒▒▒▒▒▒▒▓▒▒▒▒▒░░▒░ ░▒▓▒▓▓▒      ▒▒  " << endl;
gotoxy(10, 20); cout << "  ░▓▓░   ░█ ░█ ▓▒          ░░▒░▒▒░      ▒▓▒  ░▓     ░   " << endl;
gotoxy(10, 21); cout << "   ▒▒▓▒░    ▒▒ ▓░▒░░░▓▓▒          ░░░░  ░▓▓             " << endl;
gotoxy(10, 22); cout << "    ░▒▒▒▒░  ░▒  ░░░█░█▓▓▓░        ░░  ░  ░▒░            " << endl;
gotoxy(10, 23); cout << "     ░▒▒▒▒▒▒▒     ░░ █░ ▓▓▒░     ░  ░      ░            " << endl;
gotoxy(10, 24); cout << "       ░▒▒▒▓▓▒▒▒░    ░   ▒ ░    ░    ░                  " << endl;
gotoxy(10, 25); cout << "        ░▒░▒▒▒▒▒▒▒▒░░                                   " << endl;
gotoxy(10, 26); cout << "           ░░▒▒░░▒▒▒▒▒▒▒▒▒░░                            " << endl;
gotoxy(10, 27); cout << "             ░░░░░░░░░░ ░░                              " << endl;
gotoxy(10, 28); cout << "                    ░                                    " << endl;

    // Dialogo del oponente en castellano antiguo
    color(13); // magenta
    gotoxy(70, 16);
    cout << "\"Bien hallado seas, forastero...";
	Sleep(1800);
    gotoxy(70, 17);
    cout << "Tiempo ha que no veia alma alguna cruzar";
	Sleep(1800);    
    gotoxy(70, 18);
    cout << "esas puertas...";
	Sleep(1800);
    gotoxy(70, 19);
    cout << "Acercaos, acercaos... os tengo preparado";
	Sleep(1800);
    gotoxy(70, 20);
    cout << "un jueguecillo de lo mas... entretenido.\"";
    Sleep(3000);
    esperarContinuar();

    // Oponente pregunta
    limpiarPantalla();
    dibujarBorde();

    color(11);
    gotoxy(40, 2);
    cout << "=== LA PROPUESTA ===";

    color(13);
    gotoxy(10, 8);
    cout << "Oponente: \"Y bien... quereis jugar conmigo?";
    gotoxy(10, 9);
    cout << "           Tengo aqui una escopeta... y el tiempo";
    gotoxy(10, 10);
    cout << "           que os sobra esta noche es mucho, creo yo.\"";

    color(7);
    gotoxy(10, 14);
    cout << "El oponente te observa con una sonrisa que no llega a los ojos.";

    // Menu de eleccion
    int eleccion = 0; // 0 = aceptar, 1 = negarse
    bool decidido = false;

    while (!decidido) {
        color(eleccion == 0 ? 14 : 7);
        gotoxy(20, 18);
        cout << "[ 1. ACEPTAR el desafio ]";

        color(eleccion == 1 ? 14 : 7);
        gotoxy(20, 20);
        cout << "[ 2. NEGARSE ]";

        color(7);
        gotoxy(10, 23);
        cout << "Usa flechas ARRIBA/ABAJO y ENTER para elegir";

        int tecla = leerTecla();
        switch (tecla) {
            case TECLA_UP:   eleccion = 0; break;
            case TECLA_DOWN: eleccion = 1; break;
            case TECLA_ENTER:
                decidido = true;
                break;
        }
    }

    limpiarPantalla();
    dibujarBorde();

    if (eleccion == 1) {
        // Negarse: el oponente cierra la puerta
        color(12);
        gotoxy(10, 10);
        cout << "Das media vuelta hacia la puerta...";
        Sleep(1500);
        gotoxy(10, 12);
        cout << "SLAM!";
        Sleep(800);
        color(13);
        gotoxy(10, 14);
        cout << "\"Como ves... la puerta ya no existe para ti.\"";
        gotoxy(10, 15);
        cout << "\"Jugaras de todas formas, amigo mio.\"";
        Sleep(2000);
        esperarContinuar();
        
        // Aceptar: firmar contrato
        limpiarPantalla();
        dibujarBorde();

        color(11);
        gotoxy(40, 2);
        cout << "=== EL CONTRATO ===";

        color(13);
        gotoxy(10, 5);
        cout << "Oponente: \"Excelente decision... Antes de comenzar,";
        gotoxy(10, 6);
        cout << "           os pido que firme is este humilde contrato.";
        gotoxy(10, 7);
        cout << "           Una simple formalidad... nada mas.\"";

        color(7);
        gotoxy(10, 9);  cout << "  +------------------------------------------------------------+";
        gotoxy(10, 10); cout << "  |                           CONTRATO                         |";
        gotoxy(10, 11); cout << "  |                                                            |";
        gotoxy(10, 12); cout << "  | Quien suscribe el presente acepta participar en el Juego   |";
        gotoxy(10, 13); cout << "  | con la sola condicion de alcanzar la victoria.             |";
        gotoxy(10, 14); cout << "  |                                                            |";
        gotoxy(10, 15); cout << "  | Cumplida esta, recobrara unicamente aquello que le fue     |";
        gotoxy(10, 16); cout << "  | arrebatado: su libertad.                                   |";
        gotoxy(10, 17); cout << "  |                                                            |";
        gotoxy(10, 18); cout << "  | Nombre: ______________________________                     |";        
        gotoxy(10, 19); cout << "  +------------------------------------------------------------+";

		gotoxy(22,18);
        color(6);
        cin >> jugador.nombre;

        Sleep(1500);

        color(13);
        gotoxy(10, 24);
        cout << "Oponente: \"" << jugador.nombre << "... que nombre tan... interesante.";
        gotoxy(10, 26);
        cout << "           Bien. Que comience el juego.\"";

        Sleep(2000);
        esperarContinuar();
        
    } else {
        // Aceptar: firmar contrato
        limpiarPantalla();
        dibujarBorde();

        color(11);
        gotoxy(40, 2);
        cout << "=== EL CONTRATO ===";

        color(13);
        gotoxy(10, 5);
        cout << "Oponente: \"Excelente decision... Antes de comenzar,";
        gotoxy(10, 6);
        cout << "           os pido que firme is este humilde contrato.";
        gotoxy(10, 7);
        cout << "           Una simple formalidad... nada mas.\"";

        color(7);
        gotoxy(10, 9);  cout << "  +------------------------------------------------------------+";
        gotoxy(10, 10); cout << "  |                           CONTRATO                         |";
        gotoxy(10, 11); cout << "  |                                                            |";
        gotoxy(10, 12); cout << "  | Quien suscribe el presente acepta participar en el Juego   |";
        gotoxy(10, 13); cout << "  | con la sola condicion de alcanzar la victoria.             |";
        gotoxy(10, 14); cout << "  |                                                            |";
        gotoxy(10, 15); cout << "  | Cumplida esta, recobrara unicamente aquello que le fue     |";
        gotoxy(10, 16); cout << "  | arrebatado: su libertad.                                   |";
        gotoxy(10, 17); cout << "  |                                                            |";
        gotoxy(10, 18); cout << "  | Nombre: ______________________________                     |";        
        gotoxy(10, 19); cout << "  +------------------------------------------------------------+";

		gotoxy(22,18);
        color(6);
        cin >> jugador.nombre;

        Sleep(1500);

        color(13);
        gotoxy(10, 24);
        cout << "Oponente: \"" << jugador.nombre << "... que nombre tan... interesante.";
        gotoxy(10, 26);
        cout << "           Bien. Que comience el juego.\"";

        Sleep(2000);
        esperarContinuar();
    }

    // Camara: mostrar estado (acercamiento)
    limpiarPantalla();
    dibujarBorde();

    color(11);
    gotoxy(35, 2);
    cout << "=== ESTADO DEL JUEGO - RONDA 1 ===";

    jugador.vidasMax = 5;
    jugador.vidas = 5;
    oponente.vidasMax = 5;
    oponente.vidas = 5;

    color(7);
    gotoxy(20, 8);  cout << "Jugador: " << jugador.nombre;
    mostrarVidas(20, 10, jugador.vidas, jugador.vidasMax, "Tus vidas");
    mostrarVidas(20, 13, oponente.vidas, oponente.vidasMax, "Oponente");

    gotoxy(20, 17);
    cout << "Generando cargador...";
    inicializarCargador();
    Sleep(1000);
    mostrarCargador(20, 19, false);

    gotoxy(20, 22);
    color(6);
    cout << "Las balas estan mezcladas. No sabes cuales son reales.";

    Sleep(2000);
    esperarContinuar();
}

// ============================================================
//  LOOP PRINCIPAL DEL JUEGO (ESCENARIO 3)
// ============================================================
void escenario3() {
    escenario3Intro();

    while (rondaActual <= rondasTotales) {
        iniciarRonda();

        // Loop de la ronda
        while (jugador.vidas > 0 && oponente.vidas > 0) {
            // Verificar cargador
            if (cargador.indice >= cargador.totalBalas) {
                inicializarCargador();
                limpiarPantalla();
                dibujarBorde();
                color(11);
                gotoxy(35, 15);
                cout << "Cargador vacio. Recargando...";
                Sleep(1500);
                mostrarCargador(35, 17, false);
                Sleep(1000);
                esperarContinuar();
            }

            turnoJugador();

            if (oponente.vidas <= 0 || jugador.vidas <= 0) break;

            turnoOponente();
        }

        bool ganoJugador = (oponente.vidas <= 0);
        finDeRonda(ganoJugador);

        if (rondaActual > rondasTotales) break;
    }
	detenerMusica();
    escenarioFinal();
    
}

// ============================================================
//  DIBUJOS PARA FUNCION CONTRASEÑA Y FUNCION C_INCORRECTA
// ============================================================
void caja()
{SetConsoleOutputCP(CP_UTF8);
gotoxy(40,12); cout<<"┌───────────────────────────────────────────────┐";
gotoxy(40,13); cout<<"│                                               │";
gotoxy(40,14); cout<<"│                                               │";
gotoxy(40,15); cout<<"│                                               │";
gotoxy(40,16); cout<<"└───────────────────────────────────────────────┘";
}
void caja2()
{SetConsoleOutputCP(CP_UTF8);
gotoxy(32,10); cout<<"┌─────────────────────────────────────────────────────────┐";
gotoxy(32,11); cout<<"│                                                         │";
gotoxy(32,12); cout<<"│                                                         │";
gotoxy(32,13); cout<<"│                                                         │";
gotoxy(32,14); cout<<"│                                                         │";
gotoxy(32,15); cout<<"└─────────────────────────────────────────────────────────┘";
}
// ============================================================
//  FUNCION CONTRASEÑA
// ============================================================
bool clave()
{
	int claveCorrecta=1234;
	int clave;
for (int intentos=1; intentos<=3; intentos++)
	{caja();
	gotoxy(42,14);cout<<"ingrese clave: ";
	cin>> clave;
	limpiarPantalla();
	if (clave==claveCorrecta)
	 {return true;
	  break;
	 }
	  else
	 {limpiarPantalla();
	  caja();
	  gotoxy(42,14);cout<<"Clave incorrecta."<<(3-intentos)<<" intentos restantes."<<endl;
	  getch();
	 }
    }return false;
}
// ============================================================
//  FUNCION: Dar una pequeña bienvenda al usuario antes del juego.(Si la contraseña es correcta)
// ============================================================
void cambiandoCo(int color)
{
    SetConsoleTextAttribute(GetStdHandle(STD_OUTPUT_HANDLE), color);
}

void Bienvenida()
{
    int colores[] = {15, 7, 8, 0}; // Blanco -> Gris -> Gris oscuro -> Gris -> Blanco
    reproducirMusica("audioterror.mp3");

    for (int i = 0; i < 4; i++)
    {
        system("cls");
        cambiandoCo(colores[i]);
        
        
        gotoxy(0,8);cout << "╔═══════════════════════════════════════════════════════════════════════════════════════════════════════════════════════════════════════╗" << endl;
        gotoxy(0,9);cout << "║ ▄▄▄▄▄▄▄▄▄▄  ▄▄▄▄▄▄▄▄▄▄▄  ▄▄▄▄▄▄▄▄▄▄▄  ▄▄        ▄  ▄               ▄  ▄▄▄▄▄▄▄▄▄▄▄  ▄▄        ▄  ▄▄▄▄▄▄▄▄▄▄▄  ▄▄▄▄▄▄▄▄▄▄   ▄▄▄▄▄▄▄▄▄▄▄ ║" << endl;
        gotoxy(0,10);cout << "║▐░░░░░░░░░░▌▐░░░░░░░░░░░▌▐░░░░░░░░░░░▌▐░░▌      ▐░▌▐░▌             ▐░▌▐░░░░░░░░░░░▌▐░░▌      ▐░▌▐░░░░░░░░░░░▌▐░░░░░░░░░░▌ ▐░░░░░░░░░░░▌║" << endl;
        gotoxy(0,11);cout << "║▐░█▀▀▀▀▀▀▀█░▌▀▀▀▀█░█▀▀▀▀ ▐░█▀▀▀▀▀▀▀▀▀ ▐░▌░▌     ▐░▌ ▐░▌           ▐░▌ ▐░█▀▀▀▀▀▀▀▀▀ ▐░▌░▌     ▐░▌ ▀▀▀▀█░█▀▀▀▀ ▐░█▀▀▀▀▀▀▀█░▌▐░█▀▀▀▀▀▀▀█░▌║" << endl;
        gotoxy(0,12);cout << "║▐░▌       ▐░▌    ▐░▌     ▐░▌          ▐░▌▐░▌    ▐░▌  ▐░▌         ▐░▌  ▐░▌          ▐░▌▐░▌    ▐░▌     ▐░▌     ▐░▌       ▐░▌▐░▌       ▐░▌║" << endl;
        gotoxy(0,13);cout << "║▐░█▄▄▄▄▄▄▄█░▌    ▐░▌     ▐░█▄▄▄▄▄▄▄▄▄ ▐░▌ ▐░▌   ▐░▌   ▐░▌       ▐░▌   ▐░█▄▄▄▄▄▄▄▄▄ ▐░▌ ▐░▌   ▐░▌     ▐░▌     ▐░▌       ▐░▌▐░▌       ▐░▌║" << endl;
        gotoxy(0,14);cout << "║▐░░░░░░░░░░▌     ▐░▌     ▐░░░░░░░░░░░▌▐░▌  ▐░▌  ▐░▌    ▐░▌     ▐░▌    ▐░░░░░░░░░░░▌▐░▌  ▐░▌  ▐░▌     ▐░▌     ▐░▌       ▐░▌▐░▌       ▐░▌║" << endl;
        gotoxy(0,15);cout << "║▐░█▀▀▀▀▀▀▀█░▌    ▐░▌     ▐░█▀▀▀▀▀▀▀▀▀ ▐░▌   ▐░▌ ▐░▌     ▐░▌   ▐░▌     ▐░█▀▀▀▀▀▀▀▀▀ ▐░▌   ▐░▌ ▐░▌     ▐░▌     ▐░▌       ▐░▌▐░▌       ▐░▌║" << endl;
        gotoxy(0,16);cout << "║▐░▌       ▐░▌    ▐░▌     ▐░▌          ▐░▌    ▐░▌▐░▌      ▐░▌ ▐░▌      ▐░▌          ▐░▌    ▐░▌▐░▌     ▐░▌     ▐░▌       ▐░▌▐░▌       ▐░▌║" << endl;
        gotoxy(0,17);cout << "║▐░█▄▄▄▄▄▄▄█░▌▄▄▄▄█░█▄▄▄▄ ▐░█▄▄▄▄▄▄▄▄▄ ▐░▌     ▐░▐░▌       ▐░▐░▌       ▐░█▄▄▄▄▄▄▄▄▄ ▐░▌     ▐░▐░▌ ▄▄▄▄█░█▄▄▄▄ ▐░█▄▄▄▄▄▄▄█░▌▐░█▄▄▄▄▄▄▄█░▌║" << endl;
        gotoxy(0,18);cout << "║▐░░░░░░░░░░▌▐░░░░░░░░░░░▌▐░░░░░░░░░░░▌▐░▌      ▐░░▌        ▐░▌        ▐░░░░░░░░░░░▌▐░▌      ▐░░▌▐░░░░░░░░░░░▌▐░░░░░░░░░░▌ ▐░░░░░░░░░░░▌║" << endl;
        gotoxy(0,19);cout << "║ ▀▀▀▀▀▀▀▀▀▀  ▀▀▀▀▀▀▀▀▀▀▀  ▀▀▀▀▀▀▀▀▀▀▀  ▀        ▀▀          ▀          ▀▀▀▀▀▀▀▀▀▀▀  ▀        ▀▀  ▀▀▀▀▀▀▀▀▀▀▀  ▀▀▀▀▀▀▀▀▀▀   ▀▀▀▀▀▀▀▀▀▀▀ ║" << endl;
        gotoxy(0,20);cout << "╚═══════════════════════════════════════════════════════════════════════════════════════════════════════════════════════════════════════╝" << endl;
        
        cout << endl;

        Sleep(600);
    }
    
    system("cls");
    cambiandoCo[15];
    
	for(int i = 0; i < 4; i++)
	{
		system("cls");
		cambiandoCo(colores[i]);
		
		cout << "╔══════════════════════════════════════════════════════════════════════════════════════════════════╗" << endl;
        cout << "║██████╗██████╗█████████████╗ █████╗██████╗ █████╗███████████████╗    ██████╗ █████╗██████╗ █████╗ ║" << endl;
        cout << "║██╔══████╔══████╔════██╔══████╔══████╔══████╔══██╚══██╔══██╔════╝    ██╔══████╔══████╔══████╔══██╗║" << endl;
        cout << "║██████╔██████╔█████╗ ██████╔█████████████╔███████║  ██║  █████╗      ██████╔█████████████╔███████║║" << endl;
        cout << "║██╔═══╝██╔══████╔══╝ ██╔═══╝██╔══████╔══████╔══██║  ██║  ██╔══╝      ██╔═══╝██╔══████╔══████╔══██║║" << endl;
        cout << "║██║    ██║  ███████████║    ██║  ████║  ████║  ██║  ██║  ███████╗    ██║    ██║  ████║  ████║  ██║║" << endl;
        cout << "║╚═╝    ╚═╝  ╚═╚══════╚═╝    ╚═╝  ╚═╚═╝  ╚═╚═╝  ╚═╝  ╚═╝  ╚══════╝    ╚═╝    ╚═╝  ╚═╚═╝  ╚═╚═╝  ╚═╝║" << endl;
        cout << "║                                                                                                  ║" << endl;
        cout << "║ █████╗██████╗ ██████╗███████████████╗█████╗██████╗      █████╗██╗     ██████╗ ██████╗            ║" << endl;
        cout << "║██╔══████╔══████╔═══████╔════╚══██╔══██╔══████╔══██╗    ██╔══████║    ██╔════╝██╔═══██╗           ║" << endl;
        cout << "║█████████████╔██║   █████████╗  ██║  █████████████╔╝    █████████║    ██║  █████║   ██║           ║" << endl;
        cout << "║██╔══████╔═══╝██║   ██╚════██║  ██║  ██╔══████╔══██╗    ██╔══████║    ██║   ████║   ██║           ║" << endl;
        cout << "║██║  ████║    ╚██████╔███████║  ██║  ██║  ████║  ██║    ██║  █████████╚██████╔╚██████╔╝           ║" << endl;
        cout << "║╚═╝  ╚═╚═╝     ╚═════╝╚══════╝  ╚═╝  ╚═╝  ╚═╚═╝  ╚═╝    ╚═╝  ╚═╚══════╝╚═════╝ ╚═════╝            ║" << endl;
        cout << "║                                                                                                  ║" << endl;
        cout << "║███╗   ███╗█████╗███████╗     ██████╗██╗   █████████╗    ██████████╗   ██╗                        ║" << endl;
        cout << "║████╗ ██████╔══████╔════╝    ██╔═══████║   ████╔════╝    ╚══██╔══██║   ██║                        ║" << endl;
        cout << "║██╔████╔████████████████╗    ██║   ████║   ███████╗         ██║  ██║   ██║                        ║" << endl;
        cout << "║██║╚██╔╝████╔══██╚════██║    ██║▄▄ ████║   ████╔══╝         ██║  ██║   ██║                        ║" << endl;
        cout << "║██║ ╚═╝ ████║  █████████║    ╚██████╔╚██████╔███████╗       ██║  ╚██████╔╝                        ║" << endl;
        cout << "║╚═╝     ╚═╚═╝  ╚═╚══════╝     ╚══▀▀═╝ ╚═════╝╚══════╝       ╚═╝   ╚═════╝                         ║" << endl;
        cout << "║                                                                                                  ║" << endl;
        cout << "║█████████╗   ███████████████╗███████████████╗                                                     ║" << endl;
        cout << "║██╔════██║   ████╔════██╔══██╚══██╔══██╔════╝                                                     ║" << endl;
        cout << "║█████████║   ███████╗ ██████╔╝  ██║  █████╗                                                       ║" << endl;
        cout << "║╚════████║   ████╔══╝ ██╔══██╗  ██║  ██╔══╝                                                       ║" << endl;
        cout << "║███████╚██████╔█████████║  ██║  ██║  ███████╗                                                     ║" << endl;
        cout << "║╚══════╝╚═════╝╚══════╚═╝  ╚═╝  ╚═╝  ╚══════╝                                                     ║" << endl;
        cout << "╚══════════════════════════════════════════════════════════════════════════════════════════════════╝" << endl;
		
		cout << endl;
		Sleep(1200);
	}
	
	detenerMusica(); 

}
// ============================================================
// FUNCION BIENVENIDA: MOSTRAR SI CONTRASEÑA ES INCORRECTA
// ============================================================
void bienvenida()
{	limpiarPantalla();
	string usuario;
	cout<<"Ingrese nombre de usuario: ";
	getline(cin,usuario);
	
	
}
// ============================================================
// FUNCION C_INCORRECTA: MOSTRAR SI CONTRASEÑA ES INCORRECTA
// ============================================================
void clave_incorrecta()
{limpiarPantalla();
	caja2();
		gotoxy(34,12);cout<<"Intentó 3 veces ingresar con una clave incorrecta.";
		gotoxy(34,13);cout<<"Comuníquese con el administrador.";
		getch();
}

// ============================================================
//  ANIMACION MENU
// ============================================================
void animacionMenu(){
	while(activarAnimacionM){	
    color(7);
	gotoxy(5, 1);  cout << "                ░▒▓▓▓▓▓▓▓▓▓▒▒▒▒▒▒▓▓▓▓▓▓▒▒░                 ";
	gotoxy(5, 2);  cout << "            ░▒▓▓▓▓▓▓▓▓▓▓▓▓▓▓▒▒▒▓▓▓▓▓▓▓▓▓▓▓▓▓▒              ";
	gotoxy(5, 3);  cout << "           ░▒▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▒░           ";
	gotoxy(5, 4);  cout << "          ░▒▒▒▒▒▒▓▒▒▒▒▒▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓░         ";
	gotoxy(5, 5);  cout << "         ░▓▓▒▒░░░    ░░░▒▓▓▓▓▓▓▓▓▓▓▓▒▒▒▒░░░▒▒▒▓▓▓▓░        ";
	gotoxy(5, 6);  cout << "        ▒▓▓▒▒░          ░▒▓▓▓▓▓▓▓▓▒▒▒░░░░░░░░░▒▒▓▓▓░       ";
	gotoxy(5, 7);  cout << "       ░▓▒▒▒             ░▒▓▓▓▓▓▓▒░░░░        ░░▒▒▓▓▓      ";
	gotoxy(5, 8);  cout << "      ░▒▒▓░              ░▒▓▓▓▓▓▓▒▒▒░            ░▒▓▓▒     ";
	gotoxy(5, 9); cout << "    ░░▒▒░               ░▒▓▓▓▓▓▓▓▒▒▒░             ░▒▒▒░    ";
	gotoxy(5, 10); cout << "   ▒▓▒░▒▒              ▒▒▒▓▓▓▓▓▓▓▒▒▒░             ░░░▒▒▒   ";
	gotoxy(5, 11); cout << "  ░░░▓▓▓▒░           ░▒▒▒▒▓▓▓▓▓▓▒▒▒▒▒░            ▒▓▓▓▓▓▒  ";
	gotoxy(5, 12); cout << "  ░░ ░▒▓▓▓▒         ░▒▒▒▓▓▒▓▓▓▓▓▒▒▓▒▒▒░          ░▓▓▒░░░▒  ";
	gotoxy(5, 13); cout << "  ░░  ░▒▓▓▓▓▒░    ░▒▓▒▒▓▓▓▓▓▓▓▓▓▒▓▓▓▒▓▓▓▒     ░▒▒▓▒░░  ░░  ";
	gotoxy(5, 14); cout << " ░▒░  ▒░░▒▓▓▓▓▓▓▓▓▓▓▓▒░▒▓▓▒▒▓▓▓▓░▓▓▓▒▒▓▓▓▓▓▓▓▓▓▓▓▒░░▒░ ▒   ";
	gotoxy(5, 15); cout << "  ▒░░ ░ ░░░▒▒▓▓▓▓▓▓▓▒░░░░░░▒▒▒▒▒░░░░░░▒▒▓▓▓▓▓▓▓▓░░ ░▒░▒▒   ";
	gotoxy(5, 16); cout << "   ▒░░░░░  ░░▒▒▓▓▓▓▓▓▒▒▒▒░  ░░░░░░▒▒░▒▒▒▒▓▓▓▓▓▒░▒▒░░ ▒▒░   ";
	gotoxy(5, 17); cout << "   ░▒░░   ░▒░░░▒▓▓▓▓▓▒▓▓▓▓▒░░░░░▒▒▒▒▒▒▒▒▒▒▒▒▒░  ▒░▓▒▒▒░    ";
	gotoxy(5, 18); cout << "    ░▒▒░░ ░░   ░▒▒▓▓▓▓▓▓▓▓▓▓▓▒▒▓▒▒▒▒▒▒▓▓▓▓▒░ ░ ░░░▒▒▒░     ";
	gotoxy(5, 19); cout << "     ▒▒▒░ ░░  ░░  ░░▒▒▓▓▓▓▓▓▓▓▓▓▓▓▓▓▒▓▓▒░░     ░▒ ▒▒░      ";
	gotoxy(5, 20); cout << "     ░▒▒▒░░ ▒ ░░░  ░ ░░░▒▒▒▓▓▓▓▓▓▓▓▒░░  ░   ▓▒░░░░▒░       ";
	gotoxy(5, 21); cout << "      ░▒▒░▒░▒ ░    ░░    ░░░░░░░░░░  ░░ ░   ▒░░░▒▒░        ";
	gotoxy(5, 22); cout << "        ▒▒▒▒▒░░ ░░     ░░░░  ░  ░  ░░  ▒░   ░░▒▒░          ";
	gotoxy(5, 23); cout << "          ░▒▒▒▒▒░ ░░ ░▒ ░░░    ░▒░     ▒▓░▒▒▒▒▒            ";
	gotoxy(5, 24); cout << "            ░░▒▒▒▒▒░░▒▒ ░     ░ ▒░▒░   ░▒▒▒▒▒              ";
	gotoxy(5, 25); cout << "               ░░▒▒▒▒▒▒░▒  ▒  ░░  ▒░▒▒▒▒▒▒▒                ";
	gotoxy(5, 26); cout << "                  ░▒▒▓▓▓▒▒░░░ ▒▓░▒▒▓▓▓▒░░                  ";
	gotoxy(5, 27); cout << "                     ░░▒▒▓▓▓▓▒▓▓▓▓▓▒░░                     ";
	gotoxy(5, 28); cout << "                         ░▒▒▒▒▒▒▒▒░                       ";
	Sleep(1000);
	if (rand()%7<3){
	gotoxy(5, 1);  cout << "                ░▒▓██████████▓▓████████▓▓▒░                ";
	gotoxy(5, 2);  cout << "            ░▒▓█████▓▓▓▒▓▓▓█████████████████▓░             ";
	gotoxy(5, 3);  cout << "           ░▓██▓▒░░      ░░▓███████▓▒▒▒▒▒▓▓████▒           ";
	gotoxy(5, 4);  cout << "          ░███▓▒          ░▒██████▓▓▒░░░░░░▒▓████▒         ";
	gotoxy(5, 5);  cout << "         ▒███▒           ░▓████████▓▒░      ░░▒███▒        ";
	gotoxy(5, 6);  cout << "        ▒███░          ░▒▓███▓▓███▓██▒        ░▒▓██▓       ";
	gotoxy(5, 7);  cout << "       ▒▓▓▓░          ▒▓▒░▒░  ░▒▒░ ░▒▒▒         ░▓███░     ";
	gotoxy(5, 8);  cout << "     ░▒▒▓▒        ░░▓██▓▓████▓▓▓▓▒▒▒▓▒▒▓▓░       ░▓▓█▒     ";
	gotoxy(5, 9); cout << "    ░▒▒▓██▒▒▒▓▓▓██████████████████████▓▓▓█▓▒      ░▒▒▒░    ";
	gotoxy(5, 10); cout << "   ▒██▓▓▓▓████▓██▓█████████████████████▓▓████▓▓▒▒▒███▓▓▓░  ";
	gotoxy(5, 11); cout << "   ░░░░░░░░░░░░▒▒░░░░  ░░░░▒▓▓███████████████████▓▓▓▒▓██▓░ ";
	gotoxy(5, 12); cout << "  ░          ░    ░  ░░░  ░░░░░░░░░░░░░░░▒▒▒▒▒░░░░░░ ░░▒▒░ ";
	gotoxy(5, 13); cout << " ░░░  ░░ ░░ ▒▓░ ░▒░░ ░▒  ▒▒▒▒░ ░░░░ ░ ░░      ░░▓▒░░▒░ ░░  ";
	gotoxy(5, 14); cout << " ░▓░ ░▒ ░░  ░░  ░     ░    ░░    ▒▓ ░▒ ░░░  ░░ ░▒░░░▓░▒▒░  ";
	gotoxy(5, 15); cout << " ░▒▒░                            ░░     ░░  ░   ▒░ ░▓░▓▒   ";
	gotoxy(5, 16); cout << "  ░░░░ ░                                         ▒░░░▒▓░   ";
	gotoxy(5, 17); cout << "   ░▒▒░                                          ░█▓▓▒░    ";
	gotoxy(5, 18); cout << "    ▒▓▒▒░                     ░░    ░░░        ░░ ▒▓▒░     ";
	gotoxy(5, 19); cout << "    ░▓▓▓▒░░░                 ░░░░░░░▒░░░       ▒▓░▒▓░      ";
	gotoxy(5, 20); cout << "     ░▓▓▓▒░░▒░░    ░           ░░░░░░░░░░░ ░▒░▒▒▒▒▒░       ";
	gotoxy(5, 21); cout << "      ░▓▓▓▒▒▒░▒ ░   ░ ░           ░░▒▒▒▒░░░░▓░▒▒▓▓░        ";
	gotoxy(5, 22); cout << "       ░▒▓▓▓▓▓░ ░░   ░░░            ░▒░░▒░ ░░▒▒▒▒░         ";
	gotoxy(5, 23); cout << "          ░▒▓▓▒▒▒░▒░░░▓░░░ ░       ░░░░▒▓▒▒▒▓▓▒░           ";
	gotoxy(5, 24); cout << "            ░░▒█▓▓▒▒▒▒▓░░ ░░      ░░░░░░▒▓▓▓▒              ";
	gotoxy(5, 25); cout << "               ░░▓▓▓▒▒▒▒▒░░░  ░░  ░░░▒▓▓▓▓▒░               ";
	gotoxy(5, 26); cout << "                  ░▒████▓▓▒▒░ ▓▓░▒▒▓██▓░░                  ";
	gotoxy(5, 27); cout << "                     ░░▓█████▓███▓▓▓▒░                     ";
	gotoxy(5, 28); cout << "                        ░░▒▓▓▓▓▓▒░░                       ";
	Sleep(100);	
	gotoxy(5, 1);  cout << "                     ░▒▒▒▒▒▒▒▒░░░                          ";
	gotoxy(5, 2);  cout << "              ░░░▓▓▒▒░▒▓▓██████▓▓░    ░░░░░▒▒              ";
	gotoxy(5, 3);  cout << "           ░░▒▒▒▒▒▓▓▓▓▓▓▒▓▓▒▓▓▓▒▓▓▓▓▓▓▓▓▒▒▒▒▓▒░            ";
	gotoxy(5, 4);  cout << "         ░▒▒░        ░▒▒▓▒▓▓▓▒▒▒▒▒▒░░▒▓▒▓██████▓▒          ";
	gotoxy(5, 5);  cout << "       ░▒▒▒░          ▒▒▒▒▒▒▓▒▒▓▓▒▒▒▒░       ░▒███▓░       ";
	gotoxy(5, 6);  cout << "      ░▒▒▒░           ▒▒▒▒▒▓▓▓▓▓▒▒▒░            ▒▓▓▓▒      ";
	gotoxy(5, 7);  cout << "     ▓▓▒▒░            ░▒▒▒▓▓██▓▓▒▒▒              ░▓██▒░    ";
	gotoxy(5, 8);  cout << "    ░▓▒▓▒░            ▒▒▓▓████▓▓▒▒▒               ░▒██▓░   ";
	gotoxy(5, 9);  cout << "    ▒▓▒▒▒░           ░▒▓▓████▓▒▒▒▒▓               ░░░▓▓▒   ";
	gotoxy(5, 10); cout << "   ░▓▓▓░░           ░▒░▓▓█████▓▒▒▒▒               ░░░░▓▒░  ";
	gotoxy(5, 11); cout << "   ░▓▓▓▓▓▒▒░▒░░░░░▒▒▓▓██████▓█▓▓▓▒▒▒▒░░ ░░        ░▒░▒▓▓░  ";
	gotoxy(5, 12); cout << "   ▒▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓████████▓███▓▓▓▒▒▒▓▒▒▓▓▓▓▓▒▒▒▓▓▓▓▓▓▒░  ";
	gotoxy(5, 13); cout << "   ▒▒░▒▒▒▒▒▓▓▓▓██████▓▒▓███████▓▓▒▒▒▒▒▒▓▓▓▓▓▓█▓▓▓▓▓▓▓▓▒▒▒  ";
	gotoxy(5, 14); cout << "    ░░░░░▒▒▓▒░▓██▓▓▓█▓▓▓▓▓▓▓▒▓▒▒▒▒▓▒▒▒▒▓▓██▓▓▓▒▒    ▒▓▒▒▒  ";
	gotoxy(5, 15); cout << "  ░░░░▒░░░░░        ░░▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▒░  ▒▒    ░▒▒▒▒░ ";
	gotoxy(5, 16); cout << "  ░▒▒▒░░░░░  ░▒░▒▓   ▒░░▒▓▒▓▒▓▒▒▒▒▒  ▒▒    ▒  ▒░ ░▒░ ▒▒▒▒░ ";
	gotoxy(5, 17); cout << "  ░░ ░░▒░░▒  ▒░ ▒▒▒▒░    ░▒▒▒▒▒▒░       ▒▒▒▒▒░▒  ░░ ▒░▒▒▒  ";
	gotoxy(5, 18); cout << "  ░░░░░▒▒▒▒  ▒ ░▒░▒▒▒▒▒░   ░▒▒░░    ░░░░▒▒▒░░▒▒       ░▒▒  ";
	gotoxy(5, 19); cout << "  ░░▒▒░░░░▒  ░ ░  ▒░░▒▒▒▒▒░     ░░▒▒▒▒░ ░▒▒░   ░       ░▒  ";
	gotoxy(5, 20); cout << " ░░░▒▒░░░░▒       ▒░▒░▒▒▒▒▒▒▒▒░▒▒▒▒▒▒▒▒░ ░▒▒   ░░      ░▒░ ";
	gotoxy(5, 21); cout << "  ░▒░░░░░▒░▒▒      ░░▒░░▒░▒░░ ▒▒▒▒▒▒░▒░ ▒       ▒       ░▒ ";
	gotoxy(5, 22); cout << "  ░░░▒░░▒▒▒▒▒       ░  ░  ░░░▓▒▒░░░▒  ░     ░   ░▒░      ▒░";
	gotoxy(5, 23); cout << "     ░░░░▒▒▒▒              ░ ▓ ▒ ░          ░░  ░▒░     ░▒ ";
	gotoxy(5, 24); cout << "      ▒░▒▒▒▒▒░ ░░░   ░▒                  ▒   ░   ░░    ░░  ";
	gotoxy(5, 25); cout << "       ░▒░░▒▒▒░░░▒   ░▒▒ ░░ ░            ░          ░     ";
	gotoxy(5, 26); cout << "         ░▒   ░░░░   ░▒▒ ░░░▒        ░           ░░          ";
	gotoxy(5, 27); cout << "           ░░░░░░░    ▒▒░░░▒▒        ░     ░  ░░           ";
	gotoxy(5, 28); cout << "               ▒▒▒▒▒▒░▒▒░░░▒▒░▒░░▒░░░░░░▒▒▒░ ░             ";
	Sleep(100);
	}
	}
}

// ============================================================
//  MENU PRINCIPAL
// ============================================================
void menuPrincipal() {
    int opcion = 0;
    bool salir = false;
	thread animacionMenuThread;
    while (!salir) {
        limpiarPantalla();
        dibujarBorde();
        reproducirMusica("menu.mp3");
		
        color(14); // amarillo brillante
        gotoxy(90, 16);
        cout << "BUCKSHOT ROULETTE";

        color(6);
        gotoxy(80, 18);
        cout << "[¿Pueden tus ideas cambiar la mundo?]";
		
        // Opciones
        color(opcion == 0 ? 14 : 7);
        gotoxy(90, 20);
        cout << (opcion == 0 ? ">> " : "   ") << "JUGAR";

        color(opcion == 1 ? 14 : 7);
        gotoxy(90, 22);
        cout << (opcion == 1 ? ">> " : "   ") << "INSTRUCCIONES";

        color(opcion == 2 ? 14 : 7);
        gotoxy(90, 24);
        cout << (opcion == 2 ? ">> " : "   ") << "SALIR";

        color(8);
        gotoxy(30, 29);
        cout << "Usa ARRIBA/ABAJO para navegar | ENTER para seleccionar";
        
        //Animacion del menu
		activarAnimacionM = true;
		if (!animacionMenuThread.joinable())
            animacionMenuThread = thread(animacionMenu);
            
        int tecla = leerTecla();

        switch (tecla) {
            case TECLA_UP:
                opcion = (opcion - 1 + 3) % 3;
                break;
            case TECLA_DOWN:
                opcion = (opcion + 1) % 3;
                break;
            case TECLA_ENTER:
                if (opcion == 0) {
                    activarAnimacionM=false;
                    if (animacionMenuThread.joinable())
                        animacionMenuThread.join(); // Esperamos a que el hilo muera
					salir = true; // iniciar juego
                                       
                    detenerMusica();
                } else if (opcion == 1) {
                	activarAnimacionM=false;
                    if (animacionMenuThread.joinable())
                        animacionMenuThread.join(); // Esperamos a que el hilo muera
                    // Instrucciones
                    limpiarPantalla();
                    dibujarBorde();
                    color(11);
                    gotoxy(45, 2);
                    cout << "=== INSTRUCCIONES ===";
                    color(7);
                    gotoxy(10, 5);
                    cout << "OBJETIVO: Sobrevivir 10 rondas de duelo contra el oponente.";
                    gotoxy(10, 7);
                    cout << "MECÁNICA:";
                    gotoxy(12, 8);
                    cout << "- Hay balas REALES (R, en rojo) y de FOGUEO (A, en azul).";
                    gotoxy(12, 9);
                    cout << "- En tu turno: presiona 1 (dispararte) o 2 (disparar al oponente).";
                    gotoxy(12, 10);
                    cout << "- Si la bala es real y te disparas -> pierdes 1 vida.";
                    gotoxy(12, 11);
                    cout << "- Si la bala es real y disparas al oponente -> el pierde 1 vida.";
                    gotoxy(12, 12);
                    cout << "- Si la bala es fogueo y te disparas -> turno extra (sin dano).";
                    gotoxy(10, 14);
                    cout << "OBJETOS DE LA MESA (se restauran cada ronda):";
                    gotoxy(12, 15);
                    cout << "- LUPA: Revela el color de las balas del cargador.";
                    gotoxy(12, 16);
                    cout << "- SIERRA: El proximo disparo hace 2 danos.";
                    gotoxy(12, 17);
                    cout << "- ESPOSAS: El oponente pierde su siguiente turno.";
                    gotoxy(12, 18);
                    cout << "- HAMBURGESA: Restaura hasta 2 vidas (maximo 5).";
                    gotoxy(10, 20);
                    cout << "CONTROLES:";
                    gotoxy(12, 21);
                    cout << "- Flechas: navegar y cambiar perspectiva.";
                    gotoxy(12, 22);
                    cout << "- 1/2: disparar.";
                    gotoxy(12, 23);
                    cout << "- ENTER: seleccionar / usar objeto.";
                    gotoxy(10, 25);
                    cout << "RONDAS: El oponente gana +1 vida por ronda. En ronda 10 tiene 14 vidas.";
                    esperarContinuar();
                } else if (opcion == 2) {
                	activarAnimacionM=false;
                    if (animacionMenuThread.joinable())
                        animacionMenuThread.join(); // Esperamos a que el hilo muera
                    salir = true;
                    limpiarPantalla();
                    color(7);
                    gotoxy(40, 18);
                    cout << "Hasta nunca...";
                    Sleep(1500);
                    exit(0);
                }
                break;
        }
    }
}

// ============================================================
//  MAIN
// ============================================================
int main() {
	
    srand(time(NULL));
    configurarVentana();

    // Inicializar jugador con nombre por defecto (se cambia en escenario 3)
    jugador.nombre = "Jugador";
    jugador.vidas = 5;
    jugador.vidasMax = 5;
    oponente.vidas = 5;
    oponente.vidasMax = 5;

    // Inicializar opciones
    opciones.lupa       = true;
    opciones.sierra     = true;
    opciones.esposas    = true;
    opciones.hamburguesa = true;
    //Funcion anterior al menu
    bool contrasena=clave();
    if (contrasena==true)
    {
    Bienvenida();	
	bienvenida();
	
    // Musica del menu (opcional - comentar si no tienes el archivo)
    // reproducirMusica("musica_del_bano.mp3");
    menuPrincipal();

    // Secuencia de escenarios
    escenario1();   // El bano de la discoteca
    escenario2();   // Pasadizo elevado
    escenario3();   // El duelo

    limpiarPantalla();
    color(7);
    gotoxy(40, 18);
    cout << "El Dealer se rie de ti.";
    reproducirEfecto("risa.mp3");
    Sleep(2000);
    detenerEfecto();
    return 0;
	}
    else
    {clave_incorrecta();
	}
	return 0;
}