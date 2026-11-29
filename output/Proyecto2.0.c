#include <stdio.h>
#include <string.h>
#define MAX_PRODUCTOS 5
#define MAX_NOMBRE 50
#define NUM_RECURSOS 4
const char *NOMBRES_RECURSOS[NUM_RECURSOS] = {
    "Placas PCB",
    "Microcontroladores",
    "Resistencias",
    "Condensadores"
};
void mostrarMenu() {
    printf("\n=========================================\n");
    printf("   OPTIMIZACION DE PRODUCCION - FABRICA   \n");
    printf("=========================================\n");
    printf("1. Registrar / Inicializar productos\n");
    printf("2. Mostrar inventario y requerimientos\n");
    printf("3. Editar producto\n");
    printf("4. Eliminar producto (marcar inactivo)\n");
    printf("5. Evaluar viabilidad (Tiempo y Recursos)\n");
    printf("6. Agregar unidades a los recursos\n");
    printf("7. Salir\n");
    printf("Seleccione una opcion: ");
}
void mostrarStock(int stock[]) {
    int r;
    printf("\n--- STOCK ACTUAL DE RECURSOS ---\n");
    for (r = 0; r < NUM_RECURSOS; r++) {
        printf("  %d. %-20s %d unidades\n", r + 1, NOMBRES_RECURSOS[r], stock[r]);
    }
}
void pedirRecursosProducto(int recursos[]) {
    int r;
    for (r = 0; r < NUM_RECURSOS; r++) {
        do {
            printf("  Cantidad de %s por unidad: ", NOMBRES_RECURSOS[r]);
            if (scanf("%d", &recursos[r]) != 1) {
                int c;
                while ((c = getchar()) != '\n' && c != EOF);
                recursos[r] = -1;
            }
            if (recursos[r] < 0) printf("  Valor invalido, intente de nuevo.\n");
        } while (recursos[r] < 0);
    }
}
int main() {
    char nombres[MAX_PRODUCTOS][MAX_NOMBRE];
    int demandas[MAX_PRODUCTOS];
    float tiempoUnitario[MAX_PRODUCTOS];
    int recursosUnitarios[MAX_PRODUCTOS][NUM_RECURSOS];
    int activos[MAX_PRODUCTOS];
    int stock[NUM_RECURSOS];
    int i, r, opcion;
    for (i = 0; i < MAX_PRODUCTOS; i++) {
        activos[i] = 0;
        demandas[i] = 0;
        tiempoUnitario[i] = 0.0;
        for (r = 0; r < NUM_RECURSOS; r++) recursosUnitarios[i][r] = 0;
    }
    printf("=========================================\n");
    printf("   CONFIGURACION INICIAL DE RECURSOS      \n");
    printf("=========================================\n");
    for (r = 0; r < NUM_RECURSOS; r++) {
        do {
            printf("Ingrese las unidades disponibles de %s: ", NOMBRES_RECURSOS[r]);
            if (scanf("%d", &stock[r]) != 1) {
                int c;
                while ((c = getchar()) != '\n' && c != EOF);
                stock[r] = -1;
            }
            if (stock[r] < 0) printf("Valor invalido, intente de nuevo.\n");
        } while (stock[r] < 0);
    }
    printf("\n¡Recursos iniciales guardados!\n");
    do {
        mostrarMenu();
        if (scanf("%d", &opcion) != 1) {
            printf("Entrada invalida. Saliendo...\n");
            break;
        }
        switch (opcion) {
            case 1: {
                printf("\n--- REGISTRO DE LOS %d PRODUCTOS ---\n", MAX_PRODUCTOS);
                for (i = 0; i < MAX_PRODUCTOS; i++) {
                    printf("\nProducto %d:\n", i + 1);
                    printf("Ingrese el nombre del producto: ");
                    scanf("%49s", nombres[i]);
                    printf("Ingrese la cantidad demandada: ");
                    scanf("%d", &demandas[i]);
                    printf("Ingrese el tiempo de fabricacion por unidad (horas): ");
                    scanf("%f", &tiempoUnitario[i]);
                    printf("Recursos necesarios por cada unidad del dispositivo:\n");
                    pedirRecursosProducto(recursosUnitarios[i]);
                    activos[i] = 1;
                }
                printf("\n¡Los %d productos han sido registrados correctamente!\n", MAX_PRODUCTOS);
                break;
            }
            case 2: {
                printf("\n--- LISTADO E INVENTARIO DE PRODUCTOS ---\n");
                int hayProductos = 0;
                for (i = 0; i < MAX_PRODUCTOS; i++) {
                    if (activos[i] == 1) {
                        hayProductos = 1;
                        printf("\n[%d] Nombre: %s\n", i + 1, nombres[i]);
                        printf("    Demanda: %d unidades\n", demandas[i]);
                        printf("    Tiempo Unitario: %.2f horas\n", tiempoUnitario[i]);
                        printf("    Recursos por unidad:\n");
                        for (r = 0; r < NUM_RECURSOS; r++) {
                            printf("      - %-20s %d\n", NOMBRES_RECURSOS[r], recursosUnitarios[i][r]);
                        }
                    }
                }
                if (!hayProductos) {
                    printf("No hay productos registrados actualmente.\n");
                }
                mostrarStock(stock);
                break;
            }
            case 3: {
                char busqueda[MAX_NOMBRE];
                int encontrado = -1;
                printf("\n--- EDITAR PRODUCTO ---\n");
                printf("Ingrese el nombre exacto del producto a buscar: ");
                scanf("%49s", busqueda);
                for (i = 0; i < MAX_PRODUCTOS; i++) {
                    if (activos[i] == 1 && strcmp(nombres[i], busqueda) == 0) {
                        encontrado = i;
                        break;
                    }
                }
                if (encontrado != -1) {
                    printf("Producto encontrado en la posicion %d.\n", encontrado + 1);
                    printf("Ingrese el nuevo nombre: ");
                    scanf("%49s", nombres[encontrado]);
                    printf("Ingrese la nueva demanda: ");
                    scanf("%d", &demandas[encontrado]);
                    printf("Ingrese el nuevo tiempo unitario (horas): ");
                    scanf("%f", &tiempoUnitario[encontrado]);
                    printf("Nuevos recursos necesarios por unidad:\n");
                    pedirRecursosProducto(recursosUnitarios[encontrado]);
                    printf("¡Producto actualizado exitosamente!\n");
                } else {
                    printf("Error: Producto no encontrado.\n");
                }
                break;
            }
            case 4: {
                char busqueda[MAX_NOMBRE];
                int encontrado = -1;
                printf("\n--- ELIMINAR PRODUCTO ---\n");
                printf("Ingrese el nombre exacto del producto a eliminar: ");
                scanf("%49s", busqueda);

                for (i = 0; i < MAX_PRODUCTOS; i++) {
                    if (activos[i] == 1 && strcmp(nombres[i], busqueda) == 0) {
                        encontrado = i;
                        break;
                    }
                }
                if (encontrado != -1) {
                    activos[encontrado] = 0;
                    demandas[encontrado] = 0;
                    tiempoUnitario[encontrado] = 0.0;
                    for (r = 0; r < NUM_RECURSOS; r++) recursosUnitarios[encontrado][r] = 0;
                    printf("¡Producto eliminado exitosamente!\n");
                } else {
                    printf("Error: Producto no encontrado.\n");
                }
                break;
            }
            case 5: {
                float tiempoDisponible;
                float tiempoTotal = 0.0;
                long recursosTotales[NUM_RECURSOS] = {0};
                int viable = 1;
                printf("\n--- EVALUACION DE VIABILIDAD DE PRODUCCION ---\n");
                printf("Ingrese el tiempo total disponible en la fabrica (horas): ");
                scanf("%f", &tiempoDisponible);

                for (i = 0; i < MAX_PRODUCTOS; i++) {
                    if (activos[i] == 1) {
                        tiempoTotal += (demandas[i] * tiempoUnitario[i]);
                        for (r = 0; r < NUM_RECURSOS; r++) {
                            recursosTotales[r] += (long)demandas[i] * recursosUnitarios[i][r];
                        }
                    }
                }
                printf("\n--- RESULTADOS DEL ANALISIS ---\n");
                printf("Tiempo total requerido: %.2f horas (Disponible: %.2f horas)\n", tiempoTotal, tiempoDisponible);
                if (tiempoTotal > tiempoDisponible) {
                    printf("  ! Faltan %.2f horas\n", tiempoTotal - tiempoDisponible);
                    viable = 0;
                }
                printf("\nRecursos (requeridos / en stock):\n");
                for (r = 0; r < NUM_RECURSOS; r++) {
                    printf("  - %-20s %ld / %d", NOMBRES_RECURSOS[r], recursosTotales[r], stock[r]);
                    if (recursosTotales[r] > stock[r]) {
                        printf("  -> FALTAN %ld unidades", recursosTotales[r] - stock[r]);
                        viable = 0;
                    }
                    printf("\n");
                }
                printf("\n");
                if (viable) {
                    printf("--> ESTADO: La fabrica PUEDE cumplir con la demanda establecida con los recursos y tiempo actuales.\n");
                } else {
                    printf("--> ESTADO: La fabrica NO PUEDE cumplir con la demanda. Se rebasan los límites de tiempo o recursos disponibles.\n");
                }
                break;
            }
            case 6: {
                int recursoSel, cantidad;

                printf("\n--- AGREGAR UNIDADES A LOS RECURSOS ---\n");
                mostrarStock(stock);
                printf("Seleccione el recurso (1-%d): ", NUM_RECURSOS);
                if (scanf("%d", &recursoSel) != 1 || recursoSel < 1 || recursoSel > NUM_RECURSOS) {
                    int c;
                    while ((c = getchar()) != '\n' && c != EOF);
                    printf("Recurso invalido.\n");
                    break;
                }
                printf("Cantidad de unidades a agregar a %s: ", NOMBRES_RECURSOS[recursoSel - 1]);
                if (scanf("%d", &cantidad) != 1 || cantidad <= 0) {
                    int c;
                    while ((c = getchar()) != '\n' && c != EOF);
                    printf("Cantidad invalida.\n");
                    break;
                }
                stock[recursoSel - 1] += cantidad;
                printf("¡Se agregaron %d unidades! Nuevo stock de %s: %d\n",
                       cantidad, NOMBRES_RECURSOS[recursoSel - 1], stock[recursoSel - 1]);
                break;
            }
            case 7:
                printf("\nSaliendo del programa. ¡Hasta luego!\n");
                break;
            default:
                printf("\nOpcion invalida. Intente de nuevo.\n");
        }
    } while (opcion != 7);
    return 0;
}