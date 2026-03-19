#include <iostream>
#include <string>
using namespace std;

struct Parcial {
    int oficial = -1;
    int rec1 = -1;
    int rec2 = -1;
};

int pedirNota(const string& mensaje) {
    int nota;
    while (true) {
        cout << mensaje;
        cin >> nota;
        if (!cin.fail() && nota > 0 && nota <= 10) {
            return nota;
        }
        cin.clear();
        cin.ignore(10000, '\n');
        cout << "Nota invalida. Ingresa un valor entre 1 y 10.\n";
    }
}

bool pedirSiNo(const string& mensaje) {
    string r;
    while (true) {
        cout << mensaje;
        cin >> r;
        if (r == "s" || r == "S" || r == "si" || r == "SI") return true;
        if (r == "n" || r == "N" || r == "no" || r == "NO") return false;
        cout << "Respuesta invalida. Escribi s/si o n/no.\n";
    }
}

int mejor(const Parcial& p) {
    int m = p.oficial;
    if (p.rec1 > m) m = p.rec1;
    if (p.rec2 > m) m = p.rec2;
    return m;
}

bool promocionaParcial(const Parcial& p, int notaPromocion) {
    return p.oficial >= notaPromocion || p.rec1 >= notaPromocion;
}

void cargarParcial(Parcial& p, const string& nombre, int notaFirma) {
    p.oficial = pedirNota(nombre + " oficial: ");
    if (p.oficial < notaFirma) {
        p.rec1 = pedirNota("Primer recuperatorio del " + nombre + ": ");
        if (p.rec1 < notaFirma) {
            p.rec2 = pedirNota("Segundo recuperatorio del " + nombre + ": ");
        }
    }
}

void intentarRecuperarParaPromocionar(Parcial& objetivo, const string& nombreObjetivo) {
    if (objetivo.rec1 == -1) {
        objetivo.rec1 = pedirNota("Nota del recuperatorio para promocionar del " + nombreObjetivo + ": ");
    } else if (objetivo.rec2 == -1) {
        objetivo.rec2 = pedirNota("Nota del segundo recuperatorio para promocionar del " + nombreObjetivo + ": ");
    } else {
        cout << "No tenes recuperatorios disponibles del " << nombreObjetivo << " para intentar promocionar.\n";
    }
}

void imprimirDetalle(const Parcial& p, const string& etiqueta, int notaFirma) {
    cout << etiqueta << ": ";
    if (p.rec1 == -1) {
        cout << "aprobado en oficial con " << p.oficial << ".\n";
    } else if (p.rec1 >= notaFirma) {
        cout << "oficial " << p.oficial << ", recuperado en 1er recuperatorio con " << p.rec1 << ".\n";
    } else if (p.rec2 >= notaFirma) {
        cout << "oficial " << p.oficial << ", 1er recuperatorio " << p.rec1
             << ", recuperado en 2do recuperatorio con " << p.rec2 << ".\n";
    } else {
        cout << "oficial " << p.oficial << ", 1er recuperatorio " << p.rec1
             << ", 2do recuperatorio " << p.rec2 << ". No se alcanzo la nota minima.\n";
    }
}

int main() {
    cout << "\nCalculadora de promedios UTN\n-----------------------------------\n";

    const int notaFirma = 6;
    bool calcularOtro = false;

    do {
        int notaPromocion = pedirNota("Tu profesor promociona con 7 o con 8: ");
        while (notaPromocion != 7 && notaPromocion != 8) {
            cout << "Solo podes ingresar 7 u 8.\n";
            notaPromocion = pedirNota("Volve a ingresar si promociona con 7 o con 8: ");
        }

        Parcial p1, p2;

        cout << "\nCarga de notas (1 a 10).\n";
        cargarParcial(p1, "1er parcial", notaFirma);
        cout << "\n";
        cargarParcial(p2, "2do parcial", notaFirma);

        bool p1Prom = promocionaParcial(p1, notaPromocion);
        bool p2Prom = promocionaParcial(p2, notaPromocion);
        bool p1AprobSinProm = mejor(p1) >= notaFirma && !p1Prom;
        bool p2AprobSinProm = mejor(p2) >= notaFirma && !p2Prom;

        if (p1Prom && p2AprobSinProm && pedirSiNo(
            "\nTenes el 1er parcial en condicion de promocion y el 2do solo aprobado. "
            "Queres recuperar el 2do para promocionar? (s/n): ")) {
            intentarRecuperarParaPromocionar(p2, "2do parcial");
        }

        p1Prom = promocionaParcial(p1, notaPromocion);
        p2Prom = promocionaParcial(p2, notaPromocion);
        p1AprobSinProm = mejor(p1) >= notaFirma && !p1Prom;

        if (p2Prom && p1AprobSinProm && pedirSiNo(
            "\nTenes el 2do parcial en condicion de promocion y el 1ro solo aprobado. "
            "Queres recuperar el 1ro para promocionar? (s/n): ")) {
            intentarRecuperarParaPromocionar(p1, "1er parcial");
        }

        bool promociona = promocionaParcial(p1, notaPromocion) && promocionaParcial(p2, notaPromocion);
        bool firma = mejor(p1) >= notaFirma && mejor(p2) >= notaFirma;

        cout << "\n-----------------------------------\nResultado\n-----------------------------------\n";
        cout << "Condicion de promocion usada: " << notaPromocion << "\n";
        cout << "Condicion minima para firmar: " << notaFirma << "\n\n";

        imprimirDetalle(p1, "1er parcial", notaFirma);
        imprimirDetalle(p2, "2do parcial", notaFirma);
        cout << "\n";

        if (promociona) {
            cout << "Estado final: PROMOCIONAS la materia.\n";
        } else if (firma) {
            cout << "Estado final: FIRMAS la materia (regular).\n";
            cout << "No promocionas porque en al menos un parcial no alcanzaste "
                 << notaPromocion << " en oficial o 1er recuperatorio.\n";
        } else {
            cout << "Estado final: NO FIRMAS (quedaste libre).\n";
            cout << "Necesitas al menos " << notaFirma << " en cada parcial contando recuperatorios.\n";
        }

        cout << "\n";
        calcularOtro = pedirSiNo("Queres calcular otro promedio? (s/n): ");
        cout << "\n";
    } while (calcularOtro);

    return 0;
}