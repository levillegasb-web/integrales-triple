#ifndef DENSIDADES_H
#define DENSIDADES_H

/*
 * Archivo de cabecera para funciones de densidad
 * Contiene los prototipos de las funciones que modelan
 * la distribucion de masa en el espacio tridimensional
 */

/*
 * Densidad uniforme: rho(x, y, z) = 1
 * Representa un material con distribucion de masa homogenea.
 * Se usa en cuerpos solidos de composicion uniforme como
 * piezas metalicas o bloques de concreto.
 */
double rho_uniforme(double px, double py, double pz);

/*
 * Densidad con variacion lineal: rho(x, y, z) = k1*x + k2*y + k3*z
 * Modela materiales donde la densidad cambia proporcionalmente
 * a la posicion. Ejemplos: depositos geologicos estratificados
 * o mezclas con gradiente de concentracion.
 * Coeficientes k1, k2, k3: factores de proporcionalidad
 */
double rho_lineal(double px, double py, double pz, double k1, double k2, double k3);

/*
 * Densidad tipo gaussiana: rho(x, y, z) = exp(-(x^2 + y^2 + z^2))
 * Describe una concentracion de masa maxima en el origen
 * que disminuye rapidamente hacia el exterior.
 * Aplicaciones: modelado de nubes moleculares, distribuciones
 * de carga electrica o campos de temperatura.
 */
double rho_gaussiana(double px, double py, double pz);

/*
 * Definicion de tipo para puntero a funcion de densidad
 * Permite pasar funciones como argumentos a los integradores
 */
typedef double (*PtrFuncDensidad)(double, double, double);

#endif
