#include "../include/fecha.h"

struct rep_fecha {
    /************ Parte 2.1 ************/
    nat dia, mes, anio;

    /****** Fin de parte Parte 2.1 *****/
};

TFecha crearTFecha(nat dia, nat mes, nat anio) {
    TFecha nuevaFecha = new rep_fecha;
    /************ Parte 3.1 ************/
    nuevaFecha->dia = dia;
    nuevaFecha->mes = mes;
    nuevaFecha->anio = anio;


    /****** Fin de parte Parte 3.1 *****/
    return nuevaFecha;
}

void liberarTFecha(TFecha &fecha) {
    /************ Parte 3.3 ************/
    delete fecha;
    fecha = NULL;


    /****** Fin de parte Parte 3.3 *****/
}
void imprimirTFecha(TFecha fecha) {
    /************ Parte 3.5 ************/
    printf("%d/%d/%d\n", fecha->dia, fecha->mes, fecha->anio);


    /****** Fin de parte Parte 3.5 *****/
}

TFecha copiarTFecha(TFecha fecha) {
    TFecha copia = new rep_fecha;
    copia->dia = fecha->dia;
    copia->mes = fecha->mes;
    copia->anio = fecha->anio;
    return copia;
}

/************ Parte 3.9 ************/
/*Escriba el código a continuación */
/*Recuerde que las funciones auxiliares
  deben declararse antes de ser utilizadas*/
static nat diasMes(nat mes, nat anio){

    switch (mes) {
        case 1: case 3: case 5: case 7: case 8: case 10: case 12:
            return 31;
        case 4: case 6: case 9: case 11:
            return 30;
        case 2:{
            int esBisiesto = (anio % 4 == 0 && (anio % 100 != 0 || anio % 400 == 0));
            return esBisiesto ? 29 : 28;
        }
        default:
            return 0; // mes inválido
    }
}

void aumentarTFecha(TFecha &fecha, nat dias) {
    fecha->dia += dias;
    while (fecha->dia > diasMes(fecha->mes, fecha->anio)) {
        fecha->dia -= diasMes(fecha->mes, fecha->anio);
        fecha->mes++;
        if (fecha->mes > 12) {
            fecha->mes = 1;
            fecha->anio++;
        }
    }
}

/****** Fin de parte Parte 3.9 *****/

int compararTFechas(TFecha fecha1, TFecha fecha2) {
    int res = 0;
    /************ Parte 3.10 ************/
    /*Escriba el código a continuación */

    if (fecha1->anio > fecha2 ->anio){
        res = 1;
    }else{
        if (fecha1 -> anio < fecha2-> anio){
            res=-1;

        }else{
            if (fecha1 -> mes < fecha2-> mes){
                res = -1;
            }else{
                if (fecha1 -> mes > fecha2-> mes){
                    res = 1;
                }else{
                    if (fecha1 -> dia < fecha2-> dia){
                        res =-1;
                    }else{
                        if (fecha1 -> dia > fecha2-> dia){
                            res =1;
                        }
                    }
                }
            }
        }
    }


    /****** Fin de parte Parte 3.10 *****/
    return res;
}
