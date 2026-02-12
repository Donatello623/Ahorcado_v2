#include <iostream>
#include <locale>
#include <cwctype>

using namespace std;

wchar_t aMayuscula(wchar_t c) {
    return towupper(c);
}

wchar_t vocalSinTilde(wchar_t c) {
    if (c == L'Á') return L'A';
    if (c == L'É') return L'E';
    if (c == L'Í') return L'I';
    if (c == L'Ó') return L'O';
    if (c == L'Ú') return L'U';
    if (c == L'Ü') return L'U';
    return c;
}

void mostrarEstado(const wstring& adivinar, int intentos, int fallo) {
    wcout << L"\nPalabra: " << adivinar << endl;
    wcout << L"Intentos fallidos: " << fallo << L"/" << intentos << endl;
}

int main() {

    setlocale(LC_CTYPE, "");

    wstring palabra;
    wstring adivinar;
    wchar_t letra;

    wcout << L"Ingrese la palabra: ";
    wcin >> palabra;

    // pasar palabra a mayúsculas
    for (auto &c : palabra)
        c = vocalSinTilde(aMayuscula(c));

    int l = palabra.length();
    adivinar.assign(l, L'_');

    int fallos = 0;
    int maxFallos = 6;

    while (fallos < maxFallos && palabra != adivinar) {

        mostrarEstado(adivinar, maxFallos, fallos);

        wcout << L"Ingrese letra: ";
        wcin >> letra;

        letra = vocalSinTilde(aMayuscula(letra));

        bool acierto = false;

        for (int i = 0; i < l; i++) {
            if (palabra[i] == letra) {
                adivinar[i] = letra;
                acierto = true;
            }
        }

        if (!acierto)
            fallos++;
    }

    if (palabra == adivinar)
        wcout << L"\nGANASTE\n";
    else
        wcout << L"\nPERDISTE\nLa palabra era: " << palabra << endl;

    return 0;
}
