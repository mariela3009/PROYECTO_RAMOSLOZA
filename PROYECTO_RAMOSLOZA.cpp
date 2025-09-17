#include <iostream>
#include <vector>
#include <string>
#include <limits>
#include <algorithm>
#include <cctype>
#include <queue>
#include <iomanip>

using namespace std;

struct Proceso {
    int pid;
    int llegada;
    int servicio;
    int inicio = -1;
    int fin = -1;
    int tiempoRespuesta = -1;
    int tiempoEspera = -1;
    int tiempoRetorno = -1;
    int tiempoRestante;
    bool iniciado = false;
};

struct ConfiguracionCPU {
    string algoritmo;
    int quantum;
};

// Función para limpiar el buffer de entrada
void limpiarBuffer() {
    cin.clear();
    cin.ignore(numeric_limits<streamsize>::max(), '\n');
}

// Función para convertir string a minúsculas
string toLowerCase(string str) {
    transform(str.begin(), str.end(), str.begin(), ::tolower);
    return str;
}

// Función para validar algoritmos de CPU
bool esAlgoritmoValido(const string& algoritmo) {
    string alg = toLowerCase(algoritmo);
    return (alg == "fcfs" || alg == "spn" || alg == "rr");
}

// Función para solicitar configuración de CPU
ConfiguracionCPU solicitarConfiguracionCPU() {
    ConfiguracionCPU config;
    
    cout << "\n=== CONFIGURACIÓN DE CPU ===" << endl;
    
    // Solicitar algoritmo
    do {
        cout << "Ingrese el algoritmo de planificación (FCFS, SPN, RR): ";
        getline(cin, config.algoritmo);
        
        if (config.algoritmo.empty()) {
            cout << "Error: El algoritmo no puede estar vacío." << endl;
            continue;
        }
        
        if (!esAlgoritmoValido(config.algoritmo)) {
            cout << "Error: Algoritmo no válido. Use: FCFS, SPN, o RR" << endl;
        }
    } while (!esAlgoritmoValido(config.algoritmo));
    
    config.algoritmo = toLowerCase(config.algoritmo);
    
    // Solicitar quantum si es Round Robin
    if (config.algoritmo == "rr") {
        do {
            cout << "Ingrese el quantum: ";
            cin >> config.quantum;
            
            if (cin.fail() || config.quantum <= 0) {
                cout << "Error: El quantum debe ser un número entero positivo." << endl;
                limpiarBuffer();
                config.quantum = -1;
            }
        } while (config.quantum <= 0);
    } else {
        config.quantum = 0; // No se usa para otros algoritmos
    }
    
    limpiarBuffer();
    return config;
}

// Función para solicitar procesos
vector<Proceso> solicitarProcesos() {
    vector<Proceso> procesos;
    int numProcesos;
    
    cout << "\n=== CONFIGURACIÓN DE PROCESOS ===" << endl;
    
    // Solicitar número de procesos
    do {
        cout << "Ingrese el número de procesos: ";
        cin >> numProcesos;
        
        if (cin.fail() || numProcesos <= 0) {
            cout << "Error: Debe ingresar un número entero positivo." << endl;
            limpiarBuffer();
            numProcesos = -1;
        }
    } while (numProcesos <= 0);
    
    // Solicitar datos de cada proceso
    for (int i = 0; i < numProcesos; i++) {
        Proceso proceso;
        
        cout << "\n--- Proceso " << (i + 1) << " ---" << endl;
        
        // PID
        do {
            cout << "PID: ";
            cin >> proceso.pid;
            
            if (cin.fail() || proceso.pid <= 0) {
                cout << "Error: El PID debe ser un número entero positivo." << endl;
                limpiarBuffer();
                proceso.pid = -1;
            } else {
                // Verificar que el PID no esté duplicado
                bool duplicado = false;
                for (const auto& p : procesos) {
                    if (p.pid == proceso.pid) {
                        duplicado = true;
                        break;
                    }
                }
                if (duplicado) {
                    cout << "Error: El PID " << proceso.pid << " ya existe." << endl;
                    proceso.pid = -1;
                }
            }
        } while (proceso.pid <= 0);
        
        // Tiempo de llegada
        do {
            cout << "Tiempo de llegada: ";
            cin >> proceso.llegada;
            
            if (cin.fail() || proceso.llegada < 0) {
                cout << "Error: El tiempo de llegada debe ser un número entero no negativo." << endl;
                limpiarBuffer();
                proceso.llegada = -1;
            }
        } while (proceso.llegada < 0);
        
        // Tiempo de servicio
        do {
            cout << "Tiempo de servicio: ";
            cin >> proceso.servicio;
            
            if (cin.fail() || proceso.servicio <= 0) {
                cout << "Error: El tiempo de servicio debe ser un número entero positivo." << endl;
                limpiarBuffer();
                proceso.servicio = -1;
            }
        } while (proceso.servicio <= 0);
        
        proceso.tiempoRestante = proceso.servicio;
        procesos.push_back(proceso);
    }
    
    limpiarBuffer();
    return procesos;
}

// Función para simular Round Robin
void simularRoundRobin(vector<Proceso>& procesos, int quantum) {
    int n = procesos.size();
    vector<int> tiempoRestante(n);
    vector<int> indicePorPID(1000, -1); // Mapeo PID -> índice
    
    // Inicializar tiempos restantes y mapeo
    for (int i = 0; i < n; i++) {
        tiempoRestante[i] = procesos[i].servicio;
        procesos[i].tiempoRestante = procesos[i].servicio;
        indicePorPID[procesos[i].pid] = i;
    }
    
    queue<int> colaListos;
    vector<bool> enCola(n, false);
    int tiempoActual = 0;
    int procesosCompletados = 0;
    
    // Agregar procesos que llegan al tiempo 0
    for (int i = 0; i < n; i++) {
        if (procesos[i].llegada <= tiempoActual) {
            colaListos.push(i);
            enCola[i] = true;
        }
    }
    
    while (procesosCompletados < n) {
        if (colaListos.empty()) {
            // Avanzar tiempo hasta el próximo proceso
            int siguienteLlegada = numeric_limits<int>::max();
            for (int i = 0; i < n; i++) {
                if (tiempoRestante[i] > 0 && procesos[i].llegada > tiempoActual) {
                    siguienteLlegada = min(siguienteLlegada, procesos[i].llegada);
                }
            }
            if (siguienteLlegada != numeric_limits<int>::max()) {
                tiempoActual = siguienteLlegada;
            }
            
            // Agregar procesos que llegan en este tiempo
            for (int i = 0; i < n; i++) {
                if (procesos[i].llegada <= tiempoActual && !enCola[i] && tiempoRestante[i] > 0) {
                    colaListos.push(i);
                    enCola[i] = true;
                }
            }
            continue;
        }
        
        int procesoActual = colaListos.front();
        colaListos.pop();
        enCola[procesoActual] = false;
        
        // Marcar tiempo de inicio si es la primera vez
        if (!procesos[procesoActual].iniciado) {
            procesos[procesoActual].inicio = tiempoActual;
            procesos[procesoActual].tiempoRespuesta = tiempoActual - procesos[procesoActual].llegada;
            procesos[procesoActual].iniciado = true;
        }
        
        // Ejecutar proceso por quantum o hasta terminarlo
        int tiempoEjecucion = min(quantum, tiempoRestante[procesoActual]);
        tiempoRestante[procesoActual] -= tiempoEjecucion;
        int tiempoAnterior = tiempoActual;
        tiempoActual += tiempoEjecucion;
        
        // Agregar procesos que llegaron durante esta ejecución
        for (int i = 0; i < n; i++) {
            if (procesos[i].llegada > tiempoAnterior && 
                procesos[i].llegada <= tiempoActual && 
                !enCola[i] && tiempoRestante[i] > 0 && i != procesoActual) {
                colaListos.push(i);
                enCola[i] = true;
            }
        }
        
        // Verificar si el proceso terminó
        if (tiempoRestante[procesoActual] == 0) {
            procesos[procesoActual].fin = tiempoActual;
            procesos[procesoActual].tiempoRetorno = procesos[procesoActual].fin - procesos[procesoActual].llegada;
            procesos[procesoActual].tiempoEspera = procesos[procesoActual].tiempoRetorno - procesos[procesoActual].servicio;
            procesosCompletados++;
        } else {
            // El proceso no terminó, regresa a la cola
            colaListos.push(procesoActual);
            enCola[procesoActual] = true;
        }
    }
}

// Función para simular FCFS
void simularFCFS(vector<Proceso>& procesos) {
    // Ordenar por tiempo de llegada
    sort(procesos.begin(), procesos.end(), 
         [](const Proceso& a, const Proceso& b) {
             return a.llegada < b.llegada;
         });
    
    int tiempoActual = 0;
    
    for (auto& proceso : procesos) {
        if (tiempoActual < proceso.llegada) {
            tiempoActual = proceso.llegada;
        }
        
        proceso.inicio = tiempoActual;
        proceso.tiempoRespuesta = proceso.inicio - proceso.llegada;
        proceso.fin = proceso.inicio + proceso.servicio;
        proceso.tiempoRetorno = proceso.fin - proceso.llegada;
        proceso.tiempoEspera = proceso.tiempoRetorno - proceso.servicio;
        proceso.iniciado = true;
        
        tiempoActual = proceso.fin;
    }
}

// Función para simular SPN (Shortest Process Next)
void simularSPN(vector<Proceso>& procesos) {
    int tiempoActual = 0;
    vector<bool> completado(procesos.size(), false);
    int procesosCompletados = 0;
    
    while (procesosCompletados < static_cast<int>(procesos.size())) {
        int indiceSeleccionado = -1;
        int menorTiempoServicio = numeric_limits<int>::max();
        
        // Buscar el proceso con menor tiempo de servicio que ya haya llegado
        for (size_t i = 0; i < procesos.size(); i++) {
            if (!completado[i] && procesos[i].llegada <= tiempoActual && 
                procesos[i].servicio < menorTiempoServicio) {
                menorTiempoServicio = procesos[i].servicio;
                indiceSeleccionado = i;
            }
        }
        
        if (indiceSeleccionado == -1) {
            // No hay procesos disponibles, avanzar tiempo
            tiempoActual++;
            continue;
        }
        
        Proceso& proceso = procesos[indiceSeleccionado];
        proceso.inicio = tiempoActual;
        proceso.tiempoRespuesta = proceso.inicio - proceso.llegada;
        proceso.fin = proceso.inicio + proceso.servicio;
        proceso.tiempoRetorno = proceso.fin - proceso.llegada;
        proceso.tiempoEspera = proceso.tiempoRetorno - proceso.servicio;
        proceso.iniciado = true;
        
        tiempoActual = proceso.fin;
        completado[indiceSeleccionado] = true;
        procesosCompletados++;
    }
}

// Función para ejecutar la simulación según el algoritmo
void ejecutarSimulacion(vector<Proceso>& procesos, const ConfiguracionCPU& configCPU) {
    cout << "\nEjecutando simulación con algoritmo " << configCPU.algoritmo;
    if (configCPU.algoritmo == "rr") {
        cout << " (Quantum: " << configCPU.quantum << ")";
        simularRoundRobin(procesos, configCPU.quantum);
    } else if (configCPU.algoritmo == "fcfs") {
        simularFCFS(procesos);
    } else if (configCPU.algoritmo == "spn") {
        simularSPN(procesos);
    }
    cout << "..." << endl;
}

// Función para mostrar tabla de resultados
void mostrarTablaResultados(const vector<Proceso>& procesos) {
    cout << "\n=== TABLA DE RESULTADOS ===" << endl;
    cout << "PID | Llegada | Servicio | Inicio | Fin | Respuesta | Espera | Retorno" << endl;
    cout << "--- | ------- | -------- | ------ | --- | --------- | ------ | -------" << endl;
    
    // Crear copia para ordenar por PID para la visualización
    vector<Proceso> procesosOrdenados = procesos;
    sort(procesosOrdenados.begin(), procesosOrdenados.end(),
         [](const Proceso& a, const Proceso& b) {
             return a.pid < b.pid;
         });
    
    for (const auto& proceso : procesosOrdenados) {
        cout << setw(3) << proceso.pid << " | "
             << setw(7) << proceso.llegada << " | "
             << setw(8) << proceso.servicio << " | "
             << setw(6) << proceso.inicio << " | "
             << setw(3) << proceso.fin << " | "
             << setw(9) << proceso.tiempoRespuesta << " | "
             << setw(6) << proceso.tiempoEspera << " | "
             << setw(7) << proceso.tiempoRetorno << endl;
    }
    
    // Calcular y mostrar promedios
    double promedioRespuesta = 0, promedioEspera = 0, promedioRetorno = 0;
    for (const auto& proceso : procesos) {
        promedioRespuesta += proceso.tiempoRespuesta;
        promedioEspera += proceso.tiempoEspera;
        promedioRetorno += proceso.tiempoRetorno;
    }
    
    int numProcesos = procesos.size();
    promedioRespuesta /= numProcesos;
    promedioEspera /= numProcesos;
    promedioRetorno /= numProcesos;
    
    cout << "\n=== PROMEDIOS ===" << endl;
    cout << "Tiempo de Respuesta Promedio: " << fixed << setprecision(2) << promedioRespuesta << endl;
    cout << "Tiempo de Espera Promedio: " << fixed << setprecision(2) << promedioEspera << endl;
    cout << "Tiempo de Retorno Promedio: " << fixed << setprecision(2) << promedioRetorno << endl;
}

int main() {
    cout << "=== SIMULADOR DE PLANIFICACIÓN DE CPU ===" << endl;
    cout << "Versión 1.0 - Algoritmos de planificación implementados\n" << endl;
    
    try {
        // Solicitar configuración de CPU
        ConfiguracionCPU configCPU = solicitarConfiguracionCPU();
        
        // Solicitar procesos
        vector<Proceso> procesos = solicitarProcesos();
        
        // Ejecutar simulación
        ejecutarSimulacion(procesos, configCPU);
        
        // Mostrar resultados
        mostrarTablaResultados(procesos);
        
    } catch (const exception& e) {
        cout << "Error: " << e.what() << endl;
        return 1;
    }
    
    return 0;
}