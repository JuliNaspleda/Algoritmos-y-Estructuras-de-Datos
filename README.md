# Algoritmos y Estructuras de Datos — Lenguaje C

Repositorio de la materia **Algoritmos y Estructuras de Datos (3640)** de Ingeniería en Informática (DIIT – UNLaM), cursada 2024.

Reúne los **Tipos de Dato Abstracto (TDA) genéricos** implementados en ANSI C durante la cursada (pilas, colas, listas y árboles, en versiones estáticas y dinámicas), los ejercicios prácticos que los usan, ejercicios de **recursividad**, procesamiento de **archivos binarios y de texto**, el **Trabajo Práctico de LRU Cache** con mediciones de rendimiento y la resolución de **exámenes parciales**.

---

## Índice

- [Estructura del repositorio](#estructura-del-repositorio)
- [Conceptos desarrollados](#conceptos-desarrollados)
  - [TDA genéricos en C](#1-tda-genéricos-en-c)
  - [Pila](#2-pila-lifo)
  - [Cola](#3-cola-fifo)
  - [Lista enlazada](#4-lista-enlazada)
  - [Árbol binario de búsqueda](#5-árbol-binario-de-búsqueda)
  - [Recursividad](#6-recursividad)
  - [Archivos, índices y acceso directo](#7-archivos-índices-y-acceso-directo)
- [Ejercicios (`Proyectos/`)](#ejercicios-proyectos)
- [Trabajo Práctico: LRU Cache (`TP/`)](#trabajo-práctico-lru-cache-tp)
- [Parciales](#parciales)
- [Cómo compilar](#cómo-compilar)

---

## Estructura del repositorio

```
.
├── Libraries/                  # Bibliotecas reutilizables (los TDA de la materia)
│   ├── estatica/               #   Implementaciones sobre un vector de bytes
│   │   ├── pila.c / pila.h
│   │   └── cola.c / cola.h     #   (cola circular sobre buffer)
│   ├── dinamica/               #   Implementaciones con nodos y memoria dinámica
│   │   ├── pila.c / pila.h
│   │   ├── pila_circular.c/.h
│   │   ├── cola.c / cola.h
│   │   ├── cola_circular.c/.h
│   │   ├── lista.c / lista.h          (simplemente enlazada)
│   │   ├── lista_dob.c / lista_dob.h  (doblemente enlazada)
│   │   └── arbol.c / arbol.h          (árbol binario de búsqueda)
│   ├── recursividad.c/.h       # Funciones recursivas clásicas
│   ├── funciones_para_genericos.c/.h  # Callbacks: comparar, mostrar, filtrar, acumular, leer
│   └── menu.c/.h               # Menú de consola reutilizable
│
├── Proyectos/                  # Ejercicios de la guía práctica (proyectos Code::Blocks)
├── TP/                         # Trabajo Práctico: LRU Cache + generador de lotes + tiempos
└── PARCIAL_.../                # Resolución de un examen parcial (ferretería)
```

Cada carpeta de `Proyectos/` y `TP/` es un proyecto de **Code::Blocks** (`.cbp`) con su `main.c`, y la mayoría incluye las bibliotecas de `Libraries/` por ruta relativa.

---

## Conceptos desarrollados

### 1. TDA genéricos en C

Todas las estructuras son **genéricas**: pueden almacenar datos de cualquier tipo y tamaño. Para lograrlo se usan las mismas técnicas en todo el repositorio:

| Técnica | Cómo se aplica |
|---|---|
| `void*` + `size_t tam` | Cada primitiva recibe un puntero al dato y su tamaño en bytes. |
| `memcpy` | Los datos se **copian** dentro de la estructura (la estructura es dueña de su memoria). |
| Nodo genérico | `struct sNodo { void* info; size_t tamInfo; struct sNodo* sig; }` |
| Copia segura | Al sacar un dato se copian `MIN(tam, tamInfo)` bytes, para no desbordar el buffer del usuario. |
| Punteros a función | Comparación (`int cmp(const void*, const void*)`), acciones (`void accion(void*, void*)`), condiciones, lectura de datos. |
| Interfaz idéntica | La versión estática y la dinámica de cada TDA comparten el mismo `.h` público, así que el programa cliente puede cambiar de implementación sólo cambiando el `#include`. |
| Compilación condicional | En `Proyectos/practica_primitivas/lib.h` se elige la implementación con `#define USAR_PILA_ESTATICA` / `USAR_PILA_DINAMICA`, etc. |

Las primitivas siguen siempre el mismo patrón: `crear_X`, `poner_en_X`, `sacar_de_X`, `ver_X`, `X_vacia`, `X_llena`, `vaciar_X`, devolviendo `1` (OK) o `0` (llena / vacía / sin memoria).

### 2. Pila (LIFO)

| Implementación | Archivo | Detalle |
|---|---|---|
| **Estática** | `Libraries/estatica/pila.*` | Vector de bytes `char vec[TAM_PILA]`. Cada elemento se guarda junto con su **tamaño** (`size_t`) para poder apilar datos de distinto tamaño. El tope crece desde el final del vector hacia el inicio. |
| **Dinámica** | `Libraries/dinamica/pila.*` | Lista de nodos; el tope es el primer nodo. `pila_llena` comprueba si hay memoria disponible para un nuevo nodo. |
| **Dinámica circular** | `Libraries/dinamica/pila_circular.*` | Lista circular donde el puntero apunta al último nodo. |

Aplicaciones resueltas: **validación de paréntesis balanceados** (`parentesis_ok`), **ordenamiento con dos pilas** (`2.6`) y **suma de números enteros arbitrariamente grandes** leídos de archivos de texto, dígito por dígito (`2.7`).

### 3. Cola (FIFO)

| Implementación | Archivo | Detalle |
|---|---|---|
| **Estática circular** | `Libraries/estatica/cola.*` | Buffer circular de bytes con índices `pri`, `ult` y `tamDisp`. Tanto el tamaño como el dato se escriben **partidos en dos `memcpy`** cuando llegan al final del vector y "dan la vuelta". |
| **Dinámica** | `Libraries/dinamica/cola.*` | Nodos con punteros a primero y último, inserción y extracción en O(1). |
| **Dinámica circular** | `Libraries/dinamica/cola_circular.*` | Un único puntero al último nodo; el primero es `ult->sig`. |

Aplicación: `cola_archivos` procesa un archivo binario de movimientos bancarios con **corte de control** por número de cuenta, encolando los movimientos de cada cuenta y derivándolos a `mayores.csv` / `menores.csv` según el total acumulado (y a `errores.csv` si la cola se llena).

### 4. Lista enlazada

**Lista simple** (`Libraries/dinamica/lista.*`) — implementada con el recorrido por **puntero a puntero** (`tNodo** pl`), que evita casos especiales al insertar o borrar al inicio:

- Inserción: al principio, al final, en una posición y **en orden**.
- Extracción: primero, último, por clave y por clave en lista ordenada.
- **Ordenamiento por selección** reenlazando nodos (sin copiar datos).
- **Programación funcional**: `map`, `filter`, `reduce` y `rmap` (recorrido recursivo de atrás hacia adelante).
- Eliminación de duplicados: `eliminar_duplicados`, `eliminar_todos_duplicados`, `eliminar_no_duplicados`.
- Listas acotadas: `insertar_top_n` (mantiene los N mayores) e `insertar_en_podio` (mantiene los 3 primeros puestos, contemplando empates).

**Lista doblemente enlazada** (`Libraries/dinamica/lista_dob.*`) — nodos con `sig` y `ant`; el puntero de la lista puede quedar sobre cualquier nodo, y hay primitivas para moverse: `ver_primero`, `ver_ultimo`, `ver_siguiente`, `ver_anterior`.

### 5. Árbol binario de búsqueda

`Libraries/dinamica/arbol.*`:

- Inserción **recursiva** e **iterativa**; no admite claves duplicadas.
- Búsqueda y eliminación por clave. Para eliminar un nodo con dos hijos se lo reemplaza por el mayor del subárbol izquierdo o el menor del derecho, eligiendo el **subárbol más alto** para que el árbol no se desbalancee.
- Recorridos **preorden, inorden y posorden**, en dos versiones: simple, o con información extra (tamaño del dato y **nivel** del nodo).
- Métricas: `altura_arbol`, `cant_nodos_arbol`.
- Propiedades: `es_completo`, `es_balanceado` y `es_balanceado_AVL`.
- **Carga balanceada desde datos ordenados**: `cargar_desde_vec_ordenado` y `cargar_desde_archivo_ordenado` toman el elemento del medio como raíz y repiten la idea en cada mitad (como una búsqueda binaria). La fuente de datos se pasa como función `leer` (`leer_desde_vec` / `leer_desde_archivo`), así el mismo algoritmo sirve para un vector o un archivo.

El árbol se usa como **índice en memoria** de archivos binarios (ver [Parciales](#parciales)).

### 6. Recursividad

`Libraries/recursividad.*` y `Proyectos/5.x`, `clase_7-10`, `rstrrchr`:

| Función | Concepto |
|---|---|
| `potencia`, `producto` | Recursión simple (producto como sumas sucesivas). |
| `factorial`, `fibonacci` | Recursión clásica. |
| `dec_a_bin` | Conversión decimal → binario, imprimiendo al volver de la recursión. |
| `ackermann` | Recursión no primitiva (crecimiento explosivo). |
| `derecho`, `reves`, `espejar` | Procesar un número de adelante hacia atrás y viceversa. |
| `rstrlen`, `rstrrchr` | Funciones de `<string.h>` implementadas recursivamente. |
| `respalindromo` | Palíndromo recursivo con dos punteros, ignorando lo que no es letra y sin distinguir mayúsculas. |
| `bsearch` / `rbsearch` | **Búsqueda binaria genérica** iterativa y recursiva sobre un vector de cualquier tipo. |

### 7. Archivos, índices y acceso directo

- Lectura y escritura de **archivos binarios** (`fread`/`fwrite`) y **de texto** (`fgets`, `fprintf`, CSV).
- **Acceso directo** con `fseek(pf, nro_reg * sizeof(tReg), SEEK_SET)`.
- **Archivos de índice** (`.idx`): registros `{clave, nro_reg}` ordenados, cargados en un árbol balanceado para buscar en O(log n) y luego ir directo al registro en el `.dat`.
- **Bajas lógicas**: se cambia un campo de estado en el registro en lugar de borrarlo físicamente.
- **Corte de control** sobre archivos ordenados por clave.
- `TDAvector`: inicio de un vector dinámico genérico (`void*`, cantidad de elementos, capacidad).

---

## Ejercicios (`Proyectos/`)

| Proyecto | Tema |
|---|---|
| `2.1(pila_estatica)` | Prueba de las primitivas de la pila estática con cadenas de distinto largo. |
| `2.2(pila_dinamica)` | Mismo programa cliente usando la pila dinámica. |
| `2.4` | Esqueleto del ejercicio 2.4 (archivo `estudiantes.dat`). |
| `2.6` | Ordenar números usando una pila y una pila auxiliar. |
| `2.7` | Suma de enteros grandes (`num1.txt` + `num2.txt` → `res.txt`) con pilas. |
| `3.1(cola_estatica)` | Prueba de la cola estática circular. |
| `3.2(cola_dinamica)` | Prueba de la cola dinámica. |
| `4.1(lista)` | Prueba completa de la lista simple: inserciones, extracciones, orden, map/filter/reduce, duplicados, top‑N y podio. |
| `4.8(lista_doble)` | Prueba de la lista doblemente enlazada. |
| `4.8(pila_circular)` | Pila sobre lista circular. |
| `4.8(cola_circular)` | Cola sobre lista circular. |
| `5.1` – `5.7` | Recursividad: potencia, producto, decimal a binario, Ackermann, palíndromo, búsqueda binaria recursiva sobre un vector de `tPersona`. |
| `6.0(primitivas_arbol)` | Prueba del árbol: recorridos, altura, completo/balanceado/AVL, eliminación y carga balanceada desde vector y desde archivo ordenado. |
| `clase_7-10` | Factorial, Fibonacci y espejado de números. |
| `rstrrchr` | `strrchr` recursiva. |
| `parentesis_ok` | Validar paréntesis, corchetes y llaves balanceados con una pila. |
| `cola_archivos` | Corte de control sobre movimientos bancarios con una cola. |
| `menu` | Uso del menú de consola de `Libraries/menu.c`. |
| `TDAvector` | Creación y destrucción de un vector dinámico genérico. |
| `practica_primitivas` | Repaso: carga 100 empleados desde CSV y prueba pila, cola, lista y árbol desde una única `lib`, eligiendo la implementación por compilación condicional. |
| `parcial_instituto_arbol` | Parcial 14/11/2023: ABM de alumnos con índice en árbol (baja lógica, grabado del árbol en archivo y vaciado). |

---

## Trabajo Práctico: LRU Cache (`TP/`)

### Enunciado

Implementar el TDA **`t_lru_cache`** (*Least Recently Used*) sobre una **lista simplemente enlazada genérica** y evaluar si conviene usarlo en una red social ficticia ("Tweener") para armar el *feed* de los usuarios.

| Primitiva | Comportamiento |
|---|---|
| `crear_lrucache(pc, ce)` | Inicializa la caché vacía con capacidad máxima `ce`. |
| `agregar_lrucache` | Inserta al principio. Si la clave ya existía, borra la copia anterior; si se supera la capacidad, descarta el **último** (el usado hace más tiempo). |
| `obtener_lrucache` | Busca por clave; si la encuentra, **mueve el nodo al principio** y devuelve su valor. |
| `borrar_lrucache` | Elimina un elemento por clave. |
| `vaciar_lrucache` | Libera toda la memoria. |

`agregar` y `obtener` resuelven todo en **un solo recorrido** de la lista usando puntero a puntero, y en `obtener` el nodo se reenlaza al frente sin copiar datos.

### Simulación

- `TP/archivos/tweets.bin`: 50.000 posteos `{ int id; char texto[141]; }`, donde el `id` es el número de registro (acceso directo).
- `TP/generar_archivos/users_gen.c`: genera lotes de usuarios `{ char usuario[15]; int feed[20]; }` con parámetros de **cantidad de usuarios, rango de ids y "salto"** entre ids, para controlar cuán dispersos son los posteos que ve cada usuario.
- `TP/leer_archivos/read_files.c`: herramienta para inspeccionar los binarios.
- `TP/LRU_Cache/lib.c`: `procesar_sin_cache` lee cada posteo del disco con `fseek` + `fread`; `procesar_con_cache` primero consulta la caché y sólo va al disco si no lo encuentra. Ambas miden el tiempo con `clock()`.

### Resultados (`TP/tiempos.xlsx`)

| Lote | Posteos distintos | Caché | Prob. de acierto | Tiempo con caché | Tiempo sin caché |
|---|---:|---:|---:|---:|---:|
| 100.000 usuarios, salto 1000 | 50 | 50 | 100 % | **0,199 s** | 6,499 s |
| | | 30 | 60 % | 3,194 s | |
| | | 1 | 2 % | 6,734 s | |
| 200.000 usuarios, salto 250 | 200 | 200 | 100 % | **1,316 s** | 13,412 s |
| | | 100 | 50 % | 9,053 s | |
| 10.000 usuarios, salto 1 | 50.000 | 50.000 | 100 %* | 53,110 s | **0,708 s** |
| | | 5.000 | 10 % | 8,989 s | |
| | | 10 | ~0 % | 0,754 s | |

\* Se alcanza recién cuando la caché está llena.

**Conclusiones:**

- Cuando muchos usuarios ven **los mismos posteos** (poca dispersión) y la caché alcanza para guardarlos, la LRU Cache acelera el proceso **más de 30 veces**, porque evita casi todos los accesos a disco.
- Cuando los posteos están muy dispersos, la caché **empeora** el rendimiento: buscar en una lista enlazada es O(n), y con cachés grandes recorrerla cuesta más que leer el registro directamente del archivo.
- Una implementación más eficiente combinaría la lista con una **tabla hash** (búsqueda en O(1)), que es lo que hacen las LRU caches de uso real.

---

## Parciales

### Parcial de ferretería (`PARCIAL_44391303_Naspleda_Julian/`)

Actualizar el stock de `productos.dat` a partir de los pedidos de `pedidos.txt`:

- El índice `productos.idx` se carga en un **árbol binario de búsqueda** para ubicar cada producto por código y acceder a su registro con `fseek`.
- Las líneas de cada pedido se acumulan en una **cola dinámica** (corte de control por número de pedido).
- Si **algún** producto del pedido no tiene stock suficiente, el pedido completo se rechaza y se informa en `mis_pedidos_faltantes.txt`, marcando las líneas faltantes con `F`.
- Si todo el pedido se puede cumplir, se descuenta el stock en el archivo binario (`r+b`), y el detalle y el total a cobrar se escriben en `mis_pedidos_realizados.txt`.

La cátedra proveía las primitivas ya resueltas (sufijo `_res`) en `biblioteca/libBibliotecaParcial.a`, y el ejercicio pedía implementar las propias (cola y búsqueda en árbol) y la función `procesar_pedidos`.

### Parcial del instituto (`Proyectos/parcial_instituto_arbol/`)

Sistema de alumnos con `alumnos.dat` desordenado y un índice por DNI en `alumnos.idx`. Pide la **baja** (borrar del índice y marcar el estado `'B'` en el archivo), **grabar el árbol** índice en un archivo binario y **vaciar** el árbol.

---

## Cómo compilar

Los proyectos se crearon con **Code::Blocks + GCC (MinGW)**: abrir el `.cbp` de cada carpeta y compilar.

Para compilar a mano con GCC hay que incluir la biblioteca que usa cada `main.c`. Por ejemplo:

```bash
# Ejercicio de lista simple
gcc -Wall -o lista Proyectos/4.1\(lista\)/main.c \
    Libraries/dinamica/lista.c Libraries/funciones_para_genericos.c

# TP LRU Cache (ejecutar desde TP/LRU_Cache con los .bin de TP/archivos a mano)
gcc -Wall -o lru TP/LRU_Cache/*.c
```

> **Nota:** los `main.c` de `Proyectos/` incluyen las bibliotecas con rutas relativas del tipo `"../../../../../../Libraries/..."`, que corresponden a la ubicación original de las carpetas en el equipo de desarrollo. Si se clona el repositorio en otra ruta, hay que cambiarlas por `"../../Libraries/..."` (o compilar con `-I` apuntando a `Libraries/`).

---

## Autor

**Julián Naspleda** — Ingeniería en Informática, UNLaM.
