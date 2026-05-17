#include <iostream>
#include <string>
#include <stdexcept>
#include <cctype>

using namespace std;

// Clase Alumno con los atributos requeridos
class Alumno {
public:
    string nombres;
    string apellidos;
    string carnet;
    string email;
    string telefono;
    float notas[5];
};

// Clase Nodo (Auto referenciada para la lista enlazada)
class Nodo {
public:
    Alumno alumno;    // El objeto Alumno
    Nodo* siguiente;  // Puntero al siguiente nodo

    // Constructor para inicializar el puntero
    Nodo() {
        siguiente = nullptr;
    }
};

int main() {
    Nodo* cabeza = nullptr; // Puntero al inicio de la lista
    Nodo* ultimo = nullptr; // Puntero para mantener el final de la lista e insertar rápidamente

    char continuar = 's';

    // 4. Agregar alumnos dinámicamente
    while (continuar == 's' || continuar == 'S') {
        Nodo* nuevoNodo = new Nodo(); // Uso de memoria dinámica (new)

        cout << "\n--- Ingreso de datos del Alumno ---" << endl;
        cout << "Nombres: ";
        getline(cin >> ws, nuevoNodo->alumno.nombres); // ws limpia el buffer para leer con espacios
        cout << "Apellidos: ";
        getline(cin, nuevoNodo->alumno.apellidos);
        cout << "Carnet: ";
        getline(cin, nuevoNodo->alumno.carnet);
        cout << "Email: ";
        getline(cin, nuevoNodo->alumno.email);
        bool telefonoValido = false;
        while (!telefonoValido) {
            cout << "Telefono (solo numeros): ";
            getline(cin, nuevoNodo->alumno.telefono);
            
            telefonoValido = true; // Asumimos que es válido hasta encontrar un error
            
            if (nuevoNodo->alumno.telefono.empty()) {
                telefonoValido = false;
            } else {
                // Revisamos caracter por caracter que todos sean números
                for (char c : nuevoNodo->alumno.telefono) {
                    if (!isdigit(c)) {
                        telefonoValido = false;
                        break;
                    }
                }
            }
            
            if (!telefonoValido) {
                cout << "Error: El telefono solo debe contener numeros y no puede estar vacio. Intente nuevamente." << endl;
            }
        }

        cout << "\n--- Ingreso de notas (0 a 10 puntos) ---" << endl;
        for (int i = 0; i < 5; i++) {
            float nota;
            bool notaValida = false;
            
            // 2. Validar notas con try-catch
            while (!notaValida) {
                cout << "Nota " << (i + 1) << ": ";
                string entrada;
                cin >> entrada;
                
                try {
                    nota = stof(entrada); // Intenta convertir string a float
                    
                    if (nota >= 0 && nota <= 10) {
                        nuevoNodo->alumno.notas[i] = nota;
                        notaValida = true;
                    } else {
                        cout << "Error: La nota debe estar entre 0 y 10. Intente nuevamente." << endl;
                    }
                } catch (const invalid_argument& e) {
                    cout << "Error: Tipo de dato incorrecto (se esperaba un numero). Intente nuevamente." << endl;
                } catch (const out_of_range& e) {
                    cout << "Error: El numero ingresado esta fuera de rango. Intente nuevamente." << endl;
                }
            }
        }

        // 3. Crear la lista enlazada e insertar
        if (cabeza == nullptr) {
            cabeza = nuevoNodo; // Si la lista está vacía, es el primer elemento
            ultimo = nuevoNodo;
        } else {
            ultimo->siguiente = nuevoNodo; // Enlazamos al final de la lista
            ultimo = nuevoNodo; // Actualizamos el último nodo
        }

        // Preguntar si desea continuar
        cout << "\n¿Desea agregar otro alumno? (s/n): ";
        cin >> continuar;
    }

    // 5. Mostrar información
    cout << "\n\n=======================================" << endl;
    cout << "          REGISTRO DE ALUMNOS          " << endl;
    cout << "=======================================" << endl;

    Nodo* actual = cabeza;
    // Recorridos con while
    while (actual != nullptr) {
        cout << "Nombres: " << actual->alumno.nombres << endl;
        cout << "Apellidos: " << actual->alumno.apellidos << endl;
        cout << "Carnet: " << actual->alumno.carnet << endl;
        cout << "Email: " << actual->alumno.email << endl;
        cout << "Telefono: " << actual->alumno.telefono << endl;

        float sumaNotas = 0;
        cout << "Notas: ";
        for (int i = 0; i < 5; i++) {
            cout << actual->alumno.notas[i] << (i < 4 ? ", " : "");
            sumaNotas += actual->alumno.notas[i];
        }
        cout << endl;

        float promedio = sumaNotas / 5.0;
        cout << "Promedio: " << promedio << endl;
        cout << "---------------------------------------" << endl;

        actual = actual->siguiente;
    }

    // Liberar memoria (delete)
    actual = cabeza;
    while (actual != nullptr) {
        Nodo* aBorrar = actual;
        actual = actual->siguiente;
        delete aBorrar;
    }

    return 0;
}