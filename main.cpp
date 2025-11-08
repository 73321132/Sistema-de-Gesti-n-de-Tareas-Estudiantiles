#include <iostream>
#include <string>
using namespace std;

// Estructura que representa una tarea.
// Contiene toda la información necesaria para gestionar una tarea.
struct Tarea {
    int id;                // Identificador único de la tarea
    string nombre;         // Nombre de la tarea
    string descripcion;    // Descripción breve de la tarea
    string fechaLimite;    // Fecha límite de entrega
    string prioridad;      // Nivel de prioridad (Alta, Media o Baja)
    string estado;         // Estado actual de la tarea (Pendiente, En progreso, Completada)
    Tarea* siguiente;      // Puntero que enlaza con la siguiente tarea
};

// Puntero al inicio de la lista enlazada de tareas
Tarea* listaTareas = nullptr;

// Contador para generar IDs automáticos
int contadorID = 1;

// Prototipos de funciones
void agregarTarea();
void mostrarTareas();
void cambiarEstadoTarea();
void eliminarTarea();
void buscarTarea();
void menuPrincipal();

// Función principal
int main() {
    menuPrincipal(); // Inicia el menú principal
    return 0;
}

// Función para agregar una nueva tarea a la lista
void agregarTarea() {
    Tarea* nueva = new Tarea(); // Se crea una nueva tarea en memoria dinámica
    nueva->id = contadorID++;   // Se asigna un ID único a la tarea

    cin.ignore(); // Limpia el buffer del teclado
    cout << "\nIngrese nombre de la tarea: ";
    getline(cin, nueva->nombre);
    cout << "Descripción: ";
    getline(cin, nueva->descripcion);
    cout << "Fecha límite (dd/mm/aaaa): ";
    getline(cin, nueva->fechaLimite);
    cout << "Prioridad (Alta/Media/Baja): ";
    getline(cin, nueva->prioridad);

    // Todas las tareas nuevas comienzan con estado "Pendiente"
    nueva->estado = "Pendiente";
    nueva->siguiente = nullptr;

    // Si la lista está vacía, se agrega la tarea al inicio
    if (listaTareas == nullptr) {
        listaTareas = nueva;
    } else {
        // Si ya existen tareas, se agrega al final de la lista
        Tarea* temp = listaTareas;
        while (temp->siguiente != nullptr)
            temp = temp->siguiente;
        temp->siguiente = nueva;
    }

    cout << "\nTarea agregada exitosamente.\n";
}

// Función para mostrar todas las tareas registradas
void mostrarTareas() {
    if (listaTareas == nullptr) {
        cout << "\nNo hay tareas registradas.\n";
        return;
    }

    Tarea* temp = listaTareas;
    cout << "\n--- LISTA DE TAREAS ---\n";

    // Recorre toda la lista y muestra la información de cada tarea
    while (temp != nullptr) {
        cout << "\nID: " << temp->id
             << "\nNombre: " << temp->nombre
             << "\nDescripción: " << temp->descripcion
             << "\nFecha límite: " << temp->fechaLimite
             << "\nPrioridad: " << temp->prioridad
             << "\nEstado: " << temp->estado << "\n";
        temp = temp->siguiente;
    }
}

// Función para cambiar el estado de una tarea específica
void cambiarEstadoTarea() {
    int id;
    cout << "\nIngrese ID de la tarea: ";
    cin >> id;

    // Busca la tarea por su ID
    Tarea* temp = listaTareas;
    while (temp != nullptr && temp->id != id)
        temp = temp->siguiente;

    // Si no se encuentra la tarea, se muestra un mensaje
    if (temp == nullptr) {
        cout << "\nTarea no encontrada.\n";
        return;
    }

    // Se muestra el estado actual y se pide el nuevo estado
    cout << "Estado actual: " << temp->estado << "\n";
    cout << "Nuevo estado (Pendiente/En Progreso/Completada): ";
    cin.ignore();
    getline(cin, temp->estado);

    cout << "\nEstado actualizado correctamente.\n";
}

// Función para eliminar una tarea según su ID
void eliminarTarea() {
    int id;
    cout << "\nIngrese ID de la tarea a eliminar: ";
    cin >> id;

    if (listaTareas == nullptr) {
        cout << "\nNo hay tareas.\n";
        return;
    }

    // Si la tarea a eliminar es la primera de la lista
    if (listaTareas->id == id) {
        Tarea* temp = listaTareas;
        listaTareas = listaTareas->siguiente;
        delete temp;
        cout << "\nTarea eliminada.\n";
        return;
    }

    // Se busca la tarea en la lista
    Tarea* temp = listaTareas;
    Tarea* anterior = nullptr;
    while (temp != nullptr && temp->id != id) {
        anterior = temp;
        temp = temp->siguiente;
    }

    // Si no se encuentra la tarea
    if (temp == nullptr) {
        cout << "\nTarea no encontrada.\n";
        return;
    }

    // Se elimina la tarea y se libera la memoria
    anterior->siguiente = temp->siguiente;
    delete temp;
    cout << "\nTarea eliminada.\n";
}

// Función para buscar una tarea por su nombre
void buscarTarea() {
    string nombre;
    cin.ignore();
    cout << "\nIngrese nombre de la tarea a buscar: ";
    getline(cin, nombre);

    Tarea* temp = listaTareas;
    bool encontrada = false;

    // Recorre la lista buscando coincidencias exactas
    while (temp != nullptr) {
        if (temp->nombre == nombre) {
            cout << "\nID: " << temp->id
                 << "\nDescripción: " << temp->descripcion
                 << "\nFecha límite: " << temp->fechaLimite
                 << "\nPrioridad: " << temp->prioridad
                 << "\nEstado: " << temp->estado << "\n";
            encontrada = true;
        }
        temp = temp->siguiente;
    }

    if (!encontrada)
        cout << "\nNo se encontró la tarea.\n";
}

// Función que contiene el menú principal del programa
void menuPrincipal() {
    int opcion;
    do {
        cout << "\n===== SISTEMA DE GESTIÓN DE TAREAS ESTUDIANTILES =====\n";
        cout << "1. Agregar tarea\n";
        cout << "2. Mostrar tareas\n";
        cout << "3. Cambiar estado\n";
        cout << "4. Eliminar tarea\n";
        cout << "5. Buscar tarea\n";
        cout << "6. Salir\n";
        cout << "Seleccione una opción: ";
        cin >> opcion;

        // Menú de opciones con un switch
        switch (opcion) {
            case 1: agregarTarea(); break;
            case 2: mostrarTareas(); break;
            case 3: cambiarEstadoTarea(); break;
            case 4: eliminarTarea(); break;
            case 5: buscarTarea(); break;
            case 6: cout << "\nSaliendo del sistema...\n"; break;
            default: cout << "\nOpción inválida.\n";
        }
    } while (opcion != 6); // Repite hasta que el usuario elija salir
}