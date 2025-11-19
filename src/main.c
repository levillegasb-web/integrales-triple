#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "../include/densidades.h"
#include "../include/integracion.h"

/*
 * Programa para determinar propiedades inerciales de solidos
 * Calculo Vectorial - Universidad Nacional de Colombia
 */

/* Coeficientes para el modelo de densidad lineal */
static double factor_x = 1.0;
static double factor_y = 1.0;
static double factor_z = 1.0;

/*
 * Adaptador para densidad lineal con coeficientes globales
 */
static double rho_lineal_adaptada(double px, double py, double pz) {
    return rho_lineal(px, py, pz, factor_x, factor_y, factor_z);
}

/*
 * Imprime el encabezado del programa
 */
static void imprimir_encabezado(void) {
    printf("\n****************************************\n");
    printf("  PROPIEDADES INERCIALES DE SOLIDOS\n");
    printf("  Metodos de Integracion Numerica\n");
    printf("****************************************\n\n");
}

/*
 * Lee los limites del dominio desde teclado
 */
static DominioIntegracion leer_dominio(void) {
    DominioIntegracion d;

    printf("Especifique el dominio de integracion:\n");
    printf("  Limite inferior en x: ");
    scanf("%lf", &d.x0);
    printf("  Limite superior en x: ");
    scanf("%lf", &d.x1);
    printf("  Limite inferior en y: ");
    scanf("%lf", &d.y0);
    printf("  Limite superior en y: ");
    scanf("%lf", &d.y1);
    printf("  Limite inferior en z: ");
    scanf("%lf", &d.z0);
    printf("  Limite superior en z: ");
    scanf("%lf", &d.z1);

    return d;
}

/*
 * Solicita al usuario el algoritmo de integracion
 * Retorna 1 para Riemann, 2 para Monte Carlo
 */
static int leer_algoritmo(void) {
    int opcion;

    printf("\nElija el algoritmo de integracion:\n");
    printf("  1. Sumas de Riemann\n");
    printf("  2. Metodo de Monte Carlo\n");
    printf("Su eleccion: ");
    scanf("%d", &opcion);

    return opcion;
}

/*
 * Solicita el modelo de densidad
 * Retorna 1, 2 o 3 segun la opcion
 */
static int leer_modelo_densidad(void) {
    int modelo;

    printf("\nElija el modelo de densidad:\n");
    printf("  1. Uniforme: rho = 1\n");
    printf("  2. Variacion lineal: rho = k1*x + k2*y + k3*z\n");
    printf("  3. Decaimiento gaussiano: rho = exp(-(x^2 + y^2 + z^2))\n");
    printf("Su eleccion: ");
    scanf("%d", &modelo);

    if (modelo == 2) {
        printf("\nIndique los factores de proporcionalidad:\n");
        printf("  k1 (en x): ");
        scanf("%lf", &factor_x);
        printf("  k2 (en y): ");
        scanf("%lf", &factor_y);
        printf("  k3 (en z): ");
        scanf("%lf", &factor_z);
    }

    return modelo;
}

/*
 * Retorna el puntero a la funcion de densidad elegida
 */
static PtrFuncDensidad seleccionar_densidad(int modelo) {
    switch (modelo) {
        case 1:
            return rho_uniforme;
        case 2:
            return rho_lineal_adaptada;
        case 3:
            return rho_gaussiana;
        default:
            return rho_uniforme;
    }
}

/*
 * Retorna texto descriptivo del modelo
 */
static const char* texto_modelo(int modelo) {
    switch (modelo) {
        case 1:
            return "Uniforme";
        case 2:
            return "Lineal";
        case 3:
            return "Gaussiana";
        default:
            return "Indefinido";
    }
}

/*
 * Escribe los datos en archivo CSV
 */
static void exportar_datos(const char* algoritmo, const char* modelo,
                           int n1, int n2, int n3,
                           DatosCentroMasa info) {
    FILE* fp;
    int archivo_existe = 0;

    fp = fopen("resultados.csv", "r");
    if (fp != NULL) {
        archivo_existe = 1;
        fclose(fp);
    }

    fp = fopen("resultados.csv", "a");
    if (fp == NULL) {
        printf("No fue posible abrir el archivo de salida.\n");
        return;
    }

    if (!archivo_existe) {
        fprintf(fp, "Metodo,Densidad,Nx,Ny,Nz,M,x_bar,y_bar,z_bar,Tiempo\n");
    }

    fprintf(fp, "%s,%s,%d,%d,%d,%.6f,%.6f,%.6f,%.6f,%.6f\n",
            algoritmo, modelo, n1, n2, n3,
            info.masa_total, info.cx, info.cy, info.cz,
            info.duracion);

    fclose(fp);
    printf("\nDatos exportados a 'resultados.csv'\n");
}

/*
 * Presenta los resultados en pantalla
 */
static void presentar_resultados(DatosCentroMasa info) {
    printf("\n****************************************\n");
    printf("        RESULTADOS OBTENIDOS\n");
    printf("****************************************\n");
    printf("  Masa del solido (M):  %.6f\n", info.masa_total);
    printf("  Coordenadas del centroide:\n");
    printf("    cx:                 %.6f\n", info.cx);
    printf("    cy:                 %.6f\n", info.cy);
    printf("    cz:                 %.6f\n", info.cz);
    printf("  Tiempo de computo:    %.6f seg\n", info.duracion);
    printf("****************************************\n");
}

int main(void) {
    DominioIntegracion dominio;
    DatosCentroMasa info;
    PtrFuncDensidad func_rho;
    int algoritmo, modelo;
    int n1, n2, n3, n_muestras;

    configurar_aleatorio();

    imprimir_encabezado();
    dominio = leer_dominio();
    algoritmo = leer_algoritmo();
    modelo = leer_modelo_densidad();

    func_rho = seleccionar_densidad(modelo);

    if (algoritmo == 1) {
        printf("\nIndique las particiones por eje:\n");
        printf("  Particiones en x: ");
        scanf("%d", &n1);
        printf("  Particiones en y: ");
        scanf("%d", &n2);
        printf("  Particiones en z: ");
        scanf("%d", &n3);

        info = obtener_centroide_riemann(func_rho, dominio, n1, n2, n3);

        presentar_resultados(info);
        exportar_datos("Riemann", texto_modelo(modelo), n1, n2, n3, info);
    } else if (algoritmo == 2) {
        printf("\nCantidad de puntos de muestreo: ");
        scanf("%d", &n_muestras);

        n1 = n_muestras;
        n2 = n_muestras;
        n3 = n_muestras;

        info = obtener_centroide_montecarlo(func_rho, dominio, n_muestras);

        presentar_resultados(info);
        exportar_datos("MonteCarlo", texto_modelo(modelo), n1, n2, n3, info);
    } else {
        printf("Opcion no reconocida.\n");
        return 1;
    }

    return 0;
}
