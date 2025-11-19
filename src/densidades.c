#include <math.h>
#include "../include/densidades.h"

/*
 * Implementacion de modelos de densidad para cuerpos solidos
 */

double rho_uniforme(double px, double py, double pz) {
    /*
     * Densidad constante igual a 1 en todo el dominio
     * El volumen del solido es igual a su masa
     */
    (void)px;
    (void)py;
    (void)pz;
    return 1.0;
}

double rho_lineal(double px, double py, double pz, double k1, double k2, double k3) {
    /*
     * Densidad proporcional a las coordenadas
     * Resultado: k1*px + k2*py + k3*pz
     */
    return k1 * px + k2 * py + k3 * pz;
}

double rho_gaussiana(double px, double py, double pz) {
    /*
     * Densidad que decae exponencialmente desde el origen
     * Formula: exp(-(px^2 + py^2 + pz^2))
     */
    double distancia_cuadrada = px * px + py * py + pz * pz;
    return exp(-distancia_cuadrada);
}
