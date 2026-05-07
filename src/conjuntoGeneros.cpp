#include "../include/conjuntoGeneros.h"

struct rep_conjuntogeneros{
    bool * presente;   // puntero a un array dinámico guarda la cantidad de veces que aparece id
    int tope;         // cantidad actual de géneros
    int capacidad;    // tamaño máximo (lo que antes era MAX_GENEROS)
};                 // cantidad de géneros presentes




TConjuntoGeneros crearTConjuntoGeneros(int cantMax){
  TConjuntoGeneros c = new rep_conjuntogeneros;
    c->presente = new bool[cantMax]; // array dinámico
    for (int i = 0; i < cantMax; i++)
        c->presente[i] = false;         // inicialmente vacío

    c->tope = 0;
    c->capacidad = cantMax;;

    return c;
}

bool esVacioTConjuntoGeneros(TConjuntoGeneros c){
  return (c->tope == 0);
}

void insertarTConjuntoGeneros(TConjuntoGeneros &c, int id){

    if (id >= 0 && id < c->capacidad && !c->presente[id] && c->tope < c->capacidad) {
        c->presente[id] = true;
        c->tope++;
    }
}

void imprimirTConjuntoGeneros(TConjuntoGeneros c){
  int i = 0;
  while (i < c->capacidad && !c->presente[i]){
    i++;
  }

  if (i < c->capacidad) {
        printf("%d", i);
        i++;
        // Imprimir los demás
        for (; i < c->capacidad; i++) {
            if (c->presente[i])
                printf(" %d", i);
        }
    }

    printf("\n");


}

void borrarDeTConjuntoGeneros(TConjuntoGeneros &c, int id){

    if (c == NULL) return;                // seguridad
    if (id < 0 || id >= c->capacidad) return; // fuera de rango

    if (c->presente[id]) {                // si está presente
        c->presente[id] = false;          // lo borramos
        c->tope--;                        // decrementamos el contador
    }

}

bool perteneceTConjuntoGeneros(TConjuntoGeneros c, int id){
    if (c == NULL) return false;                  // seguridad
    if (id < 0 || id >= c->capacidad) return false; // fuera de rango
    return c->presente[id];
}




int cardinalTConjuntoGeneros(TConjuntoGeneros c){
  return c->tope;
}

int cantMaxTConjuntoGeneros(TConjuntoGeneros c){
  return c->capacidad;
}


void liberarTConjuntoGeneros(TConjuntoGeneros &c){
  if (c == NULL) return;
  delete[] c->presente;  // liberar el array dinámico
  delete c;              // liberar la estructura
  c = NULL;

}


TConjuntoGeneros unionTConjuntoGeneros(TConjuntoGeneros c1, TConjuntoGeneros c2){

  int maximo = (c1->capacidad >= c2->capacidad) ? c1->capacidad : c2->capacidad;
  TConjuntoGeneros union_c= crearTConjuntoGeneros(maximo);


  for (int i=0; i < c1->capacidad; i++){
    union_c -> presente[i] = c1-> presente[i];
    union_c->tope ++;
  }
  for (int i=0; i < c2->capacidad; i++){
    if (c2->presente[i] && !union_c->presente[i]) {
    union_c->presente[i] = true;
    union_c->tope++;
    }
  }
  return union_c;
}

TConjuntoGeneros interseccionTConjuntoGeneros(TConjuntoGeneros c1, TConjuntoGeneros c2){
  int minimo = (c1->capacidad <= c2->capacidad) ? c1->capacidad : c2->capacidad;
  TConjuntoGeneros interseccion_c= crearTConjuntoGeneros(minimo);

  for (int i = 0; i < minimo; i++) {
        if (c1->presente[i] && c2->presente[i]) {
            interseccion_c->presente[i] = true;
            interseccion_c->tope++;
        }
  }


  return interseccion_c;
}

TConjuntoGeneros diferenciaTConjuntoGeneros(TConjuntoGeneros c1, TConjuntoGeneros c2){
  TConjuntoGeneros interseccion_c= interseccionTConjuntoGeneros(c1,c2);

  TConjuntoGeneros diferencia_c=crearTConjuntoGeneros(c1->capacidad);

  for (int i = 0; i< c1->capacidad ;i++){
    if (c1->presente[i] && c1->presente[i] != interseccion_c->presente[i]){
      diferencia_c ->presente[i] = c1->presente[i];
      diferencia_c -> tope++;
    }
  }


  liberarTConjuntoGeneros(interseccion_c);
  return diferencia_c;
}
