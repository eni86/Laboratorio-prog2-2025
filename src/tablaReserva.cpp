#include "../include/tablaReserva.h"

// Se debe implementar mediante una tabla de dispersión abierta (hash)

struct nodoHash {
    int isbn;
    TColaDePrioridadReservas colaReservas;
    nodoHash *siguiente;
    
};

struct rep_tablaTablaReserva {
    nodoHash **tabla;
    int max;
    int cantidadReservas;   
};

int hash(int isbn, int max){
    const unsigned int A = 2654435761u; // constante de Knuth (~ (√5 - 1)/2 * 2^32)
    unsigned int h = (unsigned int)isbn * A;
    return (h >> 16) % max; //Desplazo los bits 16 posiciones a la derecha, y los 16 bits más altos se convierten en los 16 bits más bajos
}

TTablaReserva crearTTablaReserva(int max, int N) {
    TTablaReserva tabla = new rep_tablaTablaReserva;
    tabla->max = max;
    tabla->tabla = new nodoHash*[max];
    tabla->cantidadReservas = N;
    for (int i = 0; i < max; i++){
        tabla->tabla[i] = NULL;
    }
    return tabla;
}


void insertarTTablaReserva(TTablaReserva &tabla, int isbn, TReserva reserva){
    int indice = hash(isbn, tabla->max);
    nodoHash *actual = tabla->tabla[indice];
    bool encontrado = false;
    // Buscar si ya existe el isbn
    while (actual != NULL && !encontrado) {
        if (actual->isbn == isbn) {
            // El libro ya tiene una cola → agregar la reserva allí
            insertarTColaDePrioridadReservas(actual->colaReservas, reserva);
            encontrado = true;
        }
        actual = actual->siguiente;
    }

    // Si no se encontró el isbn → crear un nuevo nodo
    if (!encontrado) {
        nodoHash *nuevoNodo = new nodoHash;
        nuevoNodo->isbn = isbn;
        nuevoNodo->colaReservas = crearTColaDePrioridadReservas(tabla->cantidadReservas);
        insertarTColaDePrioridadReservas(nuevoNodo->colaReservas, reserva);
        nuevoNodo->siguiente = tabla->tabla[indice];
        tabla->tabla[indice] = nuevoNodo;
    }
}


bool perteneceTTablaReserva(TTablaReserva tabla, int ciSocio, int isbnLibro) {
    int indice = hash(isbnLibro, tabla->max);
    nodoHash *actual = tabla->tabla[indice];
    bool encontrado = false;
    while (actual != NULL && !encontrado) {
        if (actual->isbn == isbnLibro && actual->colaReservas != NULL) {
            encontrado = estaTColaDePrioridadReservas(actual->colaReservas, ciSocio, isbnLibro);
        }
        if (!encontrado) {
            actual = actual->siguiente;
        }
        
    }
    return encontrado;
}


TColaDePrioridadReservas obtenerReservaTTablaReserva(TTablaReserva tabla, int isbn){
    int indice = hash(isbn, tabla->max);
    nodoHash *actual = tabla->tabla[indice];
    TColaDePrioridadReservas cola = NULL;
    bool encontrado = false;
    while (actual != NULL && !encontrado) {
        if (actual->isbn == isbn) {
            cola = actual->colaReservas;
            encontrado = true;
        }else {
            actual = actual->siguiente;
        }
    }
    return cola;
}

TReserva obtenerSigReservaTTablaReserva(TTablaReserva tabla, int isbn){
    TColaDePrioridadReservas cola = obtenerReservaTTablaReserva(tabla, isbn);
    return prioritarioTColaDePrioridadReservas(cola);
}

void liberarTTablaReserva(TTablaReserva &tabla){
    for (int i = 0; i < tabla->max; i++){
        nodoHash *actual = tabla->tabla[i];
        while (actual != NULL){
            nodoHash *aBorrar = actual;
            actual = actual->siguiente;
            liberarTColaDePrioridadReservas(aBorrar->colaReservas);
            delete aBorrar;
        }
    }
    delete[] tabla->tabla;
    delete tabla;
    tabla = NULL;
}
