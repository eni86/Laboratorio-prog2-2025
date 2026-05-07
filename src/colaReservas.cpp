#include "../include/colaReservas.h"

struct nodoColaReservas {
    TReserva reserva;
    nodoColaReservas *siguiente; // apunta al siguiente nodo
};

struct rep_colaReservas {
    nodoColaReservas *primero;
    nodoColaReservas *ultimo;
    nat cantidad;
};

typedef nodoColaReservas* NodoColaReservas;




TColaReservas crearTColaReservas(){
  return NULL;
}

void encolarTColaReservas(TColaReservas &colaReservas, TReserva reserva){
    if (colaReservas == NULL) {
        colaReservas = new rep_colaReservas;
        colaReservas->primero = NULL;
        colaReservas->ultimo = NULL;
        colaReservas->cantidad = 0;
    }
    NodoColaReservas nodo = new nodoColaReservas;
    nodo->reserva = reserva;
    nodo->siguiente = NULL;

    // Si la cola está vacía, primero y último apuntan al nuevo nodo
    if (colaReservas->primero == NULL) {
        colaReservas->primero = nodo;
        colaReservas->ultimo = nodo;
    } else {
        // Enlazar al final y actualizar último
        colaReservas->ultimo->siguiente = nodo;
        colaReservas->ultimo = nodo;
    }

    // Incrementar el contador de elementos
    colaReservas->cantidad++;
}

void desencolarTColaReservas(TColaReservas &colaReservas) {
  if (colaReservas == NULL || colaReservas->primero == NULL)
        return; // Cola vacía, nada que hacer

    NodoColaReservas aEliminar = colaReservas->primero; // Nodo a eliminar
    colaReservas->primero = colaReservas->primero->siguiente; // Avanzar el frente

    // Si la cola quedó vacía, actualizar último
    if (colaReservas->primero == NULL) {
        colaReservas->ultimo = NULL;
    }

    liberarTReserva(aEliminar->reserva); // Liberar el contenido del nodo
    delete aEliminar;                     // Liberar memoria del nodo
    colaReservas->cantidad--; 
}

TReserva frenteTColaReservas(TColaReservas colaReservas) {
    return colaReservas->primero->reserva;
}

nat cantidadTColaReservas(TColaReservas colaReservas){
    return colaReservas == NULL ? 0 : colaReservas->cantidad;
}

void imprimirTColaReservas(TColaReservas colaReservas){
  printf("Cola de Reservas:\n");
  if (colaReservas == NULL) return;
  NodoColaReservas actual = colaReservas->primero;

    while (actual != NULL) {
        imprimirTReserva(actual->reserva);  // usa tu función para mostrar un TReserva
        actual = actual->siguiente;
    }
}



//Para liberar
void liberarNodosCola(NodoColaReservas nodo) {
    if (nodo == NULL) return;        // caso base
    liberarNodosCola(nodo->siguiente); // liberar siguiente primero
    liberarTReserva(nodo->reserva);   // liberar la reserva
    delete nodo;                      // liberar el nodo
}
void liberarTColaReservas(TColaReservas &colaReservas){
  if (colaReservas == NULL) return;
    liberarNodosCola(colaReservas->primero); // liberar todos los nodos
    delete colaReservas;                      // liberar la estructura de la cola
    colaReservas = NULL;
}





TReserva extraerFrenteTColaReservas(TColaReservas &colaReservas) {
  if (colaReservas == NULL || colaReservas->primero == NULL) {
        return NULL; // o lanzar excepción, según cómo manejes TReserva vacío
  }
  TReserva reservaFrente = colaReservas->primero->reserva;
  desencolarTColaReservas(colaReservas);
  return reservaFrente;
}

void liberarTColaReservasSoloEstructura(TColaReservas &colaReservas) {
    if (colaReservas == NULL) return; // si la cola ya es NULL, no hacemos nada

    NodoColaReservas actual = colaReservas->primero;
    while (actual != NULL) {
        // liberar la reserva de este nodo
        liberarTReservaSoloEstructura(actual->reserva);

        NodoColaReservas sig = actual->siguiente; // guardar siguiente
        delete actual; // liberar nodo
        actual = sig;   // avanzar
    }

    // finalmente, liberar la estructura de la cola
    delete colaReservas;
    colaReservas = NULL;
}