#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <time.h>

#define MAX_LIBROS   10
#define MAX_TITULO   100
#define MAX_AUTOR    50
#define MAX_ESTADO   11   
#define DISPONIBLE "Disponible"
#define PRESTADO   "Prestado"

typedef struct {
    int  id;
    char titulo[MAX_TITULO + 1];
    char autor[MAX_AUTOR + 1];
    int  anio;
    char estado[MAX_ESTADO];
} Libro;

static int leerLinea(char *buf, int tam) {
    if (fgets(buf, tam, stdin) == NULL) {
        buf[0] = '\0';
        return 0;
    }
    size_t len = strlen(buf);
    if (len > 0 && buf[len - 1] == '\n') {
        buf[len - 1] = '\0';
        return 1;
    }
        int c;
    while ((c = getchar()) != '\n' && c != EOF) { }
    return 0;
}

static void recortar(char *s) {
    char *ini = s;
    while (*ini && isspace((unsigned char)*ini)) ini++;
    memmove(s, ini, strlen(ini) + 1);
    size_t n = strlen(s);
    while (n > 0 && isspace((unsigned char)s[n - 1])) s[--n] = '\0';
}

static int leerEntero(const char *mensaje, int min, int max) {
    char buf[32];
    char *fin;
    long v;
    while (1) {
        printf("%s", mensaje);
        if (!leerLinea(buf, sizeof(buf))) {
            printf("  Entrada invalida. Intente de nuevo.\n");
            continue;
        }
        recortar(buf);
        if (buf[0] == '\0') {
            printf("  No puede estar vacio.\n");
            continue;
        }
        v = strtol(buf, &fin, 10);
        if (*fin != '\0') {
            printf("  Debe ingresar un numero entero valido.\n");
            continue;
        }
        if (v < min || v > max) {
            printf("  El valor debe estar entre %d y %d.\n", min, max);
            continue;
        }
        return (int)v;
    }
}

static void leerCadena(const char *mensaje, char *destino, int maxLen) {
    char buf[512];
    while (1) {
        printf("%s", mensaje);
        if (!leerLinea(buf, sizeof(buf)) || strlen(buf) > (size_t)maxLen) {
            printf("  Texto demasiado largo (maximo %d caracteres).\n", maxLen);
            continue;
        }
        recortar(buf);
        if (buf[0] == '\0') {
            printf("  No puede estar vacio.\n");
            continue;
        }
        if (strlen(buf) > (size_t)maxLen) {
            printf("  Texto demasiado largo (maximo %d caracteres).\n", maxLen);
            continue;
        }
        strcpy(destino, buf);
        return;
    }
}

static int anioActual(void) {
    time_t t = time(NULL);
    struct tm *tm_info = localtime(&t);
    return tm_info->tm_year + 1900;
}

static int contieneIgnorandoCaso(const char *texto, const char *buscado) {
    size_t lt = strlen(texto), lb = strlen(buscado);
    if (lb == 0 || lb > lt) return 0;
    for (size_t i = 0; i + lb <= lt; i++) {
        size_t j = 0;
        while (j < lb &&
               tolower((unsigned char)texto[i + j]) == tolower((unsigned char)buscado[j]))
            j++;
        if (j == lb) return 1;
    }
    return 0;
}

static int buscarPorId(const Libro libros[], int n, int id) {
    for (int i = 0; i < n; i++)
        if (libros[i].id == id) return i;
    return -1;
}

static void imprimirLibro(const Libro *l) {
    printf("\n  ID:      %d\n", l->id);
    printf("  Titulo:  %s\n", l->titulo);
    printf("  Autor:   %s\n", l->autor);
    printf("  Anio:    %d\n", l->anio);
    printf("  Estado:  %s\n", l->estado);
}

static void registrarLibro(Libro libros[], int *n) {
    if (*n >= MAX_LIBROS) {
        printf("\n  La biblioteca esta llena (maximo %d libros).\n", MAX_LIBROS);
        return;
    }

    Libro nuevo;
    printf("\n--- Registrar libro (%d/%d) ---\n", *n + 1, MAX_LIBROS);

        while (1) {
        nuevo.id = leerEntero("ID del libro (entero positivo): ", 1, 999999999);
        if (buscarPorId(libros, *n, nuevo.id) != -1)
            printf("  Ya existe un libro con el ID %d. Ingrese otro.\n", nuevo.id);
        else
            break;
    }

    leerCadena("Titulo (max 100 caracteres): ", nuevo.titulo, MAX_TITULO);
    leerCadena("Autor (max 50 caracteres): ", nuevo.autor, MAX_AUTOR);
    nuevo.anio = leerEntero("Anio de publicacion: ", 1, anioActual());

    int op = leerEntero("Estado (1 = Disponible, 2 = Prestado): ", 1, 2);
    strcpy(nuevo.estado, (op == 1) ? DISPONIBLE : PRESTADO);

    libros[*n] = nuevo;
    (*n)++;
    printf("\n  Libro registrado correctamente.\n");
}

static void mostrarLibros(const Libro libros[], int n) {
    if (n == 0) {
        printf("\n  No hay libros registrados.\n");
        return;
    }
    printf("\n%-6s | %-40s | %-25s | %-6s | %-10s\n",
           "ID", "Titulo", "Autor", "Anio", "Estado");
    printf("-------+------------------------------------------+---------------------------+--------+-----------\n");
    for (int i = 0; i < n; i++) {
        printf("%-6d | %-40.40s | %-25.25s | %-6d | %-10s\n",
               libros[i].id, libros[i].titulo, libros[i].autor,
               libros[i].anio, libros[i].estado);
    }
    printf("\n  Total: %d libro(s). (Titulos/autores largos se recortan en la tabla;\n"
           "  use la opcion Buscar para ver la informacion completa.)\n", n);
}

static void buscarLibro(const Libro libros[], int n) {
    if (n == 0) {
        printf("\n  No hay libros registrados.\n");
        return;
    }
    printf("\n--- Buscar libro ---\n");
    int op = leerEntero("Buscar por: 1 = ID, 2 = Titulo: ", 1, 2);

    if (op == 1) {
        int id = leerEntero("ID a buscar: ", 1, 999999999);
        int pos = buscarPorId(libros, n, id);
        if (pos == -1)
            printf("\n  No se encontro un libro con ID %d.\n", id);
        else
            imprimirLibro(&libros[pos]);
    } else {
        char texto[MAX_TITULO + 1];
        leerCadena("Titulo (o parte del titulo): ", texto, MAX_TITULO);
        int encontrados = 0;
        for (int i = 0; i < n; i++) {
            if (contieneIgnorandoCaso(libros[i].titulo, texto)) {
                imprimirLibro(&libros[i]);
                encontrados++;
            }
        }
        if (encontrados == 0)
            printf("\n  No se encontraron libros con ese titulo.\n");
        else
            printf("\n  Coincidencias: %d\n", encontrados);
    }
}

static void actualizarEstado(Libro libros[], int n) {
    if (n == 0) {
        printf("\n  No hay libros registrados.\n");
        return;
    }
    printf("\n--- Actualizar estado ---\n");
    int id = leerEntero("ID del libro: ", 1, 999999999);
    int pos = buscarPorId(libros, n, id);
    if (pos == -1) {
        printf("\n  No se encontro un libro con ID %d.\n", id);
        return;
    }
    if (strcmp(libros[pos].estado, DISPONIBLE) == 0)
        strcpy(libros[pos].estado, PRESTADO);
    else
        strcpy(libros[pos].estado, DISPONIBLE);

    printf("\n  El libro \"%s\" ahora esta: %s\n", libros[pos].titulo, libros[pos].estado);
}

static void eliminarLibro(Libro libros[], int *n) {
    if (*n == 0) {
        printf("\n  No hay libros registrados.\n");
        return;
    }
    printf("\n--- Eliminar libro ---\n");
    int id = leerEntero("ID del libro a eliminar: ", 1, 999999999);
    int pos = buscarPorId(libros, *n, id);
    if (pos == -1) {
        printf("\n  No se encontro un libro con ID %d.\n", id);
        return;
    }
    imprimirLibro(&libros[pos]);
    int conf = leerEntero("\nConfirmar eliminacion (1 = Si, 2 = No): ", 1, 2);
    if (conf != 1) {
        printf("\n  Eliminacion cancelada.\n");
        return;
    }
    for (int i = pos; i < *n - 1; i++)
        libros[i] = libros[i + 1];
    (*n)--;
    printf("\n  Libro eliminado correctamente.\n");
}

int main(void) {
    Libro libros[MAX_LIBROS];
    int cantidad = 0;
    int opcion;

    do {
        printf("\n==========================================\n");
        printf("        SISTEMA DE BIBLIOTECA\n");
        printf("==========================================\n");
        printf(" 1. Registrar libro\n");
        printf(" 2. Mostrar lista de libros\n");
        printf(" 3. Buscar libro (por ID o titulo)\n");
        printf(" 4. Actualizar estado de un libro\n");
        printf(" 5. Eliminar libro\n");
        printf(" 6. Salir\n");
        printf("==========================================\n");
        opcion = leerEntero("Seleccione una opcion: ", 1, 6);

        switch (opcion) {
            case 1: registrarLibro(libros, &cantidad); break;
            case 2: mostrarLibros(libros, cantidad);   break;
            case 3: buscarLibro(libros, cantidad);     break;
            case 4: actualizarEstado(libros, cantidad); break;
            case 5: eliminarLibro(libros, &cantidad);  break;
            case 6: printf("\n  Hasta pronto.\n");      break;
        }
    } while (opcion != 6);

    return 0;
}