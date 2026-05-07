
#include "../include/abbLibros.h"

struct rep_abbLibros {
    TLibro libro;
    rep_abbLibros* izquierdo;
    rep_abbLibros* derecho;
};

TABBLibros crearTABBLibrosVacio(){

    return NULL;
}

void insertarLibroTABBLibros(TABBLibros &abbLibros, TLibro libro){
    if (abbLibros == NULL) {
        // Caso base: encontramos la posición vacía
        abbLibros = new rep_abbLibros;
        abbLibros->libro = libro;
        abbLibros->izquierdo = NULL;
        abbLibros->derecho = NULL;
        return;
    }

    if (isbnTLibro(libro) < isbnTLibro(abbLibros->libro)) {
        // Insertar a la izquierda
        insertarLibroTABBLibros(abbLibros->izquierdo, libro);
    } else if (isbnTLibro(libro) > isbnTLibro(abbLibros->libro)) {
        // Insertar a la derecha
        insertarLibroTABBLibros(abbLibros->derecho, libro);
    }
}

void imprimirTABBLibros(TABBLibros abbLibros){
    if (abbLibros == NULL) return;

    // Primero recorremos el subárbol izquierdo
    imprimirTABBLibros(abbLibros->izquierdo);

    // Luego imprimimos el libro del nodo actual
    imprimirTLibro(abbLibros->libro);

    // Por último recorremos el subárbol derecho
    imprimirTABBLibros(abbLibros->derecho);
}

void liberarTABBLibros(TABBLibros &abbLibros){
    if (abbLibros == NULL) return;
    liberarTLibro(abbLibros->libro);
    liberarTABBLibros(abbLibros->izquierdo);
    liberarTABBLibros(abbLibros->derecho);

    delete abbLibros;
    abbLibros = NULL;

}

bool existeLibroTABBLibros(TABBLibros abbLibros, int isbn){
    if (abbLibros == NULL) {
        return false; // árbol vacío, no existe
    }

    if (isbn == isbnTLibro(abbLibros->libro)) {
        return true; // encontramos el libro
    } else if (isbn < isbnTLibro(abbLibros->libro)) {
        return existeLibroTABBLibros(abbLibros->izquierdo, isbn); // buscar a la izquierda
    } else {
        return existeLibroTABBLibros(abbLibros->derecho, isbn); // buscar a la derecha
    }
}

TLibro obtenerLibroTABBLibros(TABBLibros abbLibros, int isbn){
    if (abbLibros == NULL) {
        return NULL;
    }
    if (isbn == isbnTLibro(abbLibros->libro)) {
        return abbLibros->libro; // encontramos el libro
    } else if (isbn < isbnTLibro(abbLibros->libro)) {
        return obtenerLibroTABBLibros(abbLibros->izquierdo, isbn); // buscar a la izquierda
    } else {
        return obtenerLibroTABBLibros(abbLibros->derecho, isbn); // buscar a la derecha
    };
}

nat alturaTABBLibros(TABBLibros abbLibros){
    if (abbLibros == NULL) {
        return 0; // un árbol vacío tiene altura 0
    } else {
        nat alturaIzq = alturaTABBLibros(abbLibros->izquierdo);
        nat alturaDer = alturaTABBLibros(abbLibros->derecho);
        return 1 + (alturaIzq > alturaDer ? alturaIzq : alturaDer);
    }
}

TLibro maxISBNLibroTABBLibros(TABBLibros abbLibros){
    if (abbLibros->derecho == NULL) {
        return abbLibros->libro;
    } else {
        // Seguir bajando por la derecha
        return maxISBNLibroTABBLibros(abbLibros->derecho);
    }
}

void removerLibroTABBLibros(TABBLibros &abbLibros, int isbn){
    if (abbLibros == NULL) return;

    if (isbn < isbnTLibro(abbLibros->libro)) {
        removerLibroTABBLibros(abbLibros->izquierdo, isbn);
    }
    else if (isbn > isbnTLibro(abbLibros->libro)) {
        removerLibroTABBLibros(abbLibros->derecho, isbn);
    }
    else {
        // Encontramos el nodo
        if (abbLibros->izquierdo == NULL && abbLibros->derecho == NULL) {
            // Caso 1: sin hijos
            liberarTLibro(abbLibros->libro);
            delete abbLibros;
            abbLibros = NULL;
        }
        else if (abbLibros->izquierdo == NULL) {
            // Caso 2: solo hijo derecho
            TABBLibros temp = abbLibros;
            abbLibros = abbLibros->derecho;
            liberarTLibro(temp->libro);
            delete temp;
        }
        else if (abbLibros->derecho == NULL) {
            // Caso 2: solo hijo izquierdo
            TABBLibros temp = abbLibros;
            abbLibros = abbLibros->izquierdo;
            liberarTLibro(temp->libro);
            delete temp;
        }
        else {
            // Caso 3: dos hijos
            TABBLibros sucesor = abbLibros->derecho;
            while (sucesor->izquierdo != NULL) {
                sucesor = sucesor->izquierdo;
            }

            // Copiar el libro del sucesor en este nodo
            liberarTLibro(abbLibros->libro);
            abbLibros->libro = copiarTLibro(sucesor->libro);

            // Eliminar el sucesor recursivamente (que ahora está duplicado)
            removerLibroTABBLibros(abbLibros->derecho, isbnTLibro(sucesor->libro));
        }
    }

}

int cantidadTABBLibros(TABBLibros abbLibros){
    if (abbLibros == NULL) {
        return 0;
    }

    return 1 + cantidadTABBLibros(abbLibros->izquierdo)
             + cantidadTABBLibros(abbLibros->derecho);
}

void obtenerNesimoLibroTABBLibrosAux(TABBLibros abbLibros, int n, int &k, TLibro &res){
    if (abbLibros == NULL || res != NULL) return; // cortar si árbol vacío o ya encontramos el resultado

    // Recorrer subárbol izquierdo
    obtenerNesimoLibroTABBLibrosAux(abbLibros->izquierdo, n, k, res);

    // Procesar nodo actual
    k++;
    if (k == n) {
        res = abbLibros->libro;
        return;
    }

    // Recorrer subárbol derecho
    obtenerNesimoLibroTABBLibrosAux(abbLibros->derecho, n, k, res);
}

TLibro obtenerNesimoLibroTABBLibros(TABBLibros abbLibros, int n){
    int k = 0;
    TLibro res = NULL;
    obtenerNesimoLibroTABBLibrosAux(abbLibros, n, k, res);
    return res;
}

void filtradoAux(TABBLibros abbLibros, int genero, TABBLibros &nuevo) {
    if (abbLibros == NULL) return;

    filtradoAux(abbLibros->izquierdo, genero, nuevo);

    if (idGeneroTLibro(abbLibros->libro) == genero) {
        insertarLibroTABBLibros(nuevo, copiarTLibro(abbLibros->libro));
    }

    filtradoAux(abbLibros->derecho, genero, nuevo);
}

TABBLibros filtradoPorGeneroTABBLibros(TABBLibros abbLibros, int genero) {
    TABBLibros nuevo = crearTABBLibrosVacio();
    filtradoAux(abbLibros, genero, nuevo);
    return nuevo;

}
