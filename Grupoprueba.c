/*Descripción del Problema: Una tienda desea implementar un programa en C que permita gestionar su inventario de productos. El programa debe recibir los nombres de los productos y sus precios, para luego realizar varias operaciones, tales como: 

Calcular el precio total del inventario. 

Encontrar el producto más caro y el más barato. 

Calcular el precio promedio de todos los productos. 

Buscar un producto por su nombre y mostrar su precio. 

Antes de comenzar a programar debe responder a las siguientes preguntas: 

¿Cómo manejarías la relación entre los nombres y los precios de los productos? 

¿Cómo podrías hacerlo si no puedes usar estructuras ni punteros? 

¿Podría existir más de una alternativa de solución al problema? 

¿Qué alternativa podría ser más eficiente o adecuada para este problema? 

Requerimientos: 

Usar arreglos para almacenar los nombres y precios de los productos. 

El número máximo de productos que el sistema debe manejar es 10. 

No se deben utilizar estructuras ni punteros. 

Instrucciones: 

Considerar múltiples soluciones antes de implementar el código. Hay varias formas de abordar este problema utilizando diferentes estructuras o enfoques con arreglos. 

Proponer al menos dos alternativas de solución y discutir cuál de ellas es la más eficiente o adecuada según el contexto antes de iniciar la programación. */





#include <stdio.h>
#define n_productos 10

int main(int argc, char const *argv[])
{
    char nombres[n_productos][20];
    float valor[10] ;
    float TotalI=0.0, ValorP=0.0;
    int mas_caro=0  ,mas_barato=0;
    int seguir=0, opc1=0;
    int  productos=0;
    int i;
    int encontrado=-1;
    char localizar_nombre[n_productos];

    printf("Cuantos productos desea ingresar ? (solo hasta 10)");
    scanf("%d",&productos);

    if (productos <= 0 || productos > 10  )
    {
        printf("Cantidad incorrecta ,solo entre 1 y 10\n");
    }    

    do
    {     
        printf("1.calcular el precio total del inventario");
        printf("2.Encontra el producto mas caro y el mas barato");
        printf("3.calcular el precio promedio de todos los productos");
        printf("4.Buscar un producto por su nombre y mostrar su precio ");

        printf("selelcione una opcion");
        scanf("%d",&opc1);

        switch (opc1)
        {
        case 1:
        TotalI=0.0;
        for ( i = 0; i < productos; i++)
        {

            
             printf ("Ingrese el nombre de el producto");
             scanf("%s", nombres[i]);

            
             
            do
            {
            printf("Inrese el precio de %s", nombres[i]);
            scanf("%f",&valor[i]);  

            if (valor [i] <= 0  ||  valor[i] > 10 );
             {
                printf ("El valor es incorrecto intente de nuevo: no valores negativos , solo hasta 10");
             }
            } while (valor [i] <= 0  ||  valor[i] > 10 );
            
             
            
            

        }
        
            
        for ( i = 0; i < productos; i++)
        {
             TotalI+= valor[i];
         
        }
            break;
        
        case 2 : 

            mas_caro=0;
            mas_barato=0;

            for ( i = 0; i < productos; i++)
            {
                if (valor[i] > valor [mas_caro]);
                {
                    mas_caro = i;
                }
                
            }

            if (valor[i] < valor [mas_barato]);
            {
                mas_barato= i;
            }
            
        case 3:
            
            if (productos > 0)
            {
                ValorP = TotalI / productos;

            }else {

                ValorP=0;
            }

        case 4:

            printf("Ingrese el nombre del producto");
            scanf("%s",nombres[i]);



        
        


            
            
            
        
        
            
            
        

        break;

    
        default:
            break;
        }
        




    } while (seguir=1);
    


    return 0;
}
