#include <iostream>
#include <string>
using namespace std;

class Empleado {
private: // ******** ATRIBUTOS ********
    int ClaveEmpleado;
    string Nombre;
    string Domicilio;
    float Sueldo;
    string ReportaA;

public: // ******** MÉTODOS ********
    Empleado() {} // constructor vacío

    Empleado(int clave, string nom, string dom, float sueldo, string reporta)
    : ClaveEmpleado(clave), Nombre(nom), Domicilio(dom), Sueldo(sueldo), ReportaA(reporta) {}

    void Imprime() {
        cout << "Clave Empleado: " << ClaveEmpleado << endl;
        cout << "Nombre: " << Nombre << endl;
        cout << "Domicilio: " << Domicilio << endl;
        cout << "Sueldo: " << Sueldo << endl;
        cout << "Reporta A: " << ReportaA << endl;
    }

    void CambiaDomic(string dom) { Domicilio = dom; }
    void CambiaReportaA(string rep) { ReportaA = rep; }
    void ActualSueldo(float porc) { Sueldo += Sueldo * (porc / 100.0); }

    int GetClave() { return ClaveEmpleado; }

    // ******** SOBRECARGA DE OPERADORES ********
    bool operator==(Empleado &e) { return ClaveEmpleado == e.ClaveEmpleado; }
    bool operator!=(Empleado &e) { return ClaveEmpleado != e.ClaveEmpleado; }
    bool operator<(Empleado &e) { return Sueldo < e.Sueldo; }
    bool operator>(Empleado &e) { return Sueldo > e.Sueldo; }

    // Une dos empleados (ejemplo: concatena nombres y suma sueldo)
    Empleado operator+(Empleado &e) {
        return Empleado(
            ClaveEmpleado + e.ClaveEmpleado,
            Nombre + " & " + e.Nombre,
            Domicilio,
            Sueldo + e.Sueldo,
            ReportaA
        );
    }

    // Entrada de datos
    friend istream & operator>>(istream &i, Empleado &e) {
        cout << "Clave: "; i >> e.ClaveEmpleado;
        cin.ignore();
        cout << "Nombre: "; getline(i, e.Nombre);
        cout << "Domicilio: "; getline(i, e.Domicilio);
        cout << "Sueldo: "; i >> e.Sueldo;
        cin.ignore();
        cout << "Reporta A: "; getline(i, e.ReportaA);
        return i;
    }

    // Salida de datos
    friend ostream & operator<<(ostream &o, Empleado &e) {
        o << "Clave: " << e.ClaveEmpleado << endl;
        o << "Nombre: " << e.Nombre << endl;
        o << "Domicilio: " << e.Domicilio << endl;
        o << "Sueldo: " << e.Sueldo << endl;
        o << "Reporta A: " << e.ReportaA << endl;
        return o;
    }
};

// *************** PROGRAMA PRINCIPAL ****************
int main() {
    Empleado JefePlanta(1, "Carlos", "Calle 123", 15000, "Director General");
    Empleado JefePersonal(2, "Ana", "Av. Reforma", 12000, "Director General");

    int opcion;
    do {
        cout << "\n--- MENU ---\n";
        cout << "1. Cambiar domicilio\n";
        cout << "2. Actualizar sueldo\n";
        cout << "3. Imprimir datos\n";
        cout << "4. Cambiar jefe a quien reporta\n";
        cout << "5. Salir\n";
        cout << "Elige una opcion: ";
        cin >> opcion;

        int clave;
        switch(opcion) {
            case 1:
                cout << "Clave del empleado: "; cin >> clave;
                {
                    string nuevoDom;
                    cin.ignore();
                    cout << "Nuevo domicilio: "; getline(cin, nuevoDom);
                    if(clave == JefePlanta.GetClave()) JefePlanta.CambiaDomic(nuevoDom);
                    else if(clave == JefePersonal.GetClave()) JefePersonal.CambiaDomic(nuevoDom);
                }
                break;

            case 2:
                cout << "Clave del empleado: "; cin >> clave;
                {
                    float porc;
                    cout << "Porcentaje de incremento: "; cin >> porc;
                    if(clave == JefePlanta.GetClave()) JefePlanta.ActualSueldo(porc);
                    else if(clave == JefePersonal.GetClave()) JefePersonal.ActualSueldo(porc);
                }
                break;

            case 3:
                cout << "Clave del empleado: "; cin >> clave;
                if(clave == JefePlanta.GetClave()) cout << JefePlanta;
                else if(clave == JefePersonal.GetClave()) cout << JefePersonal;
                break;

            case 4:
                cout << "Clave del empleado: "; cin >> clave;
                {
                    string nuevoJefe;
                    cin.ignore();
                    cout << "Nuevo jefe: "; getline(cin, nuevoJefe);
                    if(clave == JefePlanta.GetClave()) JefePlanta.CambiaReportaA(nuevoJefe);
                    else if(clave == JefePersonal.GetClave()) JefePersonal.CambiaReportaA(nuevoJefe);
                }
                break;
        }

    } while(opcion != 5);

    return 0;
}
