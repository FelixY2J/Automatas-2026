#include <iostream>
#include <string>

using namespace std;

bool esLetra(char c) {
    return (c >= 'a' && c <= 'z') || (c >= 'A' && c <= 'Z');
}

bool esBinario(char c) {
    return c == '0' || c == '1';
}

bool esSimboloValido(char c) {
    return esLetra(c) || esBinario(c);
}

// Retorna "letras", "binario", "mixta", "invalida" o "larga"
string detectarTipo(const string& w) {
    if (w.size() > 10) return "larga";

    bool tieneBin   = false;
    bool tieneLetra = false;

    for (char c : w) {
        if (!esSimboloValido(c)) return "invalida";
        if (esBinario(c)) tieneBin   = true;
        if (esLetra(c))   tieneLetra = true;
    }

    if (tieneLetra && tieneBin) return "mixta";
    if (tieneLetra)             return "letras";
    return "binario";
}

// Automata 1: cadena no vacía sobre sigma (letras + {0,1})
bool automata1(const string& w, int estado, int idx) {
    if (idx == (int)w.size()) return estado == 1;
    char c = w[idx];
    switch (estado) {
        case 0: estado = esSimboloValido(c) ? 1 : 2; break;
        case 1: estado = esSimboloValido(c) ? 1 : 2; break;
        default: return false;
    }
    return automata1(w, estado, idx + 1);
}

// Automata 2: |w|=6, w[4]==w[0] y w[5]==w[1]
bool automata2(const string& w, int estado, int idx, char c0, char c1) {
    if (idx == (int)w.size()) return estado == 6;
    char c = w[idx];
    if (!esSimboloValido(c)) return false;
    switch (estado) {
        case 0: c0 = c; estado = 1; break;
        case 1: c1 = c; estado = 2; break;
        case 2: estado = 3; break;
        case 3: estado = 4; break;
        case 4: estado = (c == c0) ? 5 : 7; break;
        case 5: estado = (c == c1) ? 6 : 7; break;
        default: return false;
    }
    return automata2(w, estado, idx + 1, c0, c1);
}

bool automata2_run(const string& w) {
    if (w.size() != 6) return false;
    return automata2(w, 0, 0, 0, 0);
}

// Automata 3: letras sin caracteres consecutivos iguales
bool automata3(const string& w, int estado, int idx, char previo) {
    if (idx == (int)w.size()) return estado == 1 || estado == 2;
    char c = w[idx];
    if (!esSimboloValido(c)) return false;
    switch (estado) {
        case 0: previo = c; estado = 1; break;
        case 1:
        case 2:
            if (c == previo) estado = 3;
            else { previo = c; estado = 2; }
            break;
        default: return false;
    }
    return automata3(w, estado, idx + 1, previo);
}

bool automata3_run(const string& w) {
    if (w.empty()) return false;
    return automata3(w, 0, 0, 0);
}

// Automata 4: |w|=10, binario par (último bit == 0)
bool automata4(const string& w, int estado, int idx) {
    if (idx == (int)w.size()) return estado == 10;
    char c = w[idx];
    if (!esBinario(c)) return false;
    if      (estado < 9)  estado++;
    else if (estado == 9) estado = (c == '0') ? 10 : 11;
    else                  return false;
    return automata4(w, estado, idx + 1);
}

bool automata4_run(const string& w) {
    if (w.size() != 10) return false;
    return automata4(w, 0, 0);
}

// Automata 5: |w|=10, binario impar (último bit == 1)
bool automata5(const string& w, int estado, int idx) {
    if (idx == (int)w.size()) return estado == 10;
    char c = w[idx];
    if (!esBinario(c)) return false;
    if      (estado < 9)  estado++;
    else if (estado == 9) estado = (c == '1') ? 10 : 11;
    else                  return false;
    return automata5(w, estado, idx + 1);
}

bool automata5_run(const string& w) {
    if (w.size() != 10) return false;
    return automata5(w, 0, 0);
}

// Automata 6: palíndromo sobre letras
bool esPalindromo(const string& w, int left, int right) {
    if (left >= right) return true;
    if (!esLetra(w[left]) || !esLetra(w[right])) return false;
    if (w[left] != w[right]) return false;
    return esPalindromo(w, left + 1, right - 1);
}

bool automata6_run(const string& w) {
    if (w.empty()) return true;
    for (char c : w) if (!esLetra(c)) return false;
    return esPalindromo(w, 0, (int)w.size() - 1);
}

void evaluar(const string& w) {
    string tipo = detectarTipo(w);

    cout << "\nCadena: \"" << w << "\"  longitud: " << w.size() << "\n";

    if (tipo == "larga") {
        cout << "Error: supera los 10 caracteres permitidos.\n";
        return;
    }
    if (tipo == "invalida") {
        cout << "Error: contiene caracteres fuera de sigma (letras a-z/A-Z y digitos 0,1).\n";
        return;
    }

    if (tipo == "letras")       cout << "Tipo: letras\n";
    else if (tipo == "binario") cout << "Tipo: binario\n";
    else                        cout << "Tipo: mixta (letras + binario)\n";

    if (tipo == "letras" || tipo == "mixta") {
        cout << "Automata 1 (cadena no vacia sobre sigma):      " << (automata1(w, 0, 0)  ? "CIERTO" : "FALSO") << "\n";
        cout << "Automata 2 (|w|=6, w[4]=w[0] y w[5]=w[1]):    " << (automata2_run(w)    ? "CIERTO" : "FALSO") << "\n";
        cout << "Automata 6 (palindromo):                       " << (automata6_run(w)    ? "CIERTO" : "FALSO") << "\n";
    }

    if (tipo == "binario" || tipo == "mixta") {
        cout << "Automata 3 (sin chars consecutivos iguales):   " << (automata3_run(w)    ? "CIERTO" : "FALSO") << "\n";
        cout << "Automata 4 (|w|=10, numero binario par):       " << (automata4_run(w)    ? "CIERTO" : "FALSO") << "\n";
        cout << "Automata 5 (|w|=10, numero binario impar):     " << (automata5_run(w)    ? "CIERTO" : "FALSO") << "\n";
    }
}

int main() {
    cout << "Evaluador de automatas\n";
    cout << "Sigma: letras (a-z, A-Z) + binario (0, 1). Maximo 10 caracteres.\n";
    cout << "Escribe \"salir\" para terminar.\n";

    string cadena;
    while (true) {
        cout << "\nCadena: ";
        cin >> cadena;
        if (cadena == "salir") break;
        evaluar(cadena);
    }

    cout << "Hasta luego.\n";
    return 0;
}