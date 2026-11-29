/*Nombre: Joel Caiza
Fecha: 04/10/2026
Crear un programa para registrar ventas y su stock*/
#include<stdio.h>
#include<conio.h>
#include<ctype.h>
int main(int argc, char const *argv[])
{
    int ID=0,Stock=0,Venta=0,C=0,M=0,S=0;
    float Precio=0,PrecioFinal=0,PrecioTotal=0;
    char Nombre[30];
    printf("Bienvenido al sistema de ventas \nIngrese los datos");
    printf("\nID del producto ");
    scanf("%d",&ID);
    printf("Nombre del producto ");
    scanf(" %s", Nombre);
    printf("Cantidad en stock ");
    scanf("%d",&Stock);
    printf("Ingrese el precio por unidad ");
    scanf("%f",&Precio);
    do
    {
        printf("\nIngrese deacuerdo a la opcion \n1.-Informacion del producto. \n2.-Venta. \n3.-Reabastecer. \n4.-Ganancias. \n5.-Cerrar programa \n");
        scanf("%d",&M);
        switch (M)
        {
        case 1:
            printf("ID= %d \nNombre= %s \nStock= %d \nPrecio= %f",ID,Nombre,Stock,Precio);
            break;
        case 2:
            printf("Ingrese la cantidad a vender ");
            scanf("%d",&Venta);
            if (Venta<=Stock){
                Stock=Stock-Venta;
                PrecioFinal=Precio*Venta;
                printf("Total ganado= %f",PrecioFinal);
                PrecioTotal=PrecioTotal+PrecioFinal;
            }
            else{
                printf("Sin stock");
            }
            break;
        case 3:
            printf("Ingrese la cantidad a reabastecer ");
            scanf("%d",&S);
            Stock=Stock+S;
            break;
        case 4:
            printf("Ganancias totales = %f",PrecioTotal);
            break;
        case 5:
            C=+1;
            break;
        default:
            break;
        } 
    } while (C==0);  
    return 0;
}