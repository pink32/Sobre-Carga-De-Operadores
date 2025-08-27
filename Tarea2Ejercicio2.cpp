#include <iostream>
#include <string>
using namespace std;

class Materia {
private: // ******** ATRIBUTOS ********
    int Clave;
    string Nombre;
    int Creditos;
    string Maestro;

public: // ******** MÉTODOS ********
    Materia() {} // constructor vacío

    Materia(int clave, string nombre, int creditos, string maestro)
    : Clave(clave), Nombre(nombre), Creditos(creditos), Maestro(maestro) {}

    void Imprime() {
        cout << "Clave: " << Clave << endl;
        cout << "Nombre: " << Nombre << endl;
        cout << "Creditos: " << Creditos << endl;
        cout << "Maestro: " << Maestro << endl;
    }

    void CambiaClave(int nuevaClave) { Clave = nuevaClave; }
    void CambiaMaestro(string nuevoM) { Maestro = nuevoM; }

    int GetClave() { return Clave; }
    string GetNombre() { return Nombre; }

    // ******** SOBRECARGA DE OPERADORES ********
    bool operator==(Materia &m) { return Clave == m.Clave; }
    bool operator!=(Materia &m) { return Clave != m.Clave; }
    bool operator<(Materia &m) { return Creditos < m.Creditos; }
    bool operator>(Materia &m) { return Creditos > m.Creditos; }

    // Une dos materias junta nombres y suma créditos
    Materia operator+(Materia &m) {
        return Materia(
            Clave + m.Clave,
            Nombre + " & " + m.Nombre,
            Creditos + m.Creditos,
            Maestro
        );
    }

    // Entrada de datos
    friend istream & operator>>(istream &i, Materia &m) {
        cout << "Clave: "; i >> m.Clave;
        cin.ignore();
        cout << "Nombre: "; getline(i, m.Nombre);
        cout << "Creditos: "; i >> m.Creditos;
        cin.ignore();
        cout << "Maestro: "; getline(i, m.Maestro);
        return i;
    }

    // Salida de datos
    friend ostream & operator<<(ostream &o, Materia &m) {
        o << "Clave: " << m.Clave << endl;
        o << "Nombre: " << m.Nombre << endl;
        o << "Creditos: " << m.Creditos << endl;
        o << "Maestro: " << m.Maestro << endl;
        return o;
    }
};

// *************** PROGRAMA PRINCIPAL ****************
int main() {
    Materia Programacion(101, "Programacion", 8, "Ing. Lopez");
    Materia BasesDatos(202, "Bases de Datos", 6, "Mtro. Perez");

    int opcion;
    do {
        cout << "\n--- MENU ---\n";
        cout << "1. Cambiar clave de Programacion\n";
        cout << "2. Cambiar maestro de Bases de Datos\n";
        cout << "3. Imprimir datos de Bases de Datos\n";
        cout << "4. Salir\n";
        cout << "Elige una opcion: ";
        cin >> opcion;

        switch(opcion) {
            case 1:
                {
                    int nuevaClave;
                    cout << "Nueva clave para Programacion: ";
                    cin >> nuevaClave;
                    Programacion.CambiaClave(nuevaClave);
                }
                break;

            case 2:
                {
                    string nuevoM;
                    cin.ignore();
                    cout << "Nuevo maestro para Bases de Datos: ";
                    getline(cin, nuevoM);
                    BasesDatos.CambiaMaestro(nuevoM);
                }
                break;

            case 3:
                cout << "Datos de Bases de Datos: " << endl;
                cout << BasesDatos;
                break;
        }

    } while(opcion != 4);

    return 0;
}
