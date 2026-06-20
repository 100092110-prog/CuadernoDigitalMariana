#include <iostream>
#include <string>
#include <list>
#include <stack>
#include <queue>

using namespace std;

struct Tarea {
    string nombre;
    string prioridad;
    string fecha;
};

list<Tarea> tareas;
stack<Tarea> eliminadas;
queue<Tarea> colaLlegada;

void registrarTarea() {
    Tarea t;

    cin.ignore();

    cout << "\nNombre de la tarea: ";
    getline(cin, t.nombre);

    cout << "Prioridad (Alta, Media, Baja): ";
    getline(cin, t.prioridad);

    cout << "Fecha limite: ";
    getline(cin, t.fecha);

    tareas.push_back(t);
    colaLlegada.push(t);

    cout << "\nTarea registrada correctamente.\n";
}

void mostrarTareas() {

    if (tareas.empty()) {
        cout << "\nNo hay tareas registradas.\n";
        return;
    }

    cout << "\nLISTA DE TAREAS\n";

    for (auto t : tareas) {
        cout << "\nNombre: " << t.nombre;
        cout << "\nPrioridad: " << t.prioridad;
        cout << "\nFecha: " << t.fecha;
        cout << "\n----------------------";
    }
}

void buscarTarea() {

    string nombre;

    cin.ignore();

    cout << "\nNombre a buscar: ";
    getline(cin, nombre);

    bool encontrada = false;

    for (auto t : tareas) {
        if (t.nombre == nombre) {

            cout << "\nTarea encontrada:";
            cout << "\nPrioridad: " << t.prioridad;
            cout << "\nFecha: " << t.fecha;

            encontrada = true;
            break;
        }
    }

    if (!encontrada)
        cout << "\nNo encontrada.\n";
}

void eliminarTarea() {

    string nombre;

    cin.ignore();

    cout << "\nNombre de la tarea a eliminar: ";
    getline(cin, nombre);

    for (auto it = tareas.begin(); it != tareas.end(); it++) {

        if (it->nombre == nombre) {

            eliminadas.push(*it);

            tareas.erase(it);

            cout << "\nTarea eliminada.\n";
            return;
        }
    }

    cout << "\nNo encontrada.\n";
}

void deshacerEliminacion() {

    if (eliminadas.empty()) {
        cout << "\nNo hay tareas para recuperar.\n";
        return;
    }

    tareas.push_back(eliminadas.top());

    eliminadas.pop();

    cout << "\nEliminacion deshecha.\n";
}

void mostrarCola() {

    queue<Tarea> aux = colaLlegada;

    cout << "\nORDEN DE LLEGADA\n";

    while (!aux.empty()) {

        cout << aux.front().nombre << endl;

        aux.pop();
    }
}

void ordenarPrioridad() {

    tareas.sort([](Tarea a, Tarea b) {

        int pa, pb;

        if (a.prioridad == "Alta")
            pa = 1;
        else if (a.prioridad == "Media")
            pa = 2;
        else
            pa = 3;

        if (b.prioridad == "Alta")
            pb = 1;
        else if (b.prioridad == "Media")
            pb = 2;
        else
            pb = 3;

        return pa < pb;
        });

    cout << "\nTareas ordenadas por prioridad.\n";
}

int main() {

    int opcion;

    do {

        cout << "\n===== CUADERNO DIGITAL DE MARIANA =====\n";
        cout << "1. Registrar tarea\n";
        cout << "2. Mostrar tareas\n";
        cout << "3. Buscar tarea\n";
        cout << "4. Eliminar tarea\n";
        cout << "5. Deshacer eliminacion\n";
        cout << "6. Mostrar cola de llegada\n";
        cout << "7. Ordenar por prioridad\n";
        cout << "0. Salir\n";

        cout << "\nSeleccione: ";
        cin >> opcion;

        switch (opcion) {

        case 1:
            registrarTarea();
            break;

        case 2:
            mostrarTareas();
            break;

        case 3:
            buscarTarea();
            break;

        case 4:
            eliminarTarea();
            break;

        case 5:
            deshacerEliminacion();
            break;

        case 6:
            mostrarCola();
            break;

        case 7:
            ordenarPrioridad();
            break;

        case 0:
            cout << "\nFin del programa.\n";
            break;

        default:
            cout << "\nOpcion invalida.\n";
        }

    } while (opcion != 0);

    return 0;
}
