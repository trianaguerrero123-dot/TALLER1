#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
#include "arbol.h"

int leerEntero(const char *mensaje, int minimo, int maximo) {
    char linea[100];
    char *fin;
    long valor;
    while (1) {
        printf("%s", mensaje);
        if (fgets(linea, sizeof(linea), stdin) == NULL) return minimo - 1;
        valor = strtol(linea, &fin, 10);
        while (*fin == ' ' || *fin == '\t' || *fin == '\n') fin++;
        if (fin != linea && *fin == '\0' && valor >= minimo && valor <= maximo) return (int)valor;
        printf("Entrada no valida. Intente nuevamente.\n");
    }
}

float leerPeso(void) {
    char linea[100];
    char *fin;
    float valor;
    while (1) {
        printf("Peso en toneladas: ");
        if (fgets(linea, sizeof(linea), stdin) == NULL) return -1.0f;
        valor = strtof(linea, &fin);
        while (*fin == ' ' || *fin == '\t' || *fin == '\n') fin++;
        if (fin != linea && *fin == '\0' && valor > 0.0f) return valor;
        printf("Ingrese un peso numerico mayor que cero.\n");
    }
}

void leerPuerto(char puerto[50]) {
    printf("Puerto de destino: ");
    if (fgets(puerto, 50, stdin) == NULL) puerto[0] = '\0';
    puerto[strcspn(puerto, "\n")] = '\0';
    while (strlen(puerto) == 0) {
        printf("El puerto no puede quedar vacio. Ingrese nuevamente: ");
        if (fgets(puerto, 50, stdin) == NULL) puerto[0] = '\0';
        puerto[strcspn(puerto, "\n")] = '\0';
    }
}

int leerEstado(void) {
    printf("1. Recibido\n2. En almacenamiento\n3. Listo para embarque\n4. Despachado\n");
    return leerEntero("Seleccione el estado: ", 1, 4);
}

void mostrarMenu(void) {
    printf("\n===== SISTEMA DE GESTION DE CONTENEDORES =====\n");
    printf("1. Registrar contenedor\n");
    printf("2. Buscar contenedor\n");
    printf("3. Actualizar estado\n");
    printf("4. Mostrar recorridos del arbol\n");
    printf("5. Contar contenedores\n");
    printf("6. Calcular peso total\n");
    printf("7. Eliminar contenedor\n");
    printf("8. Consultar por intervalo de identificadores\n");
    printf("9. Consultar anterior y posterior\n");
    printf("10. Mostrar inventario ordenado\n");
    printf("0. Salir\n");
}

int main(void) {
    Contenedor *raiz = NULL;
    int opcion;
    srand((unsigned int)time(NULL));

    do {
        mostrarMenu();
        opcion = leerEntero("Seleccione una opcion: ", 0, 10);
        if (opcion == 1) {
            int id = generarId(raiz);
            if (id == -1) {
                printf("No se pueden registrar mas contenedores. Se alcanzo el limite de 100.\n");
            } else {
                float peso = leerPeso();
                char puerto[50];
                int estado;
                leerPuerto(puerto);
                estado = leerEstado();
                raiz = registrarContenedor(raiz, id, peso, puerto, estado);
                if (buscarId(raiz, id)) printf("Contenedor registrado correctamente. Identificador asignado: %d\n", id);
                else printf("No fue posible reservar memoria para el contenedor.\n");
            }
        } else if (opcion == 2) {
            int id = leerEntero("Ingrese el identificador: ", 1, 100);
            Contenedor *encontrado = buscarContenedor(raiz, id);
            if (encontrado != NULL) mostrarContenedor(encontrado);
            else printf("No existe un contenedor con ese identificador.\n");
        } else if (opcion == 3) {
            int id = leerEntero("Ingrese el identificador: ", 1, 100);
            int estado = leerEstado();
            if (actualizarEstado(raiz, id, estado)) printf("Estado actualizado correctamente.\n");
            else printf("No existe un contenedor con ese identificador.\n");
        } else if (opcion == 4) {
            printf("\nRecorrido preorden:\n");
            preorden(raiz);
            printf("\nRecorrido inorden:\n");
            inorden(raiz);
            printf("\nRecorrido postorden:\n");
            postorden(raiz);
        } else if (opcion == 5) {
            printf("Cantidad de contenedores registrados: %d\n", contarContenedores(raiz));
        } else if (opcion == 6) {
            printf("Peso total: %.2f toneladas\n", calcularPesoTotal(raiz));
        } else if (opcion == 7) {
            int id = leerEntero("Ingrese el identificador que desea eliminar: ", 1, 100);
            int eliminado = 0;
            raiz = eliminarContenedor(raiz, id, &eliminado);
            if (eliminado) printf("Contenedor eliminado correctamente.\n");
            else printf("No existe un contenedor con ese identificador.\n");
        } else if (opcion == 8) {
            int minimo = leerEntero("Identificador minimo: ", 1, 100);
            int maximo = leerEntero("Identificador maximo: ", minimo, 100);
            int cantidad = 0;
            float peso = 0.0f;
            consultarIntervalo(raiz, minimo, maximo, &cantidad, &peso);
            printf("Cantidad encontrada: %d\nPeso acumulado: %.2f toneladas\n", cantidad, peso);
        } else if (opcion == 9) {
            int id = leerEntero("Ingrese el identificador de referencia: ", 1, 100);
            Contenedor *menor = anterior(raiz, id);
            Contenedor *mayor = posterior(raiz, id);
            if (menor != NULL) {
                printf("Contenedor anterior:\n");
                mostrarContenedor(menor);
            } else printf("No existe un contenedor anterior.\n");
            if (mayor != NULL) {
                printf("Contenedor posterior:\n");
                mostrarContenedor(mayor);
            } else printf("No existe un contenedor posterior.\n");
        } else if (opcion == 10) {
            printf("Inventario ordenado por identificador:\n");
            inorden(raiz);
        }
    } while (opcion != 0);

    liberarArbol(raiz);
    printf("Memoria liberada. Programa finalizado.\n");
    return 0;
}
