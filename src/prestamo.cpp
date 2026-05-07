
#include "../include/prestamo.h"

struct rep_prestamo {
   TSocio socio;        // socio que solicita el préstamo
   TLibro libro;        // libro prestado
   TFecha fechaRetiro;  // fecha de retiro
   TFecha fechaDevolucion; //fecha de devolucion
   struct rep_prestamo* siguiente; // puntero al siguiente nodo
};

TPrestamo crearTPrestamo(TSocio socio, TLibro libro, TFecha fechaRetiro){
  TPrestamo nuevoPrestamo = new rep_prestamo;
  nuevoPrestamo->socio = socio;
  nuevoPrestamo->libro = libro;
  nuevoPrestamo->fechaRetiro = fechaRetiro;
  nuevoPrestamo->fechaDevolucion = NULL;
  nuevoPrestamo->siguiente = NULL;
  return nuevoPrestamo;
}
 
void imprimirTPrestamo(TPrestamo prestamo){
   printf("Préstamo de libro %s a %s %s.\n",tituloTLibro(libroTPrestamo(prestamo)),nombreTSocio(socioTPrestamo(prestamo)),apellidoTSocio(socioTPrestamo(prestamo)));
   imprimirTFecha(fechaRetiroTPrestamo(prestamo));
   if(!fueRetornadoTPrestamo(prestamo)){
     printf("No retornado\n");
  }else{
    imprimirTFecha(fechaDevolucionTPrestamo(prestamo));
  }
//
}

void liberarTPrestamo(TPrestamo &prestamo){
  liberarTFecha(prestamo->fechaRetiro);
  liberarTFecha(prestamo->fechaDevolucion);
  liberarTLibro(prestamo->libro);
  liberarTSocio(prestamo->socio);
  delete prestamo;
  prestamo = NULL;
}

TSocio socioTPrestamo(TPrestamo prestamo){
  return prestamo->socio;
}
 
TFecha fechaRetiroTPrestamo(TPrestamo prestamo){
  return prestamo->fechaRetiro;
}

TFecha fechaDevolucionTPrestamo(TPrestamo prestamo){
  return prestamo->fechaDevolucion;
}

TLibro libroTPrestamo(TPrestamo prestamo){
  return prestamo->libro;
}

bool fueRetornadoTPrestamo(TPrestamo prestamo){
  return prestamo->fechaDevolucion != NULL;
}

void actualizarFechaDevolucionTPrestamo(TPrestamo prestamo, TFecha fechaDevolucion){
    
  prestamo->fechaDevolucion = fechaDevolucion;
}

TPrestamo copiarTPrestamo(TPrestamo prestamo){
  TPrestamo copia = new rep_prestamo;
  copia->socio = copiarTSocio(prestamo->socio);
  copia->libro = copiarTLibro(prestamo->libro);
  copia->fechaRetiro = copiarTFecha(prestamo->fechaRetiro);
  if (prestamo->fechaDevolucion != NULL){
    copia->fechaDevolucion = copiarTFecha(prestamo->fechaDevolucion);
  }else{
    copia->fechaDevolucion = NULL;
  }


  copia->siguiente = prestamo->siguiente;
  return copia;
}

void liberarTPrestamoSoloEstructura(TPrestamo &prestamo){
  if (prestamo != NULL) {
        if (prestamo->fechaRetiro != NULL) liberarTFecha(prestamo->fechaRetiro);
        if (prestamo->fechaDevolucion != NULL) liberarTFecha(prestamo->fechaDevolucion);
        prestamo->libro = NULL; // No libera el libro
        prestamo->socio = NULL; // No libera el socio
        delete prestamo;      // Libera la memoria del préstamo
        prestamo = NULL;      // Evita puntero colgante
    }
}
