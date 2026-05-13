#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "DataStructs.c"
#define MAXLINEA 2048
#define MAXP1 256
#define MAXP2 1024

//funcion que parsea lo mas importante de cada linea, ignora hostname, timestamps, etc
int parseLinea(char parte1[MAXP1], char parte2[MAXP2], char linea[MAXLINEA]){
    char* iniProc, *finProc, *iniMens, *finMens, *espacio;
    int i=0;
    //extraer el nombre de proceso (parte1)
    for(; linea[i] != '[' && i!=MAXLINEA; i++){
        if(linea[i] == ' ') {
            espacio = &linea[i];
            iniProc = espacio+1;
            continue;
        }
        finProc = &linea[i];

    }
    //strncpy()
    if(i==MAXLINEA) { return 1;}
    strncpy(parte1, iniProc, (finProc-iniProc)+1);
    parte1[(finProc-iniProc)+1] = '\0';
    //printf("FuncionParte1: %s\n", parte1);
    for(; linea[i] != ']'; i++){
        if(i==MAXLINEA) {
            break;
            return 1;
        }
    }
    //extraer el mensaje (parte2)
    iniMens = (&linea[i])+3;
    for(;linea[i] != '\0'; i++){   
        if(i==MAXLINEA) {
            break;
            //printf("\n\n\nerror de tamañoo\n");
            return 1;
        }
    }

    finMens = (&linea[i])-1;
    int tamP2 = finMens-iniMens;
    //printf("tamaño p2: %i\n", tamP2);
    if(finMens-iniMens >= MAXP2) tamP2 = MAXP2-1;
    strncpy(parte2, iniMens, tamP2);
    parte2[tamP2] = '\0';
    return 0;
    //printf("parte 2: %s\n", parte2);
}

int main(int argc, char* argv[]){
    FILE *archivo;
    char linea[MAXLINEA], lineaAnt[MAXLINEA];
    lineaAnt[0] = '\0';
    archivo = fopen("install.log", "r");
    if(archivo == NULL) printf("error archivo\n");
    int lineaN =0;
    //instancia un mapa para almacenar y ordenar los parametros extraidos
    unsigned int N = atoi(argv[1]);
    Mapa* mapPatron = malloc(sizeof(Mapa));
    initMapa(mapPatron);
    printf("MAPA: \ncapAct:%i, Cmax:%i\n", mapPatron->capAct, mapPatron->capMax);
    
    //bucle para leer cada linea, parsearla y indexar los parametros en la estructura mapa
    while(fgets(linea, sizeof(linea), archivo)){
        char parte1[MAXP1], parte2[MAXP2];
        lineaN++;
        //printf("\n----------LINEA #%i\n", lineaN);
        if((linea[0]!='2' && linea[0]!='1')){        // en caso una linea sea la continuacion de la anterior
            //printf("\n---continuacion anterioir\n");
            int sizeL =0;
            for(; lineaAnt[sizeL] != '\0'&& sizeL<MAXLINEA; sizeL++){}

            for(int i =0; linea[i] != '\0'&& sizeL<MAXLINEA; sizeL++, i++){   
                lineaAnt[sizeL] = linea[i];
            }
            //printf("Size pos: %i", sizeL);
            lineaAnt[sizeL] = '\0';
        } else {
            if(lineaN != 1){
                parseLinea(parte1, parte2, lineaAnt);  // parseo
                long t1 = insertarPatron(mapPatron, parte1);    //insercion
                if (t1 == -1 ) printf("---Error insertando 1\n");
                //else printf("---test: \nclave: %s, valor: %u\n", mapPatron->lista[t1].string, mapPatron->lista[t1].conteo);
                long t2 = insertarPatron(mapPatron, parte2); //insercion
                if (t2 == -1 ) printf("---Error insertando 2\n");
                //else printf("---test: \nclave: %s, valor: %u\n", mapPatron->lista[t2].string, mapPatron->lista[t2].conteo);
            }
            int sizeL =0;
            for(; linea[sizeL] != '\0'|| sizeL==MAXLINEA; sizeL++){   
                lineaAnt[sizeL] = linea[sizeL];
            }
            lineaAnt[sizeL++] = '\0';

        }        
    }
    //parseo e insercion de la ultima linea
    char parte1[MAXP1], parte2[MAXP2];
    parseLinea(parte1, parte2, lineaAnt);
    long t1 = insertarPatron(mapPatron, parte1);
    if (t1 == -1 ) printf("---Error insertando 1\n");
    long t2 = insertarPatron(mapPatron, parte2);
    if (t2 == -1 ) printf("---Error insertando 2\n");

    printMapa(mapPatron); //funcion print para debug

    //para preparar la consulta se ordena la estructura
    qsort(mapPatron->lista, mapPatron->capAct, sizeof(ParValor), comparar);
    //la funcion de busqueda hace la consulta al mapa 
    busqueda(mapPatron, N);

    return 0;
}