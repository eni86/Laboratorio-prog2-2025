
#include "../include/reserva.h"

struct rep_reserva {
  TLibro libro;
  TSocio socio;
};

TReserva crearTReserva(TSocio socio, TLibro libro){
  TReserva reserva = new rep_reserva;
  reserva->libro = libro;
  reserva->socio = socio;

  return reserva;
}

void imprimirTReserva(TReserva reserva){

  printf("Reserva de libro %s por %s %s.\n",tituloTLibro(reserva->libro),nombreTSocio(reserva->socio),
         apellidoTSocio(reserva->socio));
}

void liberarTReserva(TReserva &reserva){
  liberarTLibro(reserva->libro);
  liberarTSocio(reserva->socio);
  delete reserva;
  reserva = NULL;
}

TSocio socioTReserva(TReserva reserva){
  return reserva->socio;
}

TLibro libroTReserva(TReserva reserva){
  return reserva->libro;
}

TReserva copiarTReserva(TReserva reserva){
  TReserva copia = new rep_reserva;
  copia->libro = copiarTLibro(reserva->libro);
  copia->socio = copiarTSocio(reserva->socio);
  return copia;
}

void liberarTReservaSoloEstructura(TReserva &reserva) {
  if (reserva != NULL) {
  reserva->libro = NULL; // No libera el libro
  reserva->socio = NULL; // No libera el socio
  }
  delete reserva;
  reserva = NULL;
}
