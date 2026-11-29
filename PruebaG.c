#include <stdio.h>
#include <string.h> // Necesario para strcmp

#define MAX_PRODUCTOS 10

int main() {
    char nombres[MAX_PRODUCTOS][20];
    float valor[MAX_PRODUCTOS];
    int productos = 0;
    int opc1, seguir = 1;
    int i;

    // 1. Solicitar la cantidad inicial de productos con validación (sin salir de golpe)
    do {
        printf("Cuantos productos desea ingresar? (Maximo 10): ");
        scanf("%d", &productos);

        if (productos <= 0 || productos > MAX_PRODUCTOS) {
            printf("\nCantidad incorrecta. Debe ser un numero entre 1 y 10. Intente de nuevo.\n\n");
        }
    } while (productos <= 0 || productos > MAX_PRODUCTOS);

    // 2. Ingresar nombres y precios iniciales
    for (i = 0; i < productos; i++) {
        printf("\nIngrese el nombre del producto %d: ", i + 1);
        scanf("%19s", nombres[i]); // Limitar tamaño para evitar desbordamiento

        do {
            printf("Ingrese el precio de %s (maximo 10): ", nombres[i]);
            scanf("%f", &valor[i]);

            if (valor[i] <= 0 || valor[i] > 10) {
                printf("Valor incorrecto. No se permiten valores negativos ni mayores a 10. Intente de nuevo.\n");
            }
        } while (valor[i] <= 0 || valor[i] > 10);
    }

    // 3. Menú de operaciones
    do {
        printf("\n================ MENU DE INVENTARIO ================\n");
        printf("1. Calcular el precio total del inventario\n");
        printf("2. Encontrar el producto mas caro y el mas barato\n");
        printf("3. Calcular el precio promedio de todos los productos\n");
        printf("4. Buscar un producto por su nombre y mostrar su precio\n");
        printf("5. Salir\n");
        printf("Seleccione una opcion: ");
        scanf("%d", &opc1);

        switch (opc1) {
            case 1: {
                float totalI = 0.0;
                for (i = 0; i < productos; i++) {
                    totalI += valor[i];
                }
                printf("\nEl precio total del inventario es: %.2f\n", totalI);
                break;
            }
            case 2: {
                int mas_caro = 0;
                int mas_barato = 0;

                for (i = 1; i < productos; i++) {
                    if (valor[i] > valor[mas_caro]) {
                        mas_caro = i;
                    }
                    if (valor[i] < valor[mas_barato]) {
                        mas_barato = i;
                    }
                }
                printf("\nProducto mas caro: %s (Precio: %.2f)\n", nombres[mas_caro], valor[mas_caro]);
                printf("Producto mas barato: %s (Precio: %.2f)\n", nombres[mas_barato], valor[mas_barato]);
                break;
            }
            case 3: {
                float suma = 0.0;
                for (i = 0; i < productos; i++) {
                    suma += valor[i];
                }
                float promedio = suma / productos;
                printf("\nEl precio promedio de los productos es: %.2f\n", promedio);
                break;
            }
            case 4: {
                char buscar[20];
                int encontrado = -1;

                printf("\nIngrese el nombre del producto a buscar: ");
                scanf("%19s", buscar);

                for (i = 0; i < productos; i++) {
                    // strcmp compara dos cadenas; devuelve 0 si son iguales
                    if (strcmp(nombres[i], buscar) == 0) {
                        encontrado = i;
                        break;
                    }
                }

                if (encontrado != -1) {
                    printf("¡Producto encontrado! %s cuesta: %.2f\n", nombres[encontrado], valor[encontrado]);
                } else {
                    printf("Producto no encontrado en el inventario.\n");
                }
                break;
            }
            case 5:
                printf("\nSaliendo del programa. ¡Hasta luego!\n");
                seguir = 0;
                break;
            default:
                printf("\nOpcion invalida. Intente de nuevo.\n");
                break;
        }
    } while (seguir == 1);

    return 0;
}