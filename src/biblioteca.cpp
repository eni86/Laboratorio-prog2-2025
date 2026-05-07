#include "../include/biblioteca.h"
#include <assert.h>

struct rep_biblioteca {
  TABBLibros libros;
  TLSESocios socios;
  TLDEPrestamos prestamos;
  TColaReservas reservas;
  TAGGeneros generos;
};

TBiblioteca crearTBiblioteca(){
  TBiblioteca nueva = new rep_biblioteca;
  nueva->libros = crearTABBLibrosVacio();
  nueva->socios = crearTLSESociosVacia();
  nueva->prestamos = crearTLDEPrestamosVacia();
  nueva->reservas = crearTColaReservas();
  nueva->generos = crearTAGGeneros();
  return nueva;
}

void agregarLibroTBiblioteca(TBiblioteca biblioteca, TLibro libro){
  insertarLibroTABBLibros(biblioteca->libros, libro);
}

void agregarSocioTBiblioteca(TBiblioteca biblioteca, TSocio socio){
  insertarTLSESocios(biblioteca->socios, socio);
}

void prestarLibroTBiblioteca(TBiblioteca biblioteca, int ciSocio, int isbnLibro, TFecha fechaPrestamo){
  /// Obtiene socio y libro
    TSocio socio = obtenerSocioTLSESocios(biblioteca->socios, ciSocio);
    TLibro libro = obtenerLibroTABBLibros(biblioteca->libros, isbnLibro);

    // Verifica que todo exista y que el libro esté disponible
    if (socio != NULL && libro != NULL && disponibleLibroTBiblioteca(biblioteca, isbnLibro)) {
        // Crea un nuevo préstamo dinámico
        TPrestamo prestamo = crearTPrestamo(socio, libro, fechaPrestamo);

        // Inserta en la TLDE de préstamos
        insertarTLDEPrestamos(biblioteca->prestamos, prestamo);
  } 
}

//funcion auxiliar para verificar si hay un prestamo activo de un libro
bool buscarPrestamoActivo(TLDEPrestamos prestamos, int isbnLibro) {
    int n = cantidadTLDEPrestamos(prestamos);
    for (int i = 1; i <= n; i++) {
        TPrestamo p = obtenerNesimoTLDEPrestamos(prestamos, i);
        if (isbnTLibro(libroTPrestamo(p)) == isbnLibro &&
            fechaDevolucionTPrestamo(p) == NULL) {
            
            return true;
        }
        
    }
    return false;
}

bool disponibleLibroTBiblioteca(TBiblioteca biblioteca, int isbnLibro){
    // Primero, verifica que el libro exista
    if (!existeLibroTABBLibros(biblioteca->libros, isbnLibro)) {
        return false; // El libro no existe en la biblioteca
    }else{
        // Verifica si hay un préstamo activo para ese libro
        return !buscarPrestamoActivo(biblioteca->prestamos, isbnLibro);
    }
}

void reservarLibroTBiblioteca(TBiblioteca biblioteca, int ciSocio, int isbnLibro){
  if (existeLibroTABBLibros(biblioteca->libros, isbnLibro)){
    

    TSocio socio = obtenerSocioTLSESocios(biblioteca->socios, ciSocio);
    TLibro libro = obtenerLibroTABBLibros(biblioteca->libros, isbnLibro);

    if (socio != NULL && libro != NULL) {
        // Crea una nueva reserva
        TReserva reserva = crearTReserva(socio, libro);

        // Inserta la reserva en la cola
        encolarTColaReservas(biblioteca->reservas, reserva);
    }
  }
}

void devolverLibroTBiblioteca(TBiblioteca biblioteca, int ciSocio, int isbnLibro, TFecha fechaPrestamo, TFecha fechaDevolucion){
    if(biblioteca != NULL && biblioteca->prestamos != NULL) {
        
      bool esta=false;
      int i =1;
      int n = cantidadTLDEPrestamos(biblioteca->prestamos);
      while( i <= n && !esta){
          TPrestamo p = obtenerNesimoTLDEPrestamos(biblioteca->prestamos, i);

        // Verificamos coincidencia de libro, socio y fecha de préstamo, y que aún no se haya devuelto
          if (isbnTLibro(libroTPrestamo(p)) == isbnLibro &&
            ciTSocio(socioTPrestamo(p)) == ciSocio &&
            fechaDevolucionTPrestamo(p) == NULL) {

            // Actualizamos la fecha de devolución usando la función pública
            actualizarFechaDevolucionTPrestamo(p, fechaDevolucion);
            esta=true; // Terminamos apenas actualizamos
          }
        i++;
      }
    }
}

void imprimirSociosTBiblioteca(TBiblioteca biblioteca){
  imprimirTLSESocios(biblioteca->socios);
}

void imprimirLibrosTBiblioteca(TBiblioteca biblioteca){
  imprimirTABBLibros(biblioteca->libros);
}

void imprimirReservasTBiblioteca(TBiblioteca biblioteca){
  imprimirTColaReservas(biblioteca->reservas);
}

void imprimirPrestamosTBiblioteca(TBiblioteca biblioteca){
  imprimirTLDEPrestamos(biblioteca->prestamos);
}

void agregarGeneroABiblioteca(TBiblioteca biblioteca, int idGeneroPadre, int idGenero, const char nombreGenero[MAX_NOMBRE]) {
  insertarGeneroTAGGeneros(biblioteca->generos, idGeneroPadre, idGenero, nombreGenero);
}




TABBLibros obtenerLibrosDeGenero(TBiblioteca biblioteca, int idGenero) {
  
  if (existeGeneroTAGGeneros(biblioteca->generos, idGenero)){
        

    TABBLibros resultado = crearTABBLibrosVacio();
    TConjuntoGeneros generosRelacionados = obtenerConjuntoGeneros(biblioteca->generos, idGenero); 
    for (int i = 1; i <= cantidadTABBLibros(biblioteca->libros); i++) {
        TLibro libro = obtenerNesimoLibroTABBLibros(biblioteca->libros, i);
        int generoLibro = idGeneroTLibro(libro);
        if (perteneceTConjuntoGeneros(generosRelacionados, generoLibro)) {
            insertarLibroTABBLibros(resultado, copiarTLibro(libro));
        }
    }
    
    liberarTConjuntoGeneros(generosRelacionados);

    return resultado;

  }
  else {
    return crearTABBLibrosVacio();
  }
}

void liberarTBiblioteca(TBiblioteca &biblioteca) {
  liberarTAGGeneros(biblioteca->generos);
  liberarTABBLibros(biblioteca->libros);
  liberarTLSESocios(biblioteca->socios);
  liberarTLDEPrestamosSoloEstructura(biblioteca->prestamos);
  liberarTColaReservasSoloEstructura(biblioteca->reservas);
  
  delete biblioteca;
  biblioteca = NULL;
}
