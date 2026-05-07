#include "../include/socio.h"

struct rep_socio {
    int ci;
    char nombre[MAX_NOMBRE_SOCIO];
    char apellido[MAX_APELLIDO_SOCIO];
    TFecha fechaAltaSocio;
    int generosFavoritos [MAX_GENEROS_FAVORITOS];
    int gFTope;
//    char cadGenerosFavoritos[600]
    nat rango;
};
 
TSocio crearTSocio(int ci, const char nombre[MAX_NOMBRE_SOCIO], const char apellido[MAX_APELLIDO_SOCIO], nat diaAlta, nat mesAlta, nat anioAlta, nat rango){
    TSocio nuevoSocio = new rep_socio;
    nuevoSocio->ci = ci;
    strcpy(nuevoSocio->nombre, nombre);
    strcpy(nuevoSocio->apellido, apellido);
    nuevoSocio->fechaAltaSocio = crearTFecha(diaAlta,mesAlta,anioAlta);
    nuevoSocio->gFTope =0;
    nuevoSocio->rango = rango;
//    nuevoSocio->cadGenerosFavoritos[0] = "\0";
    return nuevoSocio;
}

void imprimirTSocio(TSocio socio){
    if (socio != NULL){
    printf("Socio %d: %s %s\n", ciTSocio(socio),nombreTSocio(socio),apellidoTSocio(socio));
    printf("Fecha de alta: ");
    imprimirTFecha(fechaAltaTSocio(socio));
    printf("Géneros favoritos: ");
    for (int i = 0; i < socio->gFTope; i++) {
        printf("%d", socio->generosFavoritos[i]);
        //if (i < socio->gFTope - 1) {
            printf(" ");
        //}
    }

    printf("\n");
    }else{
        printf("Socio es vacio\n");
    }
/* Requisitos específicos de la implementación solicitada: */
}

void liberarTSocio(TSocio &socio){
    if (socio != NULL) {
        liberarTFecha(socio->fechaAltaSocio);
        delete socio;
        socio = NULL;
    }
}

int ciTSocio(TSocio socio){
    return socio->ci;
}

nat rangoTSocio(TSocio socio) {
  return socio->rango;
}
char* nombreTSocio(TSocio socio){
    return socio->nombre;
}

char* apellidoTSocio(TSocio socio){
    return socio->apellido;
}

TFecha fechaAltaTSocio(TSocio socio){
    return socio->fechaAltaSocio;
}

void agregarGeneroFavoritoTSocio(TSocio &socio, int idGenero){
    if ( !tieneGeneroFavoritoTSocio(socio, idGenero) && socio->gFTope < MAX_GENEROS_FAVORITOS){
        socio->generosFavoritos[socio->gFTope]=idGenero;
        socio->gFTope ++;
    }
}

bool tieneGeneroFavoritoTSocio(TSocio socio, int idGenero){
    for (int i=0;i< socio ->gFTope;i++){
        if (socio -> generosFavoritos[i]==idGenero){
            return true;
        }
    }
    return false;
}

int cantidadGenerosFavoritosTSocio(TSocio socio){
    return socio->gFTope;
}

TSocio copiarTSocio(TSocio socio){
    TSocio copia = new rep_socio;
    copia->ci = socio->ci;
    strncpy(copia->nombre, socio->nombre, sizeof(copia->nombre)-1);
           copia->nombre[sizeof(copia->nombre)-1] = '\0';
    strncpy(copia->apellido, socio->apellido, sizeof(copia->apellido)-1);
        copia->apellido[sizeof(copia->apellido)-1] = '\0';;
    copia->fechaAltaSocio=copiarTFecha(socio->fechaAltaSocio);
    for (int i=0;i < socio->gFTope;i++){
        copia->generosFavoritos[i] = socio->generosFavoritos[i];
    }
    copia->gFTope = socio->gFTope;
    copia->rango = socio->rango;
    return copia;
}
