#include <stdio.h>
#include <stdlib.h>
#include <string.h>

/* Estructura que guarda los datos de cada persona */
struct Persona {
    char nombre[50];
    char cargo[50];
};

/* Editor con texto dinámico que puede crecer con realloc */
struct Editor {
    char *mensaje;
    int tam;
};

/* Crear mensaje con buffer dinámico */
char* capturarTexto() {
    char buffer[256];
    char *mensaje = (char*)malloc(1);
    mensaje[0] = '\0';

    printf("Ingrese el mensaje (doble ENTER para terminar):\n");

    while (1) {
        fgets(buffer, 256, stdin);
        if (strcmp(buffer, "\n") == 0) break;

        buffer[strcspn(buffer, "\n")] = '\0';

		// Reasignar memoria al tamaño necesario
        mensaje = (char*)realloc(mensaje, strlen(mensaje) + strlen(buffer) + 2);
        if (!mensaje) {
            printf("Error de memoria.\n");
            exit(1);
        }

        if (strlen(mensaje) == 0)
            strcpy(mensaje, buffer);
        else {
            strcat(mensaje, " ");
            strcat(mensaje, buffer);
        }
    }

    return mensaje;  //Regresa la cadena construida dinamicamente
}

/* Realiza busqueda y remplezo dentro del mensaje dinamico
con puntero doble para modificar el original */
void modificarMensaje(char **mensaje) {
    char buscar[50], reemplazar[50];
    printf("Texto a buscar: ");
    fgets(buscar, 50, stdin);
    buscar[strcspn(buscar, "\n")] = '\0';

    printf("Texto de reemplazo: ");
    fgets(reemplazar, 50, stdin);
    reemplazar[strcspn(reemplazar, "\n")] = '\0';

	// cadena con el mensaje modificado
    char *nuevo = (char*)malloc(1);
    nuevo[0] = '\0';

    char *inicio = *mensaje, *pos;
    int tamNuevo = 1;

    while ((pos = strstr(inicio, buscar)) != NULL) {
        int antes = pos - inicio;

		// Reasigna tamaño considerando el reemplazo
        tamNuevo += antes + strlen(reemplazar) + 1;
        nuevo = (char*)realloc(nuevo, tamNuevo);

        strncat(nuevo, inicio, antes);
        strcat(nuevo, reemplazar);

        inicio = pos + strlen(buscar);
    }

    tamNuevo += strlen(inicio) + 1;
    nuevo = (char*)realloc(nuevo, tamNuevo);
    strcat(nuevo, inicio);

	//Remplazo del mensaje original
    free(*mensaje);
    *mensaje = nuevo;

    printf("[Reemplazo exitoso]\n");
}


/* VARIABLES GLOBALES PARA LA LISTA DINÁMICA DE PERSONAS */
struct Persona *lista = NULL;  	 // Apuntador a arreglo dinámico
int totalPersonas = 0;           // Cantidad de personas registradas

void agregarPersona() {
    printf("¿Cuantas personas desea registrar?: ");
    scanf("%d", &totalPersonas);
    getchar();

	//Memoria dinamica para n personas
    lista = (struct Persona*)malloc(totalPersonas * sizeof(struct Persona));

    for (int i = 0; i < totalPersonas; i++) {
        printf("\nPersona #%d\n", i + 1);

        printf("Nombre: ");
        fgets(lista[i].nombre, 50, stdin);
        lista[i].nombre[strcspn(lista[i].nombre, "\n")] = '\0';

        printf("Cargo: ");
        fgets(lista[i].cargo, 50, stdin);
        lista[i].cargo[strcspn(lista[i].cargo, "\n")] = '\0';
    }
}


/* Genera el documento */
void generarDocumentos(char *mensaje) {
    if (mensaje == NULL || lista == NULL) {
        printf("\nDebe capturar mensaje y personas primero.\n");
        return;
    }

    for (int i = 0; i < totalPersonas; i++) {

        /* Mostrar en pantalla */
        printf("\n=============================================\n");
        printf("Documento para: %s , Cargo: %s \n", lista[i].nombre, lista[i].cargo);
        printf("-----------------------------\n");
        printf("%s\n", mensaje);
        printf("===============================================\n");

        /* Guardar archivo */
        char nombreArchivo[80];
        sprintf(nombreArchivo, "Documento_%d.txt", i + 1);

        FILE *f = fopen(nombreArchivo, "w");
        if (f) {
            fprintf(f, "Destinatario:\n");
            fprintf(f, "Nombre: %s\n", lista[i].nombre);
            fprintf(f, "Cargo : %s\n\n", lista[i].cargo);
            fprintf(f, "Mensaje:\n%s\n", mensaje);
            fclose(f);
        }
    }

    printf("\nDocumentos generados en archivos.\n");
}


/* PROGRAMA PRINCIPAL  */

int main() {
    int opcion;
    char *mensaje = NULL;	//mensaje dinamico base

    do {
        printf("\n========= MENU =========\n");
        printf("1. Crear mensaje\n");
        printf("2. Modificar mensaje (buscar/reemplazar)\n");
        printf("3. Capturar personas\n");
        printf("4. Generar y mostrar documentos\n");
        printf("0. Salir\n");
        printf("Seleccione: ");
        scanf("%d", &opcion);
        getchar();

        switch (opcion) {
            case 1:
                mensaje = capturarTexto();
                break;

            case 2:
                if (mensaje == NULL) printf("\nPrimero capture un mensaje.\n");
                else modificarMensaje(&mensaje);
                break;

            case 3:
                agregarPersona();
                break;

            case 4:
                generarDocumentos(mensaje);
                break;

            case 0:
                printf("\nSaliendo...\n");
                break;

            default:
                printf("\nOpcion no valida.\n");
        }

    } while (opcion != 0);

	/* Libera memoria utilizada */
    free(mensaje);
    if (lista) free(lista);

    return 0;
}

