
#include "../include/agGeneros.h"
#include <assert.h>


struct rep_agGeneros {
  int genero;
  rep_agGeneros *pH;
  rep_agGeneros *sH;
  char *nombreGenero;
};

TAGGeneros crearTAGGeneros(){
  return NULL;
}




void insertarGeneroTAGGeneros(TAGGeneros &arbolGeneros, int idGeneroPadre, int idGenero, const char nombreGenero[MAX_NOMBRE] ){

       // Caso 1: árbol vacío y raíz
    if (arbolGeneros == NULL && idGeneroPadre == -1) {
        arbolGeneros = new rep_agGeneros;
        arbolGeneros->genero = idGenero;
        arbolGeneros->nombreGenero = new char[strlen(nombreGenero)+1];
        strcpy(arbolGeneros->nombreGenero, nombreGenero);
        arbolGeneros->pH = NULL;
        arbolGeneros->sH = NULL;
        return;
    }

    // Caso 2: árbol vacío y padre != -1 → no hay dónde insertar
    if (arbolGeneros == NULL) return;


    // Caso 3: encontramos el nodo padre o insertar como primer hijo de la raíz si idGeneroPadre == -1
    if (arbolGeneros->genero == idGeneroPadre||idGeneroPadre == -1) {
        TAGGeneros nuevo = new rep_agGeneros;
        nuevo->genero = idGenero;
        nuevo->nombreGenero = new char[strlen(nombreGenero)+1];
        strcpy(nuevo->nombreGenero, nombreGenero);
        nuevo->pH = NULL;
        nuevo->sH = arbolGeneros->pH; // insertar como primer hijo
        arbolGeneros->pH = nuevo;
        return;
    }

    // Recursión: primero hermanos, luego hijos
    insertarGeneroTAGGeneros(arbolGeneros->sH, idGeneroPadre, idGenero, nombreGenero);
    insertarGeneroTAGGeneros(arbolGeneros->pH, idGeneroPadre, idGenero, nombreGenero);
}


void imprimirTAGAux(TAGGeneros arbol, int nivel) {
    if (arbol == NULL) return;

    // Imprimir el nodo actual primero
    for (int i = 0; i < nivel; i++) printf("    ");
    printf("%d - %s\n", arbol->genero, arbol->nombreGenero);

    // Luego hijos
    imprimirTAGAux(arbol->pH, nivel + 1);

    // Luego hermanos
    imprimirTAGAux(arbol->sH, nivel);
}

void imprimirTAGGeneros(TAGGeneros arbolGeneros){
  printf("Árbol de géneros:\n");
  imprimirTAGAux(arbolGeneros, 0);
}

void liberarTAGGeneros(TAGGeneros &arbolGeneros){
  if (arbolGeneros == NULL) return;
  liberarTAGGeneros(arbolGeneros->pH);
  liberarTAGGeneros(arbolGeneros->sH);
  delete[] arbolGeneros->nombreGenero;
  delete arbolGeneros;
  arbolGeneros = NULL;

}

bool existeGeneroTAGGeneros(TAGGeneros arbolGeneros, int idGenero){
    if (arbolGeneros == NULL) {
        return false; // árbol vacío, no existe
    }

    if (idGenero == arbolGeneros->genero) {
        return true; // encontramos el libro
    }else{
      return (existeGeneroTAGGeneros(arbolGeneros->pH, idGenero)||existeGeneroTAGGeneros(arbolGeneros->sH, idGenero));
    }
}

char* nombreGeneroTAGGeneros(TAGGeneros arbolGeneros, int idGenero){
  if (arbolGeneros == NULL) {
        return NULL; // árbol vacío, no existe
    }

    if (idGenero == arbolGeneros->genero) {
        return arbolGeneros->nombreGenero; // encontramos el libro
    }else{
      char* nombreHijo = nombreGeneroTAGGeneros(arbolGeneros->pH, idGenero);
      if (nombreHijo != NULL) {
          return nombreHijo; // encontrado en hijos
      }
      return nombreGeneroTAGGeneros(arbolGeneros->sH, idGenero); // buscar en hermanos
    }
}

nat alturaTAGGeneros(TAGGeneros arbolGeneros){
  if (arbolGeneros == NULL) {
        return 0; // un árbol vacío tiene altura 0
    } else {
        nat altura_hijos = alturaTAGGeneros(arbolGeneros->pH);
        nat altura_hermanos = alturaTAGGeneros(arbolGeneros->sH);

    // Altura de este nodo + hijos
        nat altura_nodo = 1 + altura_hijos;

    // Altura máxima considerando hermanos
       return (altura_nodo > altura_hermanos ? altura_nodo : altura_hermanos);
    }
}

nat cantidadTAGGeneros(TAGGeneros arbolGeneros){
  if (arbolGeneros == NULL) return 0;

    // 1 por el nodo actual
    // + cantidad de hijos
    // + cantidad de hermanos
    return 1
           + cantidadTAGGeneros(arbolGeneros->pH)
           + cantidadTAGGeneros(arbolGeneros->sH);
}

TAGGeneros obtenerSubarbolTAGGeneros(TAGGeneros arbolGeneros, int idGenero) {
  TAGGeneros resultado = NULL;
    if (arbolGeneros == NULL) {
        return NULL; // árbol vacío, no existe
    }

    if (idGenero == arbolGeneros->genero) {
        return arbolGeneros; // encontramos el libro
    }else{
      resultado = obtenerSubarbolTAGGeneros(arbolGeneros->pH, idGenero);
      if (resultado != NULL) {
          return resultado; // encontrado en hijos
      }
      return obtenerSubarbolTAGGeneros(arbolGeneros->sH, idGenero); // buscar en hermanos
    }
}

TAGGeneros copiarSubArbol(TAGGeneros nodo) {
    if (nodo == NULL) return NULL;

    TAGGeneros copia = new rep_agGeneros;
    copia->genero = nodo->genero;
    copia->nombreGenero = new char[strlen(nodo->nombreGenero)+1];
    strcpy(copia->nombreGenero, nodo->nombreGenero);

    copia->pH = copiarSubArbol(nodo->pH);
    copia->sH = copiarSubArbol(nodo->sH);

    return copia;
}

void llenarConjunto(TAGGeneros nodo, TConjuntoGeneros &conjunto) {
    if (nodo == NULL) return;

    insertarTConjuntoGeneros(conjunto, nodo->genero);
    llenarConjunto(nodo->pH, conjunto); // recorrer hijos
    llenarConjunto(nodo->sH, conjunto); // recorrer hermanos
}

TConjuntoGeneros obtenerConjuntoGeneros(TAGGeneros arbolGeneros, int idGenero){
  TAGGeneros subArbol = obtenerSubarbolTAGGeneros(arbolGeneros, idGenero);
  if (subArbol == NULL) return crearTConjuntoGeneros(0); // no existe el subárbol

    int maxId = obtenerMaxTAGGeneros(subArbol);
    TConjuntoGeneros conjunto = crearTConjuntoGeneros(maxId + 1); // +1 para incluir maxId

    llenarConjunto(subArbol, conjunto);
    return conjunto;
}
    

int obtenerMaxTAGGeneros(TAGGeneros arbolGeneros) {
  if(arbolGeneros == NULL) {
        return -1; // árbol vacío, no hay géneros
    }

    int maxHijos = obtenerMaxTAGGeneros(arbolGeneros->pH);
    int maxHermanos = obtenerMaxTAGGeneros(arbolGeneros->sH);

    int maxActual = arbolGeneros->genero;
    if (maxHijos > maxActual) {
        maxActual = maxHijos;
    }
    if (maxHermanos > maxActual) {
        maxActual = maxHermanos;
    }

    return maxActual;
}

void removerGeneroTAGGeneros(TAGGeneros &arbolGeneros, int idGenero){
  if (arbolGeneros==NULL) return;

  if (arbolGeneros->genero == idGenero) {
        TAGGeneros aBorrar = arbolGeneros;
        arbolGeneros = arbolGeneros->sH; // conectar con el hermano
        liberarTAGGeneros(aBorrar->pH); // liberar hijos
        delete[] aBorrar->nombreGenero;
        delete aBorrar; // liberar el nodo
        return;
  }
  removerGeneroTAGGeneros(arbolGeneros->pH, idGenero);
  removerGeneroTAGGeneros(arbolGeneros->sH, idGenero);
}

// Función para obtener el mayor idGenero de un árbol de géneros
// Debe ejecutar en O(n) peor caso, siendo n la cantidad de géneros en el árbol.
int obtenerMinTAGGeneros(TAGGeneros arbolGeneros){
  if(arbolGeneros == NULL) {
        return -1; // árbol vacío, no hay géneros
    }

    int minHijos = obtenerMinTAGGeneros(arbolGeneros->pH);
    int minHermanos = obtenerMinTAGGeneros(arbolGeneros->sH);

    int minActual = arbolGeneros->genero;
    if (minHijos != -1 && (minHijos < minActual || minActual == -1)) {
        minActual = minHijos;
    }
    if (minHermanos != -1 && (minHermanos < minActual || minActual == -1)) {
        minActual = minHermanos;
    }

    return minActual;
}