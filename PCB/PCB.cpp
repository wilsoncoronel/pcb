// PCB.cpp : Este archivo contiene la función "main". La ejecución del programa comienza y termina ahí.
//
// ============================================================
// PCB - Process Control Block implementado en C++
// Esta estructura es la base de toda gestión de procesos
// ============================================================

#include <iostream>
#include <string>
#include <vector>
#include <map>

using namespace std;
// ────────────────────────────────────────────────────────────
// ENUM: Estado de un proceso
// Los estados son exactamente los que usa un SO real
// ────────────────────────────────────────────────────────────

enum EstadoProceso {
    NUEVO,
    LISTO,
    EJECUTANDO,
    ESPERANDO,
    ZOMBIE,
    TERMINANDO
};

struct PCB {
    // === Identificacion ===
    int pid; //Id unico del proceso
    int ppid; // Pid del proces padre

    string nombre_programa; // Nombre del ejecutable
    EstadoProceso estado; //Estado del proceso actual
    // === CONTEXTO DEL CPU ===
    // Cuando el SO saca al proceso de la CPU (context switch),
    // guarda aquí el estado de todos los registros para poder
    // continuar exactamente donde se quedó
    long long registro_pc; //Program Counter (próxima instrucción)
    long long registro_sp;// Stack Pointer (tope de la pila)
    long long registro_ax; //Registro acumulador (simulado)
    long long registro_bx; //Registro base (simulado)

    // === INFORMACIÓN DE MEMORIA ===
    long base_memoria; //Dirección donde inicia el proceso en RAM
    long limite_memoria; //Tamaño máximo de memoria que puede usar
    long memoria_usada; //Cuánta memoria está usando actualmente

    // === INFORMACIÓN DE TIEMPO ===
    long long tiempo_creacion; // Cuándo fue creado (ms desde inicio del SO)
    long long tiempo_cpu; // Total de tiempo de CPU consumido
    long long tiempo_espera; // Total de tiempo esperando en cola
    int prioridad; //0=más alta, 20=más baja (como en Linux)

    // === ARCHIVOS ABIERTOS ===
    vector<int> descriptores_archivo; // Lista de file descriptors abiertos
    
    //Constructor: inicializa un PCB con valores por defecto
    
    PCB(int id, int parent_id, string nombre, long base, long limite) {
        pid = id;
        ppid = parent_id;
        nombre_persona = nombre;
        estado = NUEVO;
        registro_pc = base; //El PC inicia al principio del codigo
        registro_sp = base + limite + 1; //Stack al final del espacio
        registro_ax = 0;
        registro_bx = 0;
        base_memoria = base;
        limite_memoria = limite;
        memoria_usada = 0;
        tiempo_creacion = 0;
        tiempo_cpu = 0;
        tiempo_espera = 0;
        prioridad = 10; //Prioridad media por defecto
    }

    //Convierte el estado a texto legible
    string estadoTexto() const {
        switch (estado) {
            case NUEVO: return "NUEVO";
            case LISTO: return "LISTO";
            case EJECUTANDO: return "EJECUTANDO";
            case ESPERANDO: return "ESPERANDO";
            case ZOMBIE: return "ZOMBIE";
            case TERMINADO: return "TERMINADO";
            default: return "DESCONOCIDO";
        }
    }

    void imprimir() const {
        cout << "PID: " << pid << endl;
        cout << " Padre: " << ppid << endl;
        cout << " Prog:  " << nombre_programa << endl;
        cout << " Estado: " << estadoTexto() << endl;
        cout << " PC: 0x" << hex << registro_pc << dec << endl;
        cout << " Mem: " << base_memoria << " + " << limite_memoria << " bytes" << endl;
        cout << " CPU time: " << tiempo_cpu << " ms" << endl;

    }

};
int main()
{
    std::cout << "Hello World!\n";
}
