#include <stdio.h>
#include <string.h>

#define MAX_PRODUCTOS 5
#define MAX_NOMBRE 50

void mostrarMenu() {
    printf(" FABRICA  \n");
    printf("1. Registrar / Inicializar productos\n");
    printf("2. Mostrar inventario y requerimientos\n");
    printf("3. Editar producto\n");
    printf("4. Eliminar producto\n");
    printf("5. Evaluar viabilidad\n");
    printf("6. Salir\n");
    printf("Seleccione una opcion: ");
}

int main() {
    char nombres[MAX_PRODUCTOS][MAX_NOMBRE];
    int demandas[MAX_PRODUCTOS];
    float tiempoUnitario[MAX_PRODUCTOS];
    float recursosUnitarios[MAX_PRODUCTOS];
    int activos[MAX_PRODUCTOS];

    int i, opcion;

    for (i = 0; i < MAX_PRODUCTOS; i++) {
        activos[i] = 0;
        demandas[i] = 0;
        tiempoUnitario[i] = 0.0;
        recursosUnitarios[i] = 0.0;
    }

    do {
        mostrarMenu();
        if (scanf("%d", &opcion) != 1) {
            printf("Entrada invalida.\n");
            break;
        }

        switch (opcion) {
            case 1: {
                printf("\nREGISTRO DE LOS 5 PRODUCTOS\n");
                for (i = 0; i < MAX_PRODUCTOS; i++) {
                    printf("\nProducto %d:\n", i + 1);
                    printf("Ingrese el nombre del producto: ");
                    scanf("%s", nombres[i]);
                    printf("Ingrese la cantidad demandada: ");
                    scanf("%d", &demandas[i]);
                    printf("Ingrese el tiempo de fabricacion por unidad (horas): ");
                    scanf("%f", &tiempoUnitario[i]);
                    printf("Ingrese los recursos necesarios por unidad: ");
                    scanf("%f", &recursosUnitarios[i]);
                    activos[i] = 1;
                }
                printf("\nLos 5 productos han sido registrados correctamente\n");
                break;
            }
            case 2: {
                printf("\nINVENTARIO DE PRODUCTOS\n");
                int hayProductos = 0;
                for (i = 0; i < MAX_PRODUCTOS; i++) {
                    if (activos[i] == 1) {
                        hayProductos = 1;
                        printf("\n[%d] Nombre: %s\n", i + 1, nombres[i]);
                        printf("    Demanda: %d unidades\n", demandas[i]);
                        printf("    Tiempo Unitario: %.2f horas\n", tiempoUnitario[i]);
                        printf("    Recurso Unitario: %.2f unidades\n", recursosUnitarios[i]);
                    }
                }
                if (!hayProductos) {
                    printf("No hay productos registrados actualmente.\n");
                }
                break;
            }
            case 3: {
                char busqueda[MAX_NOMBRE];
                int encontrado = -1;

                printf("\nEDITAR PRODUCTO\n");
                printf("Ingrese el nombre exacto del producto a buscar: ");
                scanf("%s", busqueda);

                for (i = 0; i < MAX_PRODUCTOS; i++) {
                    if (activos[i] == 1 && strcmp(nombres[i], busqueda) == 0) {
                        encontrado = i;
                        break;
                    }
                }

                if (encontrado != -1) {
                    printf("Producto encontrado en la posicion %d.\n", encontrado + 1);
                    printf("Ingrese el nuevo nombre: ");
                    scanf("%s", nombres[encontrado]);
                    printf("Ingrese la nueva demanda: ");
                    scanf("%d", &demandas[encontrado]);
                    printf("Ingrese el nuevo tiempo unitario (horas): ");
                    scanf("%f", &tiempoUnitario[encontrado]);
                    printf("Ingrese los nuevos recursos unitarios: ");
                    scanf("%f", &recursosUnitarios[encontrado]);
                    printf("¡Producto actualizado exitosamente!\n");
                } else {
                    printf("Error: Producto no encontrado.\n");
                }
                break;
            }
            case 4: {
                char busqueda[MAX_NOMBRE];
                int encontrado = -1;

                printf("\nELIMINAR PRODUCTO\n");
                printf("Ingrese el nombre exacto del producto a eliminar: ");
                scanf("%s", busqueda);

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
                    recursosUnitarios[encontrado] = 0.0;
                    printf("Producto eliminado\n");
                } else {
                    printf("Error Producto no encontrado.\n");
                }
                break;
            }
            case 5: {
                float tiempoDisponible, recursosDisponibles;
                float tiempoTotal = 0.0;
                float recursosTotales = 0.0;

                printf("\nEVALUACION DE VIABILIDAD\n");
                printf("Ingrese el tiempo total disponible en la fabrica (horas): ");
                scanf("%f", &tiempoDisponible);
                printf("Ingrese la cantidad total de recursos disponibles: ");
                scanf("%f", &recursosDisponibles);

                for (i = 0; i < MAX_PRODUCTOS; i++) {
                    if (activos[i] == 1) {
                        tiempoTotal += (demandas[i] * tiempoUnitario[i]);
                        recursosTotales += (demandas[i] * recursosUnitarios[i]);
                    }
                }

                printf("\nRESULTADOS\n");
                printf("Tiempo total requerido: %.2f horas (Disponible: %.2f horas)\n", tiempoTotal, tiempoDisponible);
                printf("Recursos totales requeridos: %.2f unidades (Disponibles: %.2f unidades)\n", recursosTotales, recursosDisponibles);

                if (tiempoTotal <= tiempoDisponible && recursosTotales <= recursosDisponibles) {
                    printf("La fabrica puede cumplir con la demanda establecida con los recursos y tiempo actuales.\n");
                } else {
                    printf("La fabrica no puede cumplir con la demanda. Se rebasan los límites de tiempo o recursos disponibles.\n");
                }
                break;
            }
            case 6:
                printf("\nSaliendo\n");
                break;
            default:
                printf("\nOpcion invalida\n");
        }
    } while (opcion != 6);

    return 0;
}