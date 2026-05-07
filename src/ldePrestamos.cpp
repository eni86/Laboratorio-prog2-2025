#include "../include/ldePrestamos.h"

struct nodoDoble{
    TPrestamo prestamo;
    nodoDoble* anterior;
    nodoDoble* siguiente;
};

typedef nodoDoble* TNodoDoble;

struct rep_ldePrestamos {
    TNodoDoble inicio;
    TNodoDoble fin;
};

void liberarTLDEPrestamosSoloEstructura(TLDEPrestamos &ldePrestamos) {
    if (ldePrestamos == NULL) return;

    TNodoDoble actual = ldePrestamos->inicio;
    while (actual != NULL) {
        TNodoDoble siguiente = actual->siguiente;   // <- guardar ANTES de borrar

        if (actual->prestamo != NULL) {
            liberarTPrestamoSoloEstructura(actual->prestamo);
            actual->prestamo = NULL;
        }

        delete actual;                               // <- liberar nodo
        actual = siguiente;                          // <- avanzar
    }

    delete ldePrestamos;                              // <- liberar la cabecera
    ldePrestamos = NULL;
}



TLDEPrestamos crearTLDEPrestamosVacia(){
    TLDEPrestamos lPrestamo = new rep_ldePrestamos;
    lPrestamo->inicio = NULL;
    lPrestamo->fin = NULL;
    return lPrestamo;
}

void insertarTLDEPrestamos(TLDEPrestamos &ldePrestamos, TPrestamo prestamo){
    TNodoDoble nuevo = new nodoDoble;
    nuevo->prestamo = prestamo; // ✅ copia profunda
    nuevo->anterior = NULL;
    nuevo->siguiente = NULL;

    // Caso 1: lista vacía
    if (ldePrestamos->inicio == NULL) {
        ldePrestamos->inicio = nuevo;
        ldePrestamos->fin = nuevo;
        return;
    }

    // Recorremos buscando la posición
    TNodoDoble actual = ldePrestamos->inicio;
    while (actual != NULL) {
        int cmp = compararTFechas(fechaRetiroTPrestamo(prestamo), fechaRetiroTPrestamo(actual->prestamo));

        if (cmp < 0) {
            // Insertar antes de 'actual'
            nuevo->siguiente = actual;
            nuevo->anterior = actual->anterior;

            if (actual->anterior != NULL) {
                actual->anterior->siguiente = nuevo;
            } else {
                ldePrestamos->inicio = nuevo; // nuevo es ahora la cabeza
            }
            actual->anterior = nuevo;
            return;
        }

        if (cmp == 0) {
            // Avanzar hasta el último préstamo con la misma fecha
            TNodoDoble ultimoIgual = actual;
            while (ultimoIgual->siguiente != NULL &&
                   compararTFechas(fechaRetiroTPrestamo(ultimoIgual->siguiente->prestamo),
                                   fechaRetiroTPrestamo(prestamo)) == 0) {
                ultimoIgual = ultimoIgual->siguiente;
            }

            // Insertar después de 'ultimoIgual'
            nuevo->siguiente = ultimoIgual->siguiente;
            nuevo->anterior = ultimoIgual;

            if (ultimoIgual->siguiente != NULL) {
                ultimoIgual->siguiente->anterior = nuevo;
            } else {
                ldePrestamos->fin = nuevo; // nuevo es ahora el último
            }
            ultimoIgual->siguiente = nuevo;
            return;
        }

        // avanzar
        actual = actual->siguiente;
    }

    // Caso 3: insertar al final (prestamo con fecha mayor a todos)
    nuevo->anterior = ldePrestamos->fin;
    ldePrestamos->fin->siguiente = nuevo;
    ldePrestamos->fin = nuevo;
 //   liberarTPrestamo(prestamo);
}


void liberarTLDEPrestamos(TLDEPrestamos &ldePrestamos){
    if (ldePrestamos == NULL) return;

    TNodoDoble actual = ldePrestamos->inicio;
    while (actual != NULL) {
        TNodoDoble borrar = actual;
        actual = actual->siguiente;

        // liberar el préstamo almacenado
        liberarTPrestamo(borrar->prestamo);

        // liberar el nodo
        delete borrar;
    }

    // liberar la estructura de la lista
    delete ldePrestamos;
    ldePrestamos = NULL;
}

void imprimirTLDEPrestamos(TLDEPrestamos ldePrestamos){

    printf("LDE Préstamos:\n");

    TNodoDoble actual = ldePrestamos->inicio;
//    int i = 1;
    while (actual != NULL) {
//        printf("%d> ", i++);
        imprimirTPrestamo(actual->prestamo);
        actual = actual->siguiente;
    }

}

void imprimirInvertidoTLDEPrestamos(TLDEPrestamos ldePrestamos){

    printf("LDE Préstamos:\n");

    TNodoDoble actual = ldePrestamos->fin;
    //int i = 1;
    while (actual != NULL) {
      //  printf("%d> ", i++);
        imprimirTPrestamo(actual->prestamo);
        actual = actual->anterior;
    }
}

nat cantidadTLDEPrestamos(TLDEPrestamos ldePrestamos){
    int contador=0;
    TNodoDoble actual = ldePrestamos->inicio;
    while (actual != NULL) {
        contador++;
        actual = actual->siguiente;
    }
    return contador;
}

TPrestamo obtenerPrimeroTLDEPrestamos(TLDEPrestamos ldePrestamos){

    return ldePrestamos->inicio->prestamo;
}

TPrestamo obtenerUltimoTLDEPrestamos(TLDEPrestamos ldePrestamos){
    return ldePrestamos->fin->prestamo;;
}

TPrestamo obtenerNesimoTLDEPrestamos(TLDEPrestamos &ldePrestamos, int n){
    int contador=1;
    TNodoDoble actual = ldePrestamos->inicio;

    while(actual != NULL && contador <n){
       actual = actual->siguiente;
       contador++;

    }
    return actual -> prestamo;
}

// criterio = 0 -> prestamos retornados
// criterio = 1 -> prestamos no retornados
TLDEPrestamos filtrarPrestamosTLDEPrestamos(TLDEPrestamos &ldePrestamos, int criterio){
    TLDEPrestamos listaFiltrada = crearTLDEPrestamosVacia();

    TNodoDoble actual = ldePrestamos->inicio;
    while(actual != NULL){
        bool agregar = false;

        if(criterio == 0 && fechaDevolucionTPrestamo(actual->prestamo) != NULL){
            agregar = true;
        }
        else if(criterio == 1 && fechaDevolucionTPrestamo(actual->prestamo) == NULL){
            agregar = true;
        }

        if(agregar){
            // Insertamos una copia profunda del préstamo
            insertarTLDEPrestamos(listaFiltrada, copiarTPrestamo(actual->prestamo));
        }

        actual = actual->siguiente;
    }

    // Retornamos la lista filtrada; el llamador debe liberarla
    return listaFiltrada;
}



