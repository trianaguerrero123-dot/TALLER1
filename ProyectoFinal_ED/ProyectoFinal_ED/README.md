# Proyecto final de estructuras de datos

## Sistema de gestion de contenedores mediante un arbol binario de busqueda

### Descripcion

Este programa permite administrar contenedores de una terminal maritima de Buenaventura. Los contenedores se guardan en un arbol binario de busqueda (ABB), ordenado por un identificador numerico aleatorio y unico entre 1 y 100.

### Datos de cada contenedor

- Identificador: numero entero entre 1 y 100.
- Peso: numero decimal en toneladas.
- Puerto de destino: texto de maximo 49 caracteres.
- Estado: 1. Recibido, 2. En almacenamiento, 3. Listo para embarque, 4. Despachado.

### Archivos del proyecto

- `main.c`: contiene el menu y la interaccion con el usuario.
- `arbol.h`: contiene la estructura del contenedor y las declaraciones de las funciones.
- `arbol.c`: contiene las operaciones del arbol binario de busqueda.

### Funcionalidades

1. Registrar contenedores con identificador aleatorio unico.
2. Buscar un contenedor por identificador.
3. Actualizar el estado de un contenedor.
4. Mostrar los recorridos preorden, inorden y postorden.
5. Contar los contenedores registrados.
6. Calcular el peso total.
7. Eliminar un contenedor.
8. Consultar los contenedores de un intervalo de identificadores y calcular cantidad y peso acumulado.
9. Consultar el contenedor anterior y posterior a un identificador.
10. Mostrar el inventario ordenado por identificador.

### Recorridos utilizados

- **Preorden:** permite observar la estructura del arbol comenzando por la raiz.
- **Inorden:** muestra el inventario ordenado de menor a mayor identificador.
- **Postorden:** se implementa de forma recursiva y se utiliza para mostrar los nodos antes de finalizar. Para liberar la memoria se utiliza una funcion postorden que libera cada nodo despues de liberar sus hijos.

### Compilacion

Con GCC, ejecutar desde la carpeta del proyecto:

```bash
gcc main.c arbol.c -o proyecto
```

### Ejecucion

En Linux o macOS:

```bash
./proyecto
```

En Windows:

```bash
proyecto.exe
```

### Integrantes

Nelson Andres Triana Guerrero cc:1111806014
Juan Manuel Alzate cc:1111756053

### Evidencias de compilacion y ejecucion

Agregar en esta seccion capturas propias tomadas en el equipo donde se compile y ejecute el programa. Las capturas deben mostrar la fecha y hora del computador y permitir comprobar:

- Compilacion exitosa y comando utilizado.
- Ejecucion del programa.
- Pruebas de los requerimientos RF01 a RF10.
- Eliminacion de un nodo hoja, un nodo con un hijo y un nodo con dos hijos.
- Entradas no validas y consultas sin resultados.

Las evidencias deben ser reales y tomadas por el estudiante. No se incluyen capturas de ejemplo como si fueran pruebas realizadas.
