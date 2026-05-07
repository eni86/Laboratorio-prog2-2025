#include "../include/libro.h"

struct rep_libro {
    int isbn;
    char tituloL[MAX_TITULO];
    char nombreAutor[MAX_NOMBRE_AUTOR];
    char apellidoAutor[MAX_APELLIDO_AUTOR];
    char descripcion[MAX_DESCRIPCION];
    int idGeneroLibro;
    TFecha fechaEdicion;
};

// Crea y retorna un elemento de tipo TLibro con los valores dados
TLibro crearTLibro(int isbn, const char titulo[MAX_TITULO], const char nombreAutor[MAX_NOMBRE_AUTOR], const char apellidoAutor[MAX_APELLIDO_AUTOR], const char descripcion[MAX_DESCRIPCION], int idGeneroLibro, TFecha fechaEdicion){
    TLibro nuevoLibro = new rep_libro;
    strcpy(nuevoLibro->tituloL, titulo);
    nuevoLibro->isbn = isbn;
    strcpy(nuevoLibro->nombreAutor, nombreAutor);
    strcpy(nuevoLibro->apellidoAutor, apellidoAutor);
    strcpy(nuevoLibro->descripcion, descripcion);
    nuevoLibro->idGeneroLibro = idGeneroLibro;
    nuevoLibro->fechaEdicion = fechaEdicion;
    return nuevoLibro;

}

// Libera la memoria asignada para el libro 'l'
// Debe liberar también la memoria de la fecha asociada
void liberarTLibro(TLibro &l){
    liberarTFecha(l->fechaEdicion);
    delete l;
    l = NULL;
}

// Retorna el isbn del libro 'l'
int isbnTLibro(TLibro l){
    return l->isbn;
}

// Retorna el titulo del libro 'l'
// El titulo retornado comparte memoria con el parámetro. 
char* tituloTLibro(TLibro l){
    return l->tituloL;
}

// Retorna la descripción del libro 'l'
// La descripción retornada comparte memoria con el parámetro. 
char* descripcionTLibro(TLibro l){
    return l->descripcion;
}

// Retorna el nombre del autor del libro 'l'
// El nombre retornado comparte memoria con el parámetro. 
char* nombreAutorTLibro(TLibro l){
    return l->nombreAutor;
}

// Retorna el apellido del autor del libro 'l'
// El apellido retornado comparte memoria con el parámetro. 
char* apellidoAutorTLibro(TLibro l){
    return l->apellidoAutor;
}

// Retorna el id del género del libro 'l'
int idGeneroTLibro(TLibro l){
    return l->idGeneroLibro;
}

// Retorna la fecha de edición del libro 'l'.
// La fecha retornada comparte memoria con el parámetro. 
TFecha fechaEdicionTLibro(TLibro l){
    return l->fechaEdicion;
}

// Imprime la información del libro 'l' en el siguiente formato:
// Libro <isbn> 
// Título: <título>
// Autor: <nombre autor> <apellido autor>
// Descripción: <descripcion>
// Género: <id género>
// Fecha de edición: <fecha de edición>
void imprimirTLibro(TLibro l){
    printf("Libro %d\n",isbnTLibro(l));
    printf("Título: %s\n",tituloTLibro(l));
    printf("Autor: %s %s\n", nombreAutorTLibro(l), apellidoAutorTLibro(l));
    printf("Descripción: %s\n",descripcionTLibro(l));
    printf("Género: %d\n",idGeneroTLibro(l));
    TFecha f = fechaEdicionTLibro(l);
    printf("Fecha de edición: ");
    imprimirTFecha(f);
}

// Retorna una copia del libro 'l' que no comparte memoria con el parámetro.
TLibro copiarTLibro(TLibro l){
    TLibro copia =new rep_libro;
    copia->isbn = l->isbn;
    strcpy(copia->tituloL, l->tituloL);
    strcpy(copia->nombreAutor, l->nombreAutor);
    strcpy(copia->apellidoAutor, l->apellidoAutor);
    strcpy(copia->descripcion, l->descripcion);
    copia->idGeneroLibro = l->idGeneroLibro;
    copia->fechaEdicion = copiarTFecha(fechaEdicionTLibro(l));

    return copia;
}
