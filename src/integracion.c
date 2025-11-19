#include <stdlib.h>
#include <time.h>
#include "../include/integracion.h"

/*
 * Implementacion de algoritmos de integracion numerica
 */

double volumen_dominio(DominioIntegracion dom) {
    /*
     * Volumen del paralelepipedo = largo * ancho * alto
     */
    double largo = dom.x1 - dom.x0;
    double ancho = dom.y1 - dom.y0;
    double alto = dom.z1 - dom.z0;
    return largo * ancho * alto;
}

void configurar_aleatorio(void) {
    /*
     * Inicializa rand() con tiempo actual
     * Genera secuencias distintas cada vez
     */
    srand((unsigned int)time(NULL));
}

static double valor_aleatorio(double minimo, double maximo) {
    /*
     * Retorna un valor uniformemente distribuido en [minimo, maximo]
     */
    double fraccion = (double)rand() / (double)RAND_MAX;
    return minimo + fraccion * (maximo - minimo);
}

double integrar_riemann(PtrFuncDensidad f, DominioIntegracion dom,
                        int nx, int ny, int nz) {
    /*
     * Suma de Riemann con evaluacion en puntos centrales
     */

    double hx = (dom.x1 - dom.x0) / nx;
    double hy = (dom.y1 - dom.y0) / ny;
    double hz = (dom.z1 - dom.z0) / nz;
    double delta_vol = hx * hy * hz;

    double acumulador = 0.0;
    int ix, iy, iz;
    double px, py, pz;

    for (ix = 0; ix < nx; ix++) {
        px = dom.x0 + (ix + 0.5) * hx;

        for (iy = 0; iy < ny; iy++) {
            py = dom.y0 + (iy + 0.5) * hy;

            for (iz = 0; iz < nz; iz++) {
                pz = dom.z0 + (iz + 0.5) * hz;

                acumulador += f(px, py, pz);
            }
        }
    }

    return acumulador * delta_vol;
}

double integrar_montecarlo(PtrFuncDensidad f, DominioIntegracion dom, int n_puntos) {
    /*
     * Estimacion estocastica de la integral
     * I = V * promedio(f)
     */

    double vol = volumen_dominio(dom);
    double acumulador = 0.0;
    int idx;
    double px, py, pz;

    for (idx = 0; idx < n_puntos; idx++) {
        px = valor_aleatorio(dom.x0, dom.x1);
        py = valor_aleatorio(dom.y0, dom.y1);
        pz = valor_aleatorio(dom.z0, dom.z1);

        acumulador += f(px, py, pz);
    }

    return vol * acumulador / n_puntos;
}

DatosCentroMasa obtener_centroide_riemann(PtrFuncDensidad f,
                                          DominioIntegracion dom,
                                          int nx, int ny, int nz) {
    /*
     * Calcula las cuatro integrales necesarias con Riemann
     */

    clock_t t_inicio = clock();
    DatosCentroMasa datos;

    double hx = (dom.x1 - dom.x0) / nx;
    double hy = (dom.y1 - dom.y0) / ny;
    double hz = (dom.z1 - dom.z0) / nz;
    double delta_vol = hx * hy * hz;

    double sum_m = 0.0;
    double sum_mx = 0.0;
    double sum_my = 0.0;
    double sum_mz = 0.0;

    int ix, iy, iz;
    double px, py, pz, densidad;

    for (ix = 0; ix < nx; ix++) {
        px = dom.x0 + (ix + 0.5) * hx;

        for (iy = 0; iy < ny; iy++) {
            py = dom.y0 + (iy + 0.5) * hy;

            for (iz = 0; iz < nz; iz++) {
                pz = dom.z0 + (iz + 0.5) * hz;

                densidad = f(px, py, pz);
                sum_m += densidad;
                sum_mx += px * densidad;
                sum_my += py * densidad;
                sum_mz += pz * densidad;
            }
        }
    }

    datos.masa_total = sum_m * delta_vol;

    if (datos.masa_total > 0.0) {
        datos.cx = (sum_mx * delta_vol) / datos.masa_total;
        datos.cy = (sum_my * delta_vol) / datos.masa_total;
        datos.cz = (sum_mz * delta_vol) / datos.masa_total;
    } else {
        datos.cx = 0.0;
        datos.cy = 0.0;
        datos.cz = 0.0;
    }

    clock_t t_fin = clock();
    datos.duracion = (double)(t_fin - t_inicio) / CLOCKS_PER_SEC;

    return datos;
}

DatosCentroMasa obtener_centroide_montecarlo(PtrFuncDensidad f,
                                              DominioIntegracion dom,
                                              int n_puntos) {
    /*
     * Estimacion del centroide por muestreo aleatorio
     */

    clock_t t_inicio = clock();
    DatosCentroMasa datos;

    double vol = volumen_dominio(dom);

    double sum_m = 0.0;
    double sum_mx = 0.0;
    double sum_my = 0.0;
    double sum_mz = 0.0;

    int idx;
    double px, py, pz, densidad;

    for (idx = 0; idx < n_puntos; idx++) {
        px = valor_aleatorio(dom.x0, dom.x1);
        py = valor_aleatorio(dom.y0, dom.y1);
        pz = valor_aleatorio(dom.z0, dom.z1);

        densidad = f(px, py, pz);
        sum_m += densidad;
        sum_mx += px * densidad;
        sum_my += py * densidad;
        sum_mz += pz * densidad;
    }

    datos.masa_total = vol * sum_m / n_puntos;

    if (sum_m > 0.0) {
        datos.cx = sum_mx / sum_m;
        datos.cy = sum_my / sum_m;
        datos.cz = sum_mz / sum_m;
    } else {
        datos.cx = 0.0;
        datos.cy = 0.0;
        datos.cz = 0.0;
    }

    clock_t t_fin = clock();
    datos.duracion = (double)(t_fin - t_inicio) / CLOCKS_PER_SEC;

    return datos;
}
