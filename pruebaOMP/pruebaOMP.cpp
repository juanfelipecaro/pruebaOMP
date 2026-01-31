// pruebaOMP.cpp : Este archivo contiene la función "main". La ejecución del programa comienza y termina ahí.
//

#include <iostream>
#include <omp.h>

#define N 10000 //tamaño de los arreglos
#define chunk 100 //tamaño del bloque de iteraciones
#define mostrar 10 //cantidad de elementos a imprimir por arreglo

void imprimeArreglo(float *d); //se declara función para imprimir el arreglo

int main()
{
    std::cout << "Sumando en paralelo!\n";
    float a[N], b[N], c[N]; //se crean los 3 arreglos de tamaño N
    int i;

    for (i = 0; i < N; i++) { //En este for se llenan los arreglos a y b
        a[i] = i*10;
        b[i] = (i+3) * 3.7;
    }
    int pedazos = chunk;
    double inicio, fin, tiempo;

    inicio = omp_get_wtime(); //iniciar a contar el tiempo

    //las siguientes líneas indican que el sigiuente for se ejecutará en paralelo. los arreblos a,b y c se comparten por todos los hilos. 
    //Cada hilo tiene su propia copia privada de i para evitar condición de carrera
    //Schedule define cómo se van a repartir las iteraciones. Por ejemplo para chunk = 100, las iteraciones se reparten de 100 en 100
    #pragma omp parallel for \
    shared(a,b,c,pedazos) private(i) \
    schedule(static,pedazos)

    for (i = 0; i < N; i++) {
        c[i] = a[i]+b[i];
    }

    fin = omp_get_wtime(); //dejar de contar
    tiempo = fin - inicio; //restar para definir el tiempo que tardó el proceso

    //A continuación se imprimen los resultados de a, b y c. Muestra los primeros "mostrar" valores.
    std::cout << "Imprimiendo los primeros" << mostrar << " valores del arreglo a: "<< std::endl;
    imprimeArreglo(a);

    std::cout << "Imprimiendo los primeros" << mostrar << " valores del arreglo b: " << std::endl;
    imprimeArreglo(b);

    std::cout << "Imprimiendo los primeros" << mostrar << " valores del arreglo c: " << std::endl;
    imprimeArreglo(c);

    std::cout << "Tiempo: " << tiempo << std::endl;

    //#ifdef _OPENMP
    //    std::cout << "Todo bien, todo bien!" << std::endl;
    //#endif // DEBUG

}

void imprimeArreglo(float* d) { //Recorre el valor con la cantidad "mostrar" a imprimir e imprime los valores de los arreglos separados por guión (-)
    for (int x = 0; x<mostrar; x++)
        std::cout << d[x] << " - ";
    std::cout << std::endl;
}

// Ejecutar programa: Ctrl + F5 o menú Depurar > Iniciar sin depurar
// Depurar programa: F5 o menú Depurar > Iniciar depuración

// Sugerencias para primeros pasos: 1. Use la ventana del Explorador de soluciones para agregar y administrar archivos
//   2. Use la ventana de Team Explorer para conectar con el control de código fuente
//   3. Use la ventana de salida para ver la salida de compilación y otros mensajes
//   4. Use la ventana Lista de errores para ver los errores
//   5. Vaya a Proyecto > Agregar nuevo elemento para crear nuevos archivos de código, o a Proyecto > Agregar elemento existente para agregar archivos de código existentes al proyecto
//   6. En el futuro, para volver a abrir este proyecto, vaya a Archivo > Abrir > Proyecto y seleccione el archivo .sln
