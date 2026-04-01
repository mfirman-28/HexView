#include <stdio.h>
#include <string.h>
#include <ctype.h>

void visualizarhex(FILE* fichIn, FILE* fichOut, int modo);

FILE* leerfich(char nombre[]);

FILE* escribirfich(char nombre[]);

void binario(unsigned char c);

int main(){
    
    FILE* f_in;
    FILE* f_out;

    char nombre[99+1];
    int modo;

    printf("Inroduce el nombred del archivo: \n");
    printf("> ");
    fgets(nombre, sizeof(nombre), stdin);
    nombre[strcspn(nombre, "\n")] = '\0';
    printf("\n");

    printf("Modo de uso: terminal (1), %s.txt (2) \n", nombre);
    printf("> ");
    scanf("%d", &modo);

    f_in = leerfich(nombre);
    if(f_in == NULL) return 1;

    f_out = escribirfich(nombre);
    if(f_out == NULL) return 2;

    visualizarhex(f_in, f_out, modo);

    fclose(f_in);
    fclose(f_out);

    return 0;
}

FILE* leerfich(char nombre[]){
    FILE* f_in = fopen(nombre, "rb");
    if(f_in == NULL){
        perror("Error al leer el archivo");
    }

    return f_in;
}

FILE* escribirfich(char nombre[]){
    int pos = strcspn(nombre, ".");
    memmove(&nombre[pos], &nombre[pos + 1], strlen(&nombre[pos + 1]) + 1);
    strcat(nombre, ".txt");

    FILE* f_out = fopen(nombre, "w");
    if(f_out == NULL){
        perror("Error al escribir el archivo");
    }

    return f_out;
}

void binario(unsigned char c){
    for(int i = 7; i >= 0; i--){
        int bit = (c >> i) & 1;
        printf("%d",bit);
    }

    printf("   ");
}

void visualizarhex(FILE* fichIn, FILE* fichOut, int modo){

    unsigned char buffer[16];
    int lineas = 0;
    size_t bytesrestantes;

    if(modo == 1){
        while((bytesrestantes = fread(buffer, 1, 16, fichIn)) > 0){

            for(int i = 0; i < bytesrestantes; i++){
                //printf("%02X -> ", buffer[i]);
                //binario(buffer[i]);
                printf("%02X   ", buffer[i]);
            }

            printf("\n\n");

            lineas++;
            if(lineas % 16 == 0) printf("\n\n");

        }
    }else if(modo == 2){
        while((bytesrestantes = fread(buffer, 1, 16, fichIn)) > 0){

            for(int i = 0; i < bytesrestantes; i++){
                fprintf(fichOut, "%02X   ", buffer[i]);
            }

            fprintf(fichOut, "\n\n");

            lineas++;
            if(lineas % 16 == 0) fprintf(fichOut, "\n\n");

            //printf("Imprimiendo\n");       

        }
    }
}