
#include "../include/lseSocios.h"

struct rep_lseSocios {
	TSocio socio;
	struct rep_lseSocios* siguiente;
};

TLSESocios crearTLSESociosVacia(){
    return NULL;
}

bool esVaciaTLSESocios(TLSESocios lseSocios){
	 return (lseSocios ==NULL);
}

void imprimirTLSESocios(TLSESocios lseSocios){
	printf("Lista de Socios:\n");
	TLSESocios actual = lseSocios;
	while (!esVaciaTLSESocios(actual)){
		imprimirTSocio(actual->socio);
		actual = actual -> siguiente;
	}

}

void liberarTLSESocios(TLSESocios &lseSocios){
	TLSESocios actual = lseSocios;
	while (!esVaciaTLSESocios(actual)){
		TLSESocios siguiente = actual->siguiente;
        liberarTSocio(actual->socio);
        delete actual;
        actual = siguiente;
	}
	lseSocios = NULL;
}

void insertarTLSESocios(TLSESocios &lseSocios, TSocio socio){
    TLSESocios nuevo = new rep_lseSocios;
    nuevo->socio = socio;
    nuevo->siguiente = NULL;

    // Lista vacía o insertar al inicio
    if (lseSocios == NULL || compararTFechas(fechaAltaTSocio(socio), fechaAltaTSocio(lseSocios->socio)) < 0) {
        nuevo->siguiente = lseSocios;
        lseSocios = nuevo;
        return;
    }

    // Recorrer la lista para encontrar la posición
    TLSESocios actual = lseSocios;
    while (actual->siguiente != NULL &&
           compararTFechas(fechaAltaTSocio(actual->siguiente->socio), fechaAltaTSocio(socio)) <= 0) {
        actual = actual->siguiente;
    }

    // Insertar después de 'actual'
    nuevo->siguiente = actual->siguiente;
    actual->siguiente = nuevo;
}

bool existeSocioTLSESocios(TLSESocios lseSocios, int ci){
	bool esta = false;
	TLSESocios actual = lseSocios;
    while (!esta && actual != NULL) {
         if (ciTSocio(actual->socio) == ci){
			 esta = true;
		}else{
			actual = actual->siguiente;
	   }

	}
	return esta;
}

TSocio obtenerSocioTLSESocios(TLSESocios lseSocios, int ci){
    TLSESocios actual = lseSocios;
    while (actual != NULL){
        if (ciTSocio(actual->socio) == ci){
            return actual->socio;
        }
        actual = actual->siguiente;
    }
    return NULL; // si no encontró socio
}

TSocio obtenerNesimoTLSESocios(TLSESocios lseSocios, int n){
    int contador = 1; // si numeración empieza en 1
    TLSESocios actual = lseSocios;
    while (actual != NULL && contador < n){
        contador++;
        actual = actual->siguiente;
    }
    if (actual != NULL){
        return actual->socio;
    } else {
        return NULL; // si n es mayor a la cantidad de socios
    }
}

nat cantidadTLSESocios(TLSESocios lseSocios){
	int contador = 0;
	TLSESocios actual = lseSocios;
	while ( actual !=NULL){
		contador++;
		actual = actual->siguiente;
	}
	return contador;
}

void removerSocioTLSESocios(TLSESocios &lseSocios, int ci){
    if (esVaciaTLSESocios(lseSocios)) return; // lista vacía

    // Caso especial: borrar la cabeza
    if (ciTSocio(lseSocios->socio) == ci) {
        TLSESocios borrar = lseSocios;
        lseSocios = lseSocios->siguiente;
        liberarTSocio(borrar->socio);
        delete borrar;
        return;
    }

    // Recorremos con dos punteros
    TLSESocios anterior = lseSocios;
    TLSESocios actual = lseSocios->siguiente;

    while (actual != NULL) {
        if (ciTSocio(actual->socio) == ci) {
            anterior->siguiente = actual->siguiente;
            liberarTSocio(actual->socio);
            delete actual;
            return; // ya borramos, podemos salir
        }
        anterior = actual;
        actual = actual->siguiente;
    }
}

