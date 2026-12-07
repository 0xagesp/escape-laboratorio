#include "Laboratorio.h"

lab::lab(){

}

void lab::cargarmapa(){
    hab.push_back({0, "Criogenia", 100, 100, 200, 150});
    hab.push_back({1, "Laboratorio 1", 350, 100, 200, 150});
    hab.push_back({2, "Laboratorio 2", 600, 100, 200, 150});
    hab.push_back({3, "Almacen", 350, 300, 200, 150});
    hab.push_back({4, "Servidores", 600, 300, 200, 150});
    hab.push_back({5, "Ventilacion", 350, 500, 200, 150});
    hab.push_back({6, "Laboratorio 3", 600, 500, 200, 150});
    hab.push_back({7, "Control de Seguridad", 850, 500, 200, 150});
    hab.push_back({8, "Cuarto de Maquinas", 850, 700, 200, 150});
    hab.push_back({9, "Hangar", 1100, 700, 200, 150});

    puertas.push_back({0, 0, 1, true});
    puertas.push_back({1, 1, 2, true});
    puertas.push_back({2, 1, 3, true});
    puertas.push_back({3, 2, 4, true});
    puertas.push_back({4, 3, 4, true});
    puertas.push_back({5, 3, 5, true});
    puertas.push_back({6, 4, 6, true});
    puertas.push_back({7, 5, 6, true});
    puertas.push_back({8, 6, 7, true});
    puertas.push_back({9, 7, 8, true});
    puertas.push_back({10, 8, 9, true});
    puertas.push_back({11, 4, 7, true});

    //horizontales
    pasillos.push_back({0, 300, 160, 50, 30});
    pasillos.push_back({1, 550, 160, 50, 30});
    pasillos.push_back({2, 550, 360, 50, 30});
    pasillos.push_back({3, 550, 560, 50, 30});
    pasillos.push_back({4, 800, 560, 50, 30});
    pasillos.push_back({5, 1050, 760, 50, 30});

    //verticales
    pasillos.push_back({6, 435, 250, 30, 50});
    pasillos.push_back({7, 685, 250, 30, 50});
    pasillos.push_back({8, 435, 450, 30, 50});
    pasillos.push_back({9, 685, 450, 30, 50});
    pasillos.push_back({10, 935, 650, 30, 50});

    //Servidores a control de seguridad
    pasillos.push_back({11, 800, 360, 100, 30});
    pasillos.push_back({12, 885, 390, 30, 110});
}

void lab::mostrarHab(){
    for(int i=0; i<hab.size(); i++){
        cout << "Habitacion: " << hab[i].nombre << endl;
        cout << "ID: " << hab[i].id << endl;
        cout << "Posicion: (" << hab[i].x << ", " << hab[i].y << ") " << endl;
        cout << endl;
    }
}

void lab::mostrarpasillos(){
    cout << "--- Pasillos ---" << endl;
    for(int i=0; i<pasillos.size(); i++){
        cout << "ID: " << pasillos[i].id << endl;
        cout << "Posicion: (" << pasillos[i].x << ", " << pasillos[i].y << ") " << endl;
        cout << "Tamanio: " << pasillos[i].alto << "x" << pasillos[i].ancho << endl;
        cout << endl;
    }
}