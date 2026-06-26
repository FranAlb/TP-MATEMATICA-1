#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define FILAS 6
#define COLUMNAS 8
#define CANTIDAD_PELICULAS 3

#define LIBRE 0
#define RESERVADA 1
#define SELECCIONADA 2
#define FILA_PREMIUM  4

#define PRECIO_NORMAL 3500.0
#define PRECIO_PREMIUM  5500.0
#define PRECIO_3D_EXTRA 800.0

char titulos[CANTIDAD_PELICULAS][50] =
    {
        "TOY STORY 5",
        "SCARY MOVIE",
        "EL DIABLO VISTE A LA MODA 2"};

char generos[CANTIDAD_PELICULAS][30] = {
    "Animacion / Familiar",
    "Comedia de terror",
    "Comedia / drama"};

int duracion[CANTIDAD_PELICULAS] = {91, 101, 122};

char horarios[CANTIDAD_PELICULAS][4][6] = {
    {"15:00", "17:30", "20:15", ""},
    {"18:45", "22:00", "", ""},
    {"12:20", "14:00", "17:00", "20:00"}};

int cantHorarios[CANTIDAD_PELICULAS] = {3, 2, 4};

char modalidades[CANTIDAD_PELICULAS][3][20] = {
    {"2D", "3D", "Doblada"},
    {"2D", "3D", "Subtitulada"},
    {"2D", "Subtitulada"}};

int cantModalidades[CANTIDAD_PELICULAS] = {3, 2, 3};

int sala[FILAS][COLUMNAS];

int main()
{
    /* Activar numeros aleatorios con la hora actual como semilla */
    srand(time(NULL));

    int pelicula, horario, modalidad;
    int cantSeleccionada = 0;

    int selecFilas[FILAS * COLUMNAS];
    int selecColumnas[FILAS * COLUMNAS];

    float totalEntrada = 0.0;
    float totalCandy = 0.0;
    float totalFinal = 0.0;

    char codigoCandy[10] = "";

    /* Llenar la sala con estados aleatorios (libre/ocupado) */
    inicializarSala();

    printf("|======================================|\n");
    printf("|        BIENVENIDO A SHOWCASE         |\n");
    printf("|======================================|\n\n");

    mostrarCartelera();
    printf("Selecciona una pelicula (1-%d): ", CANTIDAD_PELICULAS);
    pelicula = pedirNumero(1, CANTIDAD_PELICULAS) - 1;
    /* Restamos 1 porque el  "1, 2, 3"
    pero los arrays empiezan en 0 */

    printf("\n");
    mostrarHorarios(pelicula);
    printf("Selecciona un horario (1-%d): ", cantHorarios[pelicula]);
    horario = pedirNumero(1, cantHorarios[pelicula]) - 1;

    printf("\n");
    mostrarModalidades(pelicula);
    printf("Selecciona modalidad (1-%d): ", cantModalidades[pelicula]);
    modalidad = pedirNumero(1, cantModalidades[pelicula]) - 1;

    /* Verificar si es 3D para aplicar cargo extra despues */
    int es3D = (strcmp(modalidades[pelicula][modalidad], "3D") == 0);
    /* strcmp devuelve 0 si los strings son iguales.
    Entonces es3D = 1 si la modalidad es "3D", 0 si no. */

    printf("\n");
    mostrarSala();
    seleccionarButacas(&cantSeleccionada, selecFilas, selecColumnas);

    printf("\n");
    procesarAsistentes(cantSeleccionada, selecFilas, selecColumnas, es3D, &totalEntrada);

    printf("\n");
    elegirMetodoPago(totalEntrada, &totalFinal);

    printf("\n=== SECCION CANDY BAR ===\n");
    printf("Deseas pre-comprar comida? (1=Si / 2=No): ");
    int resp = pedirNumero(1, 2);
    if (resp == 1)
    {
        // Arreglar esto
        // 1. Por que se manda total candy?
        seccionCandy(&totalCandy, codigoCandy); 
    }

    mostrarTicket(pelicula, horario, modalidad, cantSeleccionada,
                  selecFilas, selecColumnas, totalFinal, totalCandy, codigoCandy);

    printf("\nGracias por elegir SHOWCASE!\n\n");
    return 0;
}


void inicializarSala()
{
    int i, j;
    for (i = 0; i < FILAS; i++)
    {
        for (j = 0; j < COLUMNAS; j++)
        {
            /* rand() % 10 tira un numero entre 0 y 9.
               Si ese numero es menor a 4 entonces está OCUPADO (40% de chances)
               Si es 4 o mas              entonces está LIBRE   (60% de chances) */
            if (rand() % 10 < 4)
            {
                sala[i][j] = RESERVADA;
            }
            else
            {
                sala[i][j] = LIBRE;
            }
        }
    }
}

void mostrarCartelera()
{
    int i;
    printf("=== CARTELERA ===\n\n");
    for (i = 0; i < CANTIDAD_PELICULAS; i++)
    {
        printf("  [%d] %-25s | %s | %d min\n",
               i + 1,
               titulos[i],
               generos[i],
               duracion[i]);
    }
    printf("\n");
}

void mostrarHorarios(int pelicula) {
    int i;
    printf("=== HORARIOS: %s ===\n\n", titulos[pelicula]);
    for (i = 0; i < cantHorarios[pelicula]; i++) {
        printf("  [%d] %s hs\n", i + 1, horarios[pelicula][i]);
    }
    printf("\n");
}

void mostrarModalidades(int pelicula) {
    int i;
    printf("=== MODALIDADES ===\n\n");
    for (i = 0; i < cantModalidades[pelicula]; i++) {
        /* Si es 3D, avisar que tiene costo adicional */
        if (strcmp(modalidades[pelicula][i], "3D") == 0) {
            printf("  [%d] %s  (+$%.0f cargo adicional)\n",
                i + 1, modalidades[pelicula][i], PRECIO_3D_EXTRA);
        } else {
            printf("  [%d] %s\n", i + 1, modalidades[pelicula][i]);
        }
    }
    printf("\n");
}

void mostrarSala() {
    int i, j;
 
    printf("=== MAPA DE LA SALA ===\n\n");
    printf("          --- PANTALLA ---\n\n");
 
    /* Encabezado con numeros de columna */
    printf("     ");
    for (j = 0; j < COLUMNAS; j++) printf("  %d ", j + 1);
    printf("\n     ");
    for (j = 0; j < COLUMNAS; j++) printf("----");
    printf("\n");
 
    for (i = 0; i < FILAS; i++) {
        /* Letra de fila: A, B, C, D, E, F */
        printf("  %c |", 'A' + i);
 
        for (j = 0; j < COLUMNAS; j++) {
            int esPremium    = (i >= FILA_PREMIUM);
            int estaLibre    = (sala[i][j] == LIBRE);
            int estaSelec    = (sala[i][j] == SELECCIONADA);
 
            if (estaSelec) {
                printf(" [S]");
            } else if (!esPremium && estaLibre) {
                printf(" [ ]");
            } else if (!esPremium && !estaLibre) {
                printf(" [X]");
            } else if (esPremium && estaLibre) {
                printf(" [*]");
            } else {
                printf(" [#]");
            }
        }
 
        /* Etiqueta al final de cada fila */
        if (i >= FILA_PREMIUM) {
            printf("  <- PREMIUM $%.0f", PRECIO_PREMIUM);
        } else {
            printf("  <- NORMAL  $%.0f", PRECIO_NORMAL);
        }
        printf("\n");
    }
 
    printf("\n");
    printf("  : [ ] libre  [X] ocupado  [*] premium libre\n");
    printf("           [#] premium ocupado  [S] tu seleccion\n\n");
}



void seleccionarButacas(int *cantSelec, int selFilas[], int selCols[]) {
    printf("=== SELECCION DE BUTACAS ===\n\n");
    printf("Cuantas butacas queres reservar? (1-8): ");
    int cantidad = pedirNumero(1, 8);
 
    int seleccionadas = 0;
    *cantSelec = 0;
 
    while (seleccionadas < cantidad) {
        printf("\nButaca %d de %d\n", seleccionadas + 1, cantidad);
 
        char letraFila;
        int  filaIdx, colIdx;
        int  valido = 0;
 
        while (!valido) {
            /* Limpiar buffer antes de leer un caracter */
            while (getchar() != '\n');
 
            printf("  Fila (A-%c): ", 'A' + FILAS - 1);
            scanf("%c", &letraFila);
 
            /* Convertir letra a mayuscula por si escribe minuscula */
            if (letraFila >= 'a' && letraFila <= 'z') {
                letraFila = letraFila - 32;
            }
 
            printf("  Columna (1-%d): ", COLUMNAS);
            colIdx = pedirNumero(1, COLUMNAS) - 1;
 
            /* Convertir letra a indice numerico: A=0, B=1, C=2... */
            filaIdx = letraFila - 'A';
 
            /* Validacion con logica proposicional */
            if (filaIdx < 0 || filaIdx >= FILAS) {
                printf("  Fila invalida. Usa letras de A a %c.\n", 'A' + FILAS - 1);
            } else if (sala[filaIdx][colIdx] == RESERVADA) {
                printf("  Esa butaca esta ocupada. Elige otra.\n");
            } else if (sala[filaIdx][colIdx] == SELECCIONADA) {
                printf("  Ya elegiste esa butaca. Elige otra.\n");
            } else {
                valido = 1;
            }
        }
 
        /* Agregar al conjunto S de seleccionadas */
        sala[filaIdx][colIdx] = SELECCIONADA;
        selFilas[*cantSelec] = filaIdx;
        selCols[*cantSelec]  = colIdx;
        (*cantSelec)++;
        seleccionadas++;
 
        mostrarSala();
    }
}


void procesarAsistentes(int cantSelec, int selFilas[], int selCols[], int es3D, float *total) {
    int i;
    *total = 0.0;
 
    printf("=== DATOS DE ASISTENTES ===\n\n");
 
    for (i = 0; i < cantSelec; i++) {
        int   fila  = selFilas[i];
        int   col   = selCols[i];
        int   esPremium = (fila >= FILA_PREMIUM);
        float precio;
 
        /* Calcular precio base segun tipo de butaca */
        if (esPremium) {
            precio = PRECIO_PREMIUM;
        } else {
            precio = PRECIO_NORMAL;
        }
 
        /* Agregar cargo extra si la modalidad es 3D */
        if (es3D) {
            precio = precio + PRECIO_3D_EXTRA;
        }
 
        printf("--- Asistente para butaca %c%d (%s) ---\n",
               'A' + fila, col + 1, esPremium ? "PREMIUM" : "NORMAL");
 
        /* Leer nombre */
        char nombre[50];
        while (getchar() != '\n'); /* limpiar buffer */
        printf("  Nombre: ");
        fgets(nombre, 50, stdin);
        /* Eliminar el salto de linea que deja fgets al final */
        nombre[strcspn(nombre, "\n")] = '\0';
 
        /* Leer edad */
        printf("  Edad: ");
        int edad = pedirNumero(0, 120);
 
        /* Preguntar si es jubilado */
        printf("  Es jubilado? (1=Si / 2=No): ");
        int esJubilado = (pedirNumero(1, 2) == 1);
 
        /*
           Aplicar descuento con logica proposicional.
           Solo puede entrar a uno de los tres casos.
        */
        float precioFinal = precio;
        char  motivo[40]  = "precio completo";
 
        if (edad < 12) {
            precioFinal = precio * 0.50;  /* 50% off */
            strcpy(motivo, "50% desc. menor de 12");
        } else if (esJubilado) {
            precioFinal = precio * 0.50;  /* 50% off */
            strcpy(motivo, "50% desc. jubilado");
        }
 
        printf("  Precio: $%.2f -> $%.2f (%s)\n\n", precio, precioFinal, motivo);
 
        *total = *total + precioFinal;
    }
 
    printf("Subtotal entradas: $%.2f\n", *total);
}
 

void elegirMetodoPago(float total, float *totalFinal) {
    printf("=== METODO DE PAGO ===\n\n");   
    printf("  Subtotal: $%.2f\n\n", total);
    printf("  [1] Efectivo                (sin descuento)\n");
    printf("  [2] Debito / Credito comun  (sin descuento)\n");
    printf("  [3] Tarjeta Santander       (15%% descuento)\n");
    printf("  [4] Tarjeta BBVA            (10%% descuento)\n\n");
    printf("Metodo de pago (1-4): ");
 
    int metodo = pedirNumero(1, 4);
    float descuento = 0.0;
 
    if (metodo == 3) {
        descuento = 0.15;
        printf("Descuento Santander aplicado: 15%%\n");
    } else if (metodo == 4) {
        descuento = 0.10;
        printf("Descuento BBVA aplicado: 10%%\n");
    }
 
    *totalFinal = total * (1.0 - descuento);
    printf("Total a pagar: $%.2f\n", *totalFinal);
}
 

void seccionCandy(float *totalCandy, char codigo[]) {
    /* Datos del menu como arrays paralelos */
    char  nombresCandy[8][30] = {
        "Pochoclo chico",
        "Pochoclo grande",
        "Gaseosa 500ml",
        "Combo pochoclo+gaseosa",
        "Agua mineral",
        "Pepsi",
        "Coca",
        "Seven Up"
    };
    float preciosCandy[5] = {1200.0, 1800.0, 900.0, 2400.0, 600.0};
    int   cantidadesCandy[5] = {0, 0, 0, 0, 0};
 
    *totalCandy = 0.0;
    int seguir = 1;
    int i;
 
    printf("\n=== CANDY BAR ===\n\n");
 
    while (seguir) {
        printf("  Producto                  Precio   Cant\n");
        printf("  -------------------------------------------\n");
        for (i = 0; i < 5; i++) {
            printf("  [%d] %-22s $%.0f    x%d\n",
                i + 1, nombresCandy[i], preciosCandy[i], cantidadesCandy[i]);
        }
        printf("  [6] Confirmar pedido\n\n");
        printf("Opcion: ");
 
        int op = pedirNumero(1, 6);
 
        if (op == 6) {
            seguir = 0;
        } else {
            printf("Cuantos? (1-10): ");
            int cant = pedirNumero(1, 10);
            cantidadesCandy[op - 1] += cant;
        }
    }
 
    /* Calcular total del candy */
    for (i = 0; i < 5; i++) {
        *totalCandy += preciosCandy[i] * cantidadesCandy[i];
    }
 
    if (*totalCandy > 0) {
        generarCodigo(codigo);
        printf("\nTotal Candy: $%.2f\n", *totalCandy);
        printf("Codigo de retiro: [ %s ]\n", codigo);
    }
}
 

void generarCodigo(char codigo[]) {
    /* El conjunto A representado como un string */
    char conjuntoA[] = "0123456789ABCDEFGHIJKLMNOPQRSTUVWXYZ";
    int i;
 
    for (i = 0; i < 5; i++) {
        int indice = rand() % 36;   /* numero entre 0 y 35 */
        codigo[i]  = conjuntoA[indice]; /* tomar el elemento en esa posicion */
    }
    codigo[5] = '\0'; /* marcar el fin del string */
}
 

void mostrarTicket(int pelicula, int horario, int modalidad,
                   int cantSelec, int selFilas[], int selCols[],
                   float totalEntradas, float totalCandy, char codigoCandy[]) {
    int i;
 
    printf("\n");
    printf("  =============================================\n");
    printf("  ||           TICKET DE COMPRA             ||\n");
    printf("  =============================================\n\n");
 
    printf("  PELICULA  : %s\n",   titulos[pelicula]);
    printf("  GENERO    : %s\n",   generos[pelicula]);
    printf("  HORARIO   : %s hs\n", horarios[pelicula][horario]);
    printf("  MODALIDAD : %s\n",   modalidades[pelicula][modalidad]);
    printf("  DURACION  : %d min\n\n", duracion[pelicula]);
 
    printf("  BUTACAS:\n");
    for (i = 0; i < cantSelec; i++) {
        int fila = selFilas[i];
        int col  = selCols[i];
        printf("    Fila %c, Asiento %d  (%s)\n",
               'A' + fila, col + 1,
               (fila >= FILA_PREMIUM) ? "PREMIUM" : "NORMAL");
    }
 
    printf("\n  TOTAL ENTRADAS : $%.2f\n", totalEntradas);
 
    /* Mostrar candy solo si compro algo */
    if (totalCandy > 0) {
        printf("\n  CANDY BAR:\n");
        printf("    Total: $%.2f\n", totalCandy);
        printf("    Codigo de retiro: [ %s ]\n", codigoCandy);
        printf("    Presentar en ventanilla antes de ingresar.\n");
    }
 
    printf("\n  TOTAL GENERAL  : $%.2f\n", totalEntradas + totalCandy);
    printf("\n  =============================================\n");
    printf("  Buena funcion!\n");
    printf("  =============================================\n");
}
 

int pedirNumero(int min, int max) {
    int n;
    do {
        scanf("%d", &n);
        if (n < min || n > max) {
            printf("  Ingresa un numero entre %d y %d: ", min, max);
        }
    } while (n < min || n > max);
    return n;
}