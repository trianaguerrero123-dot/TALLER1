#ifndef ARBOL_H
#define ARBOL_H

typedef struct Contenedor {
    int id;
    float peso;
    char puerto[50];
    int estado;
    struct Contenedor *izquierdo;
    struct Contenedor *derecho;
} Contenedor;

int buscarId(Contenedor *raiz, int id);
int generarId(Contenedor *raiz);
Contenedor *registrarContenedor(Contenedor *raiz, int id, float peso, const char *puerto, int estado);
Contenedor *buscarContenedor(Contenedor *raiz, int id);
int actualizarEstado(Contenedor *raiz, int id, int estado);
void preorden(Contenedor *raiz);
void inorden(Contenedor *raiz);
void postorden(Contenedor *raiz);
int contarContenedores(Contenedor *raiz);
float calcularPesoTotal(Contenedor *raiz);
Contenedor *eliminarContenedor(Contenedor *raiz, int id, int *eliminado);
void consultarIntervalo(Contenedor *raiz, int minimo, int maximo, int *cantidad, float *peso);
Contenedor *anterior(Contenedor *raiz, int id);
Contenedor *posterior(Contenedor *raiz, int id);
void liberarArbol(Contenedor *raiz);
void mostrarContenedor(Contenedor *contenedor);

#endif
