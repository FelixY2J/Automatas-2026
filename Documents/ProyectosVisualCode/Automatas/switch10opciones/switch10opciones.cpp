#include <iostream>
#include <string>

using namespace std;

// Declaración de la función (prototipo)
bool automata(string cadena, int estado, int index);

int main() {
    string cadena = "10101";
    int estado = 0;
    int index = 0;

    // En C++, los booleanos se imprimen como 1 (true) o 0 (false)
    // Usamos boolalpha para que imprima "true" o "false"
    cout << "La cadena es: " << boolalpha << automata(cadena, estado, index) << endl;

    return 0;
}

bool automata(string cadena, int estado, int index) {
    // Caso base: se alcanzó el fin de la cadena
    if (index == cadena.length()) {
        return (estado == 5 || estado == 10);
    }

    switch (estado) {
        case 0:
            estado = (cadena[index] == '1') ? 1 : 6;
            break;
        case 1:
            estado = (cadena[index] == '0') ? 2 : 3;
            break;
        case 2:
            estado = (cadena[index] == '0') ? 4 : 3;
            break;
        case 3:
            estado = (cadena[index] == '0') ? 2 : 5;
            break;
        case 4:
            estado = (cadena[index] == '1') ? 5 : 4;
            break;
        case 5:
            estado = (cadena[index] == '0') ? 4 : 5;
            break;
        case 6:
            estado = (cadena[index] == '1') ? 7 : 9;
            break;
        case 7:
            estado = (cadena[index] == '1') ? 8 : 9;
            break;
        case 8:
            estado = (cadena[index] == '0') ? 10 : 8;
            break;
        case 9:
            estado = (cadena[index] == '1') ? 7 : 10;
            break;
        case 10:
            estado = (cadena[index] == '1') ? 8 : 10;
            break;
        default:
            return false;
    }

    index++;
    return automata(cadena, estado, index);
}