#include <ctype.h>
#include <errno.h>
#include <math.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_LIBROS 50
#define MAX_TITULO 100
#define MAX_AUTOR 100

typedef struct {
	int codigo;
	char titulo[MAX_TITULO];
	char autor[MAX_AUTOR];
	double precio;
	int stock;
} Libro;

typedef struct {
	double dinero_recaudado;
	int numero_facturas;
	int libros_vendidos;
	int vendidos_por_libro[MAX_LIBROS];
} Caja;

static int leer_linea(const char *mensaje, char *destino, size_t capacidad) {
	printf("%s", mensaje);
	if (fgets(destino, (int)capacidad, stdin) == NULL) {
		return 0;
	}

	size_t largo = strlen(destino);
	if (largo > 0 && destino[largo - 1] == '\n') {
		destino[largo - 1] = '\0';
	} else {
		int caracter;
		while ((caracter = getchar()) != '\n' && caracter != EOF) {
			/* Descarta el resto de una línea demasiado larga. */
		}
	}
	return 1;
}

static int leer_entero(const char *mensaje, int *valor) {
	char linea[64];
	char *fin;
	long numero;

	if (!leer_linea(mensaje, linea, sizeof(linea))) {
		return 0;
	}

	errno = 0;
	numero = strtol(linea, &fin, 10);
	while (isspace((unsigned char)*fin)) {
		fin++;
	}

	if (linea == fin || *fin != '\0' || errno == ERANGE ||
		numero < -2147483647L - 1 || numero > 2147483647L) {
		return -1;
	}

	*valor = (int)numero;
	return 1;
}

static int leer_decimal(const char *mensaje, double *valor) {
	char linea[64];
	char *fin;
	double numero;

	if (!leer_linea(mensaje, linea, sizeof(linea))) {
		return 0;
	}

	errno = 0;
	numero = strtod(linea, &fin);
	while (isspace((unsigned char)*fin)) {
		fin++;
	}
	if (linea == fin || *fin != '\0' || errno == ERANGE || !isfinite(numero)) {
		return -1;
	}

	*valor = numero;
	return 1;
}

static int codigo_ya_existe(const Libro libros[], int cantidad, int codigo) {
	for (int i = 0; i < cantidad; i++) {
		if (libros[i].codigo == codigo) {
			return 1;
		}
	}
	return 0;
}

static void avisar_stock_bajo(const Libro *libro) {
	if (libro->stock <= 2) {
		printf("AVISO: stock bajo para el codigo %d (%s); quedan %d ejemplares.\n",
			libro->codigo, libro->titulo, libro->stock);
	}
}

static void agregar_libro(Libro libros[], int *cantidad) {
	if (*cantidad >= MAX_LIBROS) {
		printf("El inventario ya alcanzo el limite de %d libros.\n", MAX_LIBROS);
		return;
	}

	int codigo;
	for (;;) {
		int resultado = leer_entero("Ingrese el codigo (1000-9999): ", &codigo);
		if (resultado == 0) {
			return;
		}
		if (resultado < 0 || codigo < 1000 || codigo > 9999) {
			printf("Error: el codigo debe ser un numero de 4 digitos, desde 1000.\n");
			continue;
		}
		if (codigo_ya_existe(libros, *cantidad, codigo)) {
			printf("Error: el codigo %d ya esta registrado. Ingrese otro codigo.\n", codigo);
			continue;
		}
		break;
	}

	char titulo[MAX_TITULO];
	for (;;) {
		if (!leer_linea("Ingrese el titulo del libro: ", titulo, sizeof(titulo))) {
			return;
		}
		if (titulo[0] != '\0') {
			break;
		}
		printf("El titulo no puede quedar vacio.\n");
	}

	char autor[MAX_AUTOR];
	for (;;) {
		if (!leer_linea("Ingrese el autor: ", autor, sizeof(autor))) {
			return;
		}
		if (autor[0] != '\0') {
			break;
		}
		printf("El autor no puede quedar vacio.\n");
	}

	double precio;
	for (;;) {
		int resultado = leer_decimal("Ingrese el precio (0 o mayor): ", &precio);
		if (resultado == 0) {
			return;
		}
		if (resultado < 0 || precio < 0.0) {
			printf("Error: ingrese un precio numerico no negativo.\n");
			continue;
		}
		break;
	}

	int stock;
	for (;;) {
		int resultado = leer_entero("Ingrese ejemplares en stock (mayor que 0): ", &stock);
		if (resultado == 0) {
			return;
		}
		if (resultado < 0 || stock <= 0) {
			printf("Error: el stock debe ser un numero entero mayor que 0.\n");
			continue;
		}
		break;
	}

	libros[*cantidad].codigo = codigo;
	strcpy(libros[*cantidad].titulo, titulo);
	strcpy(libros[*cantidad].autor, autor);
	libros[*cantidad].precio = precio;
	libros[*cantidad].stock = stock;
	(*cantidad)++;
	printf("Libro agregado correctamente.\n");
	avisar_stock_bajo(&libros[*cantidad - 1]);
}

static void mostrar_inventario(const Libro libros[], int cantidad) {
	if (cantidad == 0) {
		printf("El inventario esta vacio.\n");
		return;
	}

	printf("\n--- Inventario (%d/%d) ---\n", cantidad, MAX_LIBROS);
	printf("Codigo  Titulo                         Autor                          Precio     Stock\n");
	printf("------  -----------------------------  -----------------------------  ---------  -----\n");
	for (int i = 0; i < cantidad; i++) {
		printf("%4d    %-29s  %-29s  %8.2f  %5d\n",
			libros[i].codigo, libros[i].titulo, libros[i].autor,
			libros[i].precio, libros[i].stock);
		avisar_stock_bajo(&libros[i]);
	}
}

static void buscar_libro(const Libro libros[], int cantidad) {
	int codigo;
	for (;;) {
		int resultado = leer_entero("Ingrese el codigo a buscar (1000-9999): ", &codigo);
		if (resultado == 0) {
			return;
		}
		if (resultado < 0 || codigo < 1000 || codigo > 9999) {
			printf("Error: el codigo debe ser un numero de 4 digitos, desde 1000.\n");
			continue;
		}
		break;
	}

	for (int i = 0; i < cantidad; i++) {
		if (libros[i].codigo == codigo) {
			printf("\n--- Libro encontrado ---\n");
			printf("Codigo  Titulo                         Autor                          Precio     Stock\n");
			printf("------  -----------------------------  -----------------------------  ---------  -----\n");
			printf("%4d    %-29s  %-29s  %8.2f  %5d\n",
				libros[i].codigo, libros[i].titulo, libros[i].autor,
				libros[i].precio, libros[i].stock);
			return;
		}
	}

	printf("No se encontro ningun libro con el codigo %d.\n", codigo);
}

static void agregar_stock(Libro libros[], int cantidad) {
	if (cantidad == 0) {
		printf("No hay libros registrados para actualizar.\n");
		return;
	}

	int codigo;
	for (;;) {
		int resultado = leer_entero("Ingrese el codigo del libro al que agregara stock (1000-9999): ", &codigo);
		if (resultado == 0) {
			return;
		}
		if (resultado < 0 || codigo < 1000 || codigo > 9999) {
			printf("Error: el codigo debe ser un numero de 4 digitos, desde 1000.\n");
			continue;
		}
		break;
	}

	int indice = -1;
	for (int i = 0; i < cantidad; i++) {
		if (libros[i].codigo == codigo) {
			indice = i;
			break;
		}
	}
	if (indice < 0) {
		printf("No se encontro ningun libro con el codigo %d.\n", codigo);
		return;
	}

	int cantidad_agregar;
	for (;;) {
		int resultado = leer_entero("Ingrese cuantos ejemplares desea agregar: ", &cantidad_agregar);
		if (resultado == 0) {
			return;
		}
		if (resultado < 0 || cantidad_agregar <= 0) {
			printf("Error: ingrese una cantidad entera mayor que 0.\n");
			continue;
		}
		if (cantidad_agregar > 2147483647 - libros[indice].stock) {
			printf("Error: la cantidad supera el limite permitido de stock.\n");
			continue;
		}
		break;
	}

	libros[indice].stock += cantidad_agregar;
	printf("Stock actualizado para el codigo %d (%s). Nuevo stock: %d.\n",
		libros[indice].codigo, libros[indice].titulo, libros[indice].stock);
	avisar_stock_bajo(&libros[indice]);
}

static void vender_libro(Libro libros[], int cantidad, Caja *caja) {
	int indices[MAX_LIBROS];
	int unidades[MAX_LIBROS];
	int articulos = 0;
	int finalizar = 0;

	if (cantidad == 0) {
		printf("No hay libros registrados para vender.\n");
		return;
	}

	while (!finalizar) {
		int codigo;
		for (;;) {
			int resultado = leer_entero("Ingrese el codigo del libro (1000-9999): ", &codigo);
			if (resultado == 0) {
				return;
			}
			if (resultado < 0 || codigo < 1000 || codigo > 9999) {
				printf("Error: el codigo debe ser un numero de 4 digitos, desde 1000.\n");
				continue;
			}
			break;
		}

		int indice = -1;
		for (int i = 0; i < cantidad; i++) {
			if (libros[i].codigo == codigo) {
				indice = i;
				break;
			}
		}
		if (indice < 0) {
			printf("No se encontro ningun libro con el codigo %d.\n", codigo);
			continue;
		}

		int posicion_factura = -1;
		for (int i = 0; i < articulos; i++) {
			if (indices[i] == indice) {
				posicion_factura = i;
				break;
			}
		}
		int ya_seleccionados = posicion_factura >= 0 ? unidades[posicion_factura] : 0;
		int disponibles = libros[indice].stock - ya_seleccionados;
		if (disponibles <= 0) {
			printf("No quedan mas ejemplares disponibles para este libro en esta factura.\n");
			continue;
		}

		int ejemplares;
		for (;;) {
			int resultado = leer_entero("Ingrese cuantas unidades desea vender: ", &ejemplares);
			if (resultado == 0) {
				return;
			}
			if (resultado < 0 || ejemplares <= 0) {
				printf("Error: la cantidad debe ser un numero entero mayor que 0.\n");
				continue;
			}
			if (ejemplares > disponibles) {
				printf("Stock insuficiente para esta factura. Disponibles: %d.\n", disponibles);
				continue;
			}
			break;
		}

		if (posicion_factura >= 0) {
			unidades[posicion_factura] += ejemplares;
		} else {
			indices[articulos] = indice;
			unidades[articulos] = ejemplares;
			articulos++;
		}

		for (;;) {
			int opcion;
			int resultado = leer_entero("1. Agregar otro libro a esta factura\n2. Finalizar factura\nSeleccione: ", &opcion);
			if (resultado == 0) {
				return;
			}
			if (resultado < 0 || (opcion != 1 && opcion != 2)) {
				printf("Opcion no valida. Elija 1 o 2.\n");
				continue;
			}
			finalizar = (opcion == 2);
			break;
		}
	}

	double subtotal_factura = 0.0;
	double descuento_factura = 0.0;
	double total_factura = 0.0;
	printf("\n========================== FACTURA DE VENTA ==========================\n");
	printf("Codigo  Titulo                         Unidades  Precio unit.  Sin descuento  Descuento  Valor final\n");
	printf("------  -----------------------------  --------  ------------  -------------  ---------  -----------\n");
	for (int i = 0; i < articulos; i++) {
		int indice = indices[i];
		int ejemplares = unidades[i];
		double subtotal = libros[indice].precio * ejemplares;
		double descuento = ejemplares >= 3 ? subtotal * 0.10 : 0.0;
		double total = subtotal - descuento;
		subtotal_factura += subtotal;
		descuento_factura += descuento;
		total_factura += total;
		printf("%4d    %-29s  %8d  %12.2f  %13.2f  %9.2f  %11.2f\n",
			libros[indice].codigo, libros[indice].titulo, ejemplares,
			libros[indice].precio, subtotal, descuento, total);
		libros[indice].stock -= ejemplares;
	}
	printf("------------------------------------------------------------------------\n");
	printf("Total sin descuento: %.2f\n", subtotal_factura);
	printf("Descuento total:     %.2f\n", descuento_factura);
	printf("VALOR FINAL:         %.2f\n", total_factura);
	printf("=======================================================================\n");

	caja->dinero_recaudado += total_factura;
	caja->numero_facturas++;
	for (int i = 0; i < articulos; i++) {
		int indice = indices[i];
		caja->libros_vendidos += unidades[i];
		caja->vendidos_por_libro[indice] += unidades[i];
	}

	int hay_stock_bajo = 0;
	for (int i = 0; i < articulos; i++) {
		if (libros[indices[i]].stock <= 2) {
			hay_stock_bajo = 1;
			break;
		}
	}
	if (hay_stock_bajo) {
		printf("\n--- Avisos de stock bajo posteriores a la factura ---\n");
		for (int i = 0; i < articulos; i++) {
			avisar_stock_bajo(&libros[indices[i]]);
		}
	}
}

static void cerrar_caja(const Libro libros[], int cantidad, const Caja *caja) {
	printf("\n=============== CIERRE DE CAJA ===============\n");
	printf("Dinero total recaudado (descuentos incluidos): %.2f\n",
		caja->dinero_recaudado);
	printf("Numero de ventas (facturas):                  %d\n",
		caja->numero_facturas);
	printf("Libros vendidos en total:                     %d\n",
		caja->libros_vendidos);

	int mayor_vendido = 0;
	for (int i = 0; i < cantidad; i++) {
		if (caja->vendidos_por_libro[i] > mayor_vendido) {
			mayor_vendido = caja->vendidos_por_libro[i];
		}
	}
	if (mayor_vendido == 0) {
		printf("Libro mas vendido:                            Aun no hay ventas\n");
	} else {
		printf("Libro(s) mas vendido(s) (%d unidades):\n", mayor_vendido);
		for (int i = 0; i < cantidad; i++) {
			if (caja->vendidos_por_libro[i] == mayor_vendido) {
				printf("  Codigo %d - %s\n", libros[i].codigo, libros[i].titulo);
			}
		}
	}

	printf("Libros con menos de 2 ejemplares en stock:\n");
	int hay_poco_stock = 0;
	for (int i = 0; i < cantidad; i++) {
		if (libros[i].stock < 2) {
			printf("  Codigo %d - %s: %d ejemplar(es)\n",
				libros[i].codigo, libros[i].titulo, libros[i].stock);
			hay_poco_stock = 1;
		}
	}
	if (!hay_poco_stock) {
		printf("  Ninguno\n");
	}
	printf("===============================================\n");
}

static int cargar_libros_iniciales(Libro libros[]) {
	static const Libro iniciales[] = {
		{1001, "Cien anos de soledad", "Gabriel Garcia Marquez", 18.50, 6},
		{1002, "Huasipungo", "Jorge Icaza", 12.00, 2},
		{1003, "El principito", "Antoine de Saint-Exupery", 9.75, 10},
		{1004, "Rayuela", "Julio Cortazar", 21.00, 4},
		{1005, "Pedro Paramo", "Juan Rulfo", 11.25, 1}
	};
	int cantidad_inicial = (int)(sizeof(iniciales) / sizeof(iniciales[0]));

	memcpy(libros, iniciales, sizeof(iniciales));
	return cantidad_inicial;
}

int main(void) {
	Libro libros[MAX_LIBROS];
	int cantidad = cargar_libros_iniciales(libros);
	Caja caja = {0};

	for (;;) {
		int opcion;
		printf("\n=== Inventario de libros ===\n");
		printf("1. Agregar libro\n");
		printf("2. Mostrar inventario\n");
		printf("3. Buscar libro por codigo\n");
		printf("4. Vender libro\n");
		printf("5. Agregar stock por codigo\n");
		printf("6. Cerrar caja y salir\n");

		int resultado = leer_entero("Seleccione una opcion: ", &opcion);
		if (resultado == 0) {
			break;
		}
		if (resultado < 0) {
			printf("Opcion no valida; ingrese un numero.\n");
			continue;
		}

		switch (opcion) {
			case 1:
				agregar_libro(libros, &cantidad);
				break;
			case 2:
				mostrar_inventario(libros, cantidad);
				break;
			case 3:
				buscar_libro(libros, cantidad);
				break;
			case 4:
				vender_libro(libros, cantidad, &caja);
				break;
			case 5:
				agregar_stock(libros, cantidad);
				break;
			case 6:
				cerrar_caja(libros, cantidad, &caja);
				printf("Caja cerrada. Hasta luego.\n");
				return 0;
			default:
				printf("Opcion no valida. Elija del 1 al 6.\n");
		}
	}

	return 0;
}
