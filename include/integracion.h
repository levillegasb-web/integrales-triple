#ifndef INTEGRACION_H
#define INTEGRACION_H

#include "densidades.h"

/*
 * Modulo para aproximacion numerica de integrales triples
 * Proporciona metodos para calcular integrales del tipo
 * I = integral triple de f(x,y,z) sobre una region V
 */

/*
 * Estructura que define el dominio de integracion
 * Representa un paralelepipedo rectangular en R^3
 */
typedef struct {
    double x0, x1;
    double y0, y1;
    double z0, z1;
} DominioIntegracion;

/*
 * Estructura para almacenar resultados del calculo
 * Incluye masa, coordenadas del centroide y tiempo
 */
typedef struct {
    double masa_total;
    double cx;
    double cy;
    double cz;
    double duracion;
} DatosCentroMasa;

/*
 * Aproximacion por sumas de Riemann
 * Particiona el dominio en nx * ny * nz celdas
 * y evalua la funcion en el punto medio de cada celda
 *
 * Argumentos:
 *   f: funcion integrando
 *   dom: limites del dominio
 *   nx, ny, nz: particiones por eje
 *
 * Devuelve: aproximacion de la integral
 */
double integrar_riemann(PtrFuncDensidad f, DominioIntegracion dom,
                        int nx, int ny, int nz);

/*
 * Aproximacion por metodo estocastico (Monte Carlo)
 * Muestrea n_puntos aleatorios en el dominio
 * y calcula la integral como promedio por volumen
 *
 * Argumentos:
 *   f: funcion integrando
 *   dom: limites del dominio
 *   n_puntos: cantidad de muestras
 *
 * Devuelve: aproximacion de la integral
 */
double integrar_montecarlo(PtrFuncDensidad f, DominioIntegracion dom, int n_puntos);

/*
 * Obtiene masa y centroide usando Riemann
 *
 * Argumentos:
 *   f: funcion de densidad
 *   dom: region de integracion
 *   nx, ny, nz: numero de divisiones
 *
 * Devuelve: estructura con los resultados
 */
DatosCentroMasa obtener_centroide_riemann(PtrFuncDensidad f,
                                          DominioIntegracion dom,
                                          int nx, int ny, int nz);

/*
 * Obtiene masa y centroide usando Monte Carlo
 *
 * Argumentos:
 *   f: funcion de densidad
 *   dom: region de integracion
 *   n_puntos: muestras aleatorias
 *
 * Devuelve: estructura con los resultados
 */
DatosCentroMasa obtener_centroide_montecarlo(PtrFuncDensidad f,
                                              DominioIntegracion dom,
                                              int n_puntos);

/*
 * Calcula el volumen del dominio rectangular
 */
double volumen_dominio(DominioIntegracion dom);

/*
 * Configura el generador de numeros aleatorios
 * Usa el reloj del sistema como semilla
 */
void configurar_aleatorio(void);

#endif
