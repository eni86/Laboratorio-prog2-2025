#include "../include/colaDePrioridadReservas.h"

// La cola de prioridad debe implementarse con un HEAP.

// NOTA IMPORTANTE: Para evitar diferencias con las salidas esperadas de los tests:
// * El filtrado ascendente debe parar cuando se encuentra un elemento igual o más prioritario que el elemento filtrado.
// * El filtrado descendente debe parar cuando los hijos del elemento filtrado sean igual o menos prioritarios que el.
// * Si se dan empates de prioridad entre los hijos durante el filtrado descendente y corresponde continuar filtrando,
// se debe seguir el filtrado hacia la rama izquierda.

struct rep_colaDePrioridadReservas {
    TReserva *heap;      // arreglo 1-indexado (heap[1] es la raíz)
    nat cant;            // cantidad actual de elementos
    nat max;             // capacidad máxima (N)
    bool menorEsMasPrioritario; // true = min-heap (menor rango -> más prioridad)
    
};

/* El tiempo de ejecución en el peor caso es O(N). */
TColaDePrioridadReservas crearTColaDePrioridadReservas(nat N) {
    TColaDePrioridadReservas cp = new rep_colaDePrioridadReservas;
    cp->heap = new TReserva[N + 1];
    for (nat i = 0; i <= N; i++)
        cp->heap[i] = NULL;
    cp->cant = 0;
    cp->max = N;
    cp->menorEsMasPrioritario = true; // criterio inicial
    
    return cp;
}

/* Se pide que el tiempo de ejecución en el peor caso sea O(n*log n), siendo 'n' la cantidad de
elementos de 'cp'. Sin embargo, existe una solución que lo hace en O(n). */

// Función auxiliar: Realiza el filtrado descendente (sift-down) desde el índice 'i'
// Opción O(n log n) que garantiza el mismo resultado que el test, si la inserción es correcta
void invertirPrioridadTColaDePrioridadReservas(TColaDePrioridadReservas &cp) {
    // 1. Invertir el criterio
    cp->menorEsMasPrioritario = !cp->menorEsMasPrioritario;
    
    // 2. Extraer todos los elementos (O(n))
    nat n = cp->cant;
    TReserva *reservas = new TReserva[n];
    for (nat i = 0; i < n; i++) {
        reservas[i] = cp->heap[i + 1]; // Copiar la reserva
        cp->heap[i + 1] = NULL;
    }
    cp->cant = 0; // Vaciar heap

    // 3. Reinsertar (O(n log n))
    for (int i = n - 1; i >= 0; i--) {
        insertarTColaDePrioridadReservas(cp, reservas[i]);
    }
    delete[] reservas;
}


/* El tiempo de ejecución en el peor caso es O(N), siendo 'N' el parámetro
pasado en crearCP. */
void liberarTColaDePrioridadReservas(TColaDePrioridadReservas &cp) {
    for (nat i = 1; i <= cp->cant; i++) {
        // Liberar cada reserva
        liberarTReserva(cp->heap[i]);
    }
    delete[] cp->heap;
    delete cp;
    cp = NULL;
}

/* El tiempo de ejecución en el peor caso es O(log N) siendp 'N' el parámetro pasado en crearCP. */
void insertarTColaDePrioridadReservas(TColaDePrioridadReservas &cp, TReserva reserva) {
    if (cp->cant < cp->max) {
        
    
        cp->cant++;
        nat i = cp->cant;
        cp->heap[i] = reserva;

        bool seguirSubiendo = true;

        while (i > 1 && seguirSubiendo) {
            nat padre = i / 2;

            int rangoHijo = rangoTSocio(socioTReserva(cp->heap[i]));
            int rangoPadre = rangoTSocio(socioTReserva(cp->heap[padre]));

            bool debeSubir=false;
            if (cp->menorEsMasPrioritario)
                debeSubir = (rangoHijo < rangoPadre);   // min-heap
            else
                debeSubir = (rangoHijo > rangoPadre);   // max-heap

            if (debeSubir) {
                TReserva aux = cp->heap[i];
                cp->heap[i] = cp->heap[padre];
                cp->heap[padre] = aux;

                i = padre; // subir un nivel
            } else {
                seguirSubiendo = false; // detiene el filtrado
            }
        }
    }
}

/* El tiempo de ejecución en el peor caso es O(1). */
bool estaVaciaTColaDePrioridadReservas(TColaDePrioridadReservas cp) {
    return cp == NULL || cp->cant == 0;
}

/* El tiempo de ejecución en el peor caso es O(1). */
TReserva prioritarioTColaDePrioridadReservas(TColaDePrioridadReservas cp) {
    return cp->heap[1];
}

/* El tiempo de ejecución en el peor caso es O(log N), siendo 'N' el parámetro
pasado en crearCP. */
void eliminarPrioritarioTColaDePrioridadReservas(TColaDePrioridadReservas &cp) {
    if (!estaVaciaTColaDePrioridadReservas(cp)){

        // Liberamos la reserva prioritaria
        liberarTReserva(cp->heap[1]);

        // Mover el último elemento a la raíz
        cp->heap[1] = cp->heap[cp->cant];
        cp->cant--;

        nat i = 1;
        bool seguirBajando = true;

        while (seguirBajando) {
            nat izq = 2 * i;
            nat der = izq + 1;
            nat mejor = i; // índice del más prioritario entre i, izq, der

        // comparar con hijo izquierdo
            if (izq <= cp->cant) {
                int rIzq = rangoTSocio(socioTReserva(cp->heap[izq]));
                int rMejor = rangoTSocio(socioTReserva(cp->heap[mejor]));

                bool mejorIzq;
                if (cp->menorEsMasPrioritario)
                    mejorIzq = (rIzq < rMejor);  // min-heap
                else
                    mejorIzq = (rIzq >= rMejor);  // max-heap

                if (mejorIzq)
                    mejor = izq;
            }

        // comparar con hijo derecho
            if (der <= cp->cant) {
                int rDer = rangoTSocio(socioTReserva(cp->heap[der]));
                int rMejor = rangoTSocio(socioTReserva(cp->heap[mejor]));

                bool mejorDer;
                if (cp->menorEsMasPrioritario)
                    mejorDer = (rDer < rMejor);  // min-heap
                else
                    mejorDer = (rDer > rMejor);  // max-heap

                //  Regla de desempate:
                // si rDer == rIzq (empate) preferir el hijo izquierdo
                int rIzq = (izq <= cp->cant) ? rangoTSocio(socioTReserva(cp->heap[izq])) : -1;
                bool empate = (der <= cp->cant) && (rDer == rIzq);

                if (mejorDer && !empate)
                    mejor = der;
            }

        // Si el hijo "mejor" es distinto de i, hacer intercambio
            if (mejor != i) {
                TReserva aux = cp->heap[i];
                cp->heap[i] = cp->heap[mejor];
                cp->heap[mejor] = aux;

                i = mejor; // seguir bajando
            } else {
                seguirBajando = false; // ya está en su lugar
            }
        }
    }
}

/* El tiempo de ejecución en el peor caso es O(1). */
bool estaTColaDePrioridadReservas(TColaDePrioridadReservas cp, int ciSocio, int isbnLibro) {
    bool encontro = false;
    nat i = 1;
    while (i <= cp->cant && !encontro) {
        if (ciTSocio(socioTReserva(cp->heap[i])) == ciSocio &&
            isbnTLibro(libroTReserva(cp->heap[i])) == isbnLibro)
            encontro = true;
        i++;
    }
    return encontro;
}

/* El tiempo de ejecución en el peor caso es O(1). */
nat prioridadTColaDePrioridadReservas(TColaDePrioridadReservas cp, int ciSocio, int isbnLibro) {
    nat i=1;
    bool encontro = false;
    nat rango=0;
    while(i <= cp->cant && !encontro) {
        if (ciTSocio(socioTReserva(cp->heap[i])) == ciSocio &&
        isbnTLibro(libroTReserva(cp->heap[i])) == isbnLibro){
            encontro = true;
            rango = rangoTSocio(socioTReserva(cp->heap[i]));
        }
        i++;
    }
    return rango;
}

TColaDePrioridadReservas copiarTColaDePrioridadReservas(TColaDePrioridadReservas cp) {
    TColaDePrioridadReservas copia = crearTColaDePrioridadReservas(cp->max);
    copia->menorEsMasPrioritario = cp->menorEsMasPrioritario;
    copia->cant = cp->cant;
    for (nat i = 1; i <= cp->cant; i++) {
        copia->heap[i] = copiarTReserva(cp->heap[i]);
    }
    return copia;
}

void imprimirTColaDePrioridad(TColaDePrioridadReservas cp) {
    for (nat i = 1; i <= cp->cant; i++) {
        imprimirTReserva(cp->heap[i]);
    }
}


