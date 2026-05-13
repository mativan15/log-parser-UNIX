#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#define INI_MAXCAP 2048

typedef struct{
    unsigned int conteo;
    char* string;
} ParValor;

typedef struct {
    ParValor* lista;
    unsigned int capAct;
    unsigned int capMax;
} Mapa;

void initMapa(Mapa* mapPatron){
    mapPatron->capMax = INI_MAXCAP;
    mapPatron->capAct = 0;
    mapPatron->lista = malloc(sizeof(ParValor)*INI_MAXCAP);
}

// funcion de busqueda que retorna el indice del patron indexado o -1 si no existe aun
long buscarPatron(Mapa* mapPatron, char* patronParam){
    for(unsigned int i=0; i < mapPatron->capAct; i++){
        if(strcmp(patronParam, mapPatron->lista[i].string)==0){
            //printf("\nencontradooo, devuelve %u\n", i);
            return (long)i;
        }
    }
    return -1; 
}

long insertarPatron(Mapa* mapPatron, char* patronParam){
    long index = buscarPatron(mapPatron, patronParam); // busqueda
    if(index== -1l){ //en caso no fue encontrado
        index = mapPatron->capAct;
        if(index<mapPatron->capMax){  // si hay espacio lo inserta normalmente
            //printf("\ncapSufi\n"); 
            mapPatron->lista[index].string= strdup(patronParam);
            mapPatron->lista[index].conteo= 1; 
            printf("insertada %s en %li\n", mapPatron->lista[index].string, index);
            mapPatron->capAct++;
            return index;
        } else {                     // sino hace un resize, duplicando la capacidad y volviendo a intentar
            unsigned int cap2 = mapPatron->capMax*2;
            ParValor* temp = realloc(mapPatron->lista, sizeof(ParValor)*cap2);
            if(!temp) return -1;
            mapPatron->capMax = cap2;
            mapPatron->lista = temp;
            printf("RESIZE NUEVO MAPA: \ncapAct:%i, Cmax:%i\n", mapPatron->capAct, mapPatron->capMax);
            return insertarPatron(mapPatron, patronParam);
        }
       
    } 
    //en caso si existia, incrementa el contador
    mapPatron->lista[index].conteo++;
    printf("\nincrementado %s a %u en %li\n", mapPatron->lista[index].string, mapPatron->lista[index].conteo, index);
    return index;
}

//print para debug
void printMapa(Mapa* mapPatron){
    printf("MAPA: \ncapAct:%i, Cmax:%i\n", mapPatron->capAct, mapPatron->capMax);
    for(unsigned int i=0; i < mapPatron->capAct; i++){
        printf("clave: %s, valor: %i\n", mapPatron->lista[i].string, mapPatron->lista[i].conteo);
    }
}
// liberar la memoria
void freeMem(Mapa* mapPatron){
    for(unsigned int i=0; i < mapPatron->capAct; i++)
        free(mapPatron->lista[i].string);
    free(mapPatron->lista);
}
//comparador usado en la funcion qsort, usa el criterio de conteo
int comparar(const void* prim, const void*seg){
    ParValor* p1 = (ParValor*) prim;
    ParValor* p2 = (ParValor*) seg;
    return p2->conteo-p1->conteo;
}

//funcion de consulta del top N patrones mas comunes
void busqueda(Mapa* mapPatron, unsigned int N){
    FILE*  archivoResu = fopen("TopPatrones.txt", "w"); //archivo de salida

    if(N > mapPatron->capAct)N=mapPatron->capAct;
    for(unsigned int i =0; i<N;i++){
        printf("#%u: %s -> %u\n", i+1, mapPatron->lista[i].string, mapPatron->lista[i].conteo); // imprime en consola
        fprintf(archivoResu, "#%u: %s -> %u\n", i+1, mapPatron->lista[i].string, mapPatron->lista[i].conteo); //escribe en .txt
    }
    fclose(archivoResu);
}