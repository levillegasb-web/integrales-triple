# Propiedades Inerciales de Solidos mediante Integracion Triple

## Descripcion

Aplicacion en lenguaje C para determinar la masa y el centroide de cuerpos tridimensionales con densidad no uniforme, empleando tecnicas de integracion numerica.

## Organizacion del Proyecto

```
triple_integral_v2/
├── src/
│   ├── main.c          # Modulo principal
│   ├── integracion.c   # Algoritmos numericos
│   └── densidades.c    # Modelos de densidad
├── include/
│   ├── integracion.h   # Cabecera de integracion
│   └── densidades.h    # Cabecera de densidades
├── Makefile            # Script de compilacion
└── README.md           # Documentacion
```

## Instrucciones de Compilacion

Compilar el proyecto:

```bash
make
```

Eliminar archivos temporales:

```bash
make clean
```

Compilar y ejecutar:

```bash
make ejecutar
```

## Modo de Uso

El programa solicita:

1. Dominio de integracion (x0, x1, y0, y1, z0, z1)
2. Algoritmo numerico:
   - Sumas de Riemann
   - Monte Carlo
3. Modelo de densidad:
   - Uniforme: rho = 1
   - Lineal: rho = k1*x + k2*y + k3*z
   - Gaussiana: rho = exp(-(x^2 + y^2 + z^2))
4. Parametros del algoritmo

## Archivo de Salida

Los resultados se almacenan en `resultados.csv`:

```
Metodo, Densidad, Nx, Ny, Nz, M, x_bar, y_bar, z_bar, Tiempo
```

## Base Teorica

Masa del solido:

M = ∫∫∫ ρ(x, y, z) dV

Coordenadas del centroide:

cx = (1/M) ∫∫∫ x·ρ(x, y, z) dV
cy = (1/M) ∫∫∫ y·ρ(x, y, z) dV
cz = (1/M) ∫∫∫ z·ρ(x, y, z) dV

## Algoritmos Implementados

### Sumas de Riemann

Discretiza el dominio en nx × ny × nz celdas, evaluando en centros:

I ≈ Σ f(xi, yj, zk) · ΔV

### Monte Carlo

Muestrea n puntos aleatorios:

I ≈ V · (1/n) · Σ f(xi, yi, zi)

## Caso de Prueba

Para validar, usar densidad uniforme en el cubo [0,1]³:

- Masa teorica: M = 1
- Centroide teorico: (0.5, 0.5, 0.5)

## Dependencias

- Compilador GCC
- Libreria estandar de C

## Creditos

Universidad Nacional de Colombia
Departamento de Matematicas
Calculo Vectorial
