#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "arbol.h"

int buscarId(Contenedor *raiz, int id) {
    if (raiz == NULL) return 0;
    if (raiz->id == id) return 1;
    if (id < raiz->id) return buscarId(raiz->izquierdo, id);
    return buscarId(raiz->derecho, id);
}

int generarId(Contenedor *raiz) {
    int id;
    if (contarContenedores(raiz) >= 100) return -1;
    do {
        id = rand() % 100 + 1;
    } while (buscarId(raiz, id));
    return id;
}

Contenedor *registrarContenedor(Contenedor *raiz, int id, float peso, const char *puerto, int estado) {
    if (raiz == NULL) {
        Contenedor *nuevo = (Contenedor *)malloc(sizeof(Contenedor));
        if (nuevo == NULL) return raiz;
        nuevo->id = id;
        nuevo->peso = peso;
        strncpy(nuevo->puerto, puerto, sizeof(nuevo->puerto) - 1);
        nuevo->puerto[sizeof(nuevo->puerto) - 1] = '\0';
        nuevo->estado = estado;
        nuevo->izquierdo = NULL;
        nuevo->derecho = NULL;
        return nuevo;
    }
    if (id < raiz->id) raiz->izquierdo = registrarContenedor(raiz->izquierdo, id, peso, puerto, estado);
    else if (id > raiz->id) raiz->derecho = registrarContenedor(raiz->derecho, id, peso, puerto, estado);
    return raiz;
}

Contenedor *buscarContenedor(Contenedor *raiz, int id) {
    if (raiz == NULL || raiz->id == id) return raiz;
    if (id < raiz->id) return buscarContenedor(raiz->izquierdo, id);
    return buscarContenedor(raiz->derecho, id);
}

int actualizarEstado(Contenedor *raiz, int id, int estado) {
    Contenedor *encontrado = buscarContenedor(raiz, id);
    if (encontrado == NULL) return 0;
    encontrado->estado = estado;
    return 1;
}

void mostrarContenedor(Contenedor *contenedor) {
    const char *estados[] = {"", "Recibido", "En almacenamiento", "Listo para embarque", "Despachado"};
    if (contenedor == NULL) return;
    printf("ID: %d | Peso: %.2f toneladas | Puerto: %s | Estado: %s\n",
           contenedor->id, contenedor->peso, contenedor->puerto, estados[contenedor->estado]);
}

void preorden(Contenedor *raiz) {
    if (raiz != NULL) {
        mostrarContenedor(raiz);
        preorden(raiz->izquierdo);
        preorden(raiz->derecho);
    }
}

void inorden(Contenedor *raiz) {
    if (raiz != NULL) {
        inorden(raiz->izquierdo);
        mostrarContenedor(raiz);
        inorden(raiz->derecho);
    }
}

void postorden(Contenedor *raiz) {
    if (raiz != NULL) {
        postorden(raiz->izquierdo);
        postorden(raiz->derecho);
        mostrarContenedor(raiz);
    }
}

int contarContenedores(Contenedor *raiz) {
    if (raiz == NULL) return 0;
    return 1 + contarContenedores(raiz->izquierdo) + contarContenedores(raiz->derecho);
}

float calcularPesoTotal(Contenedor *raiz) {
    if (raiz == NULL) return 0.0f;
    return raiz->peso + calcularPesoTotal(raiz->izquierdo) + calcularPesoTotal(raiz->derecho);
}

Contenedor *eliminarContenedor(Contenedor *raiz, int id, int *eliminado) {
    if (raiz == NULL) return NULL;
    if (id < raiz->id) raiz->izquierdo = eliminarContenedor(raiz->izquierdo, id, eliminado);
    else if (id > raiz->id) raiz->derecho = eliminarContenedor(raiz->derecho, id, eliminado);
    else {
        *eliminado = 1;
        if (raiz->izquierdo == NULL) {
            Contenedor *temporal = raiz->derecho;
            free(raiz);
            return temporal;
        }
        if (raiz->derecho == NULL) {
            Contenedor *temporal = raiz->izquierdo;
            free(raiz);
            return temporal;
        }
        Contenedor *sucesor = raiz->derecho;
        while (sucesor->izquierdo != NULL) sucesor = sucesor->izquierdo;
        raiz->id = sucesor->id;
        raiz->peso = sucesor->peso;
        strcpy(raiz->puerto, sucesor->puerto);
        raiz->estado = sucesor->estado;
        int auxiliar = 0;
        raiz->derecho = eliminarContenedor(raiz->derecho, sucesor->id, &auxiliar);
    }
    return raiz;
}

void consultarIntervalo(Contenedor *raiz, int minimo, int maximo, int *cantidad, float *peso) {
    if (raiz == NULL) return;
    if (raiz->id > minimo) consultarIntervalo(raiz->izquierdo, minimo, maximo, cantidad, peso);
    if (raiz->id >= minimo && raiz->id <= maximo) {
        mostrarContenedor(raiz);
        (*cantidad)++;
        *peso += raiz->peso;
    }
    if (raiz->id < maximo) consultarIntervalo(raiz->derecho, minimo, maximo, cantidad, peso);
}

Contenedor *anterior(Contenedor *raiz, int id) {
    Contenedor *resultado = NULL;
    while (raiz != NULL) {
        if (raiz->id < id) {
            resultado = raiz;
            raiz = raiz->derecho;
        } else raiz = raiz->izquierdo;
    }
    return resultado;
}

Contenedor *posterior(Contenedor *raiz, int id) {
    Contenedor *resultado = NULL;
    while (raiz != NULL) {
        if (raiz->id > id) {
            resultado = raiz;
            raiz = raiz->izquierdo;
        } else raiz = raiz->derecho;
    }
    return resultado;
}

void liberarArbol(Contenedor *raiz) {
    if (raiz != NULL) {
        liberarArbol(raiz->izquierdo);
        liberarArbol(raiz->derecho);
        free(raiz);
    }
}
