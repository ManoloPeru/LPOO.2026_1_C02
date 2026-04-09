#include "pch.h"
#include <iostream>
#include <string>

using namespace System;
using namespace System::Collections::Generic;

// Clase Pieza con los cuatro atributos requeridos
public ref class Pieza {
private:
    String^ id;              // ID con prefijo de lote (ej. CNC-001)
    String^ material;        // Metal, Polímero o Cerámico
    double peso;             // Peso en gramos
    int gradoAcabado;        // Porcentaje de cumplimiento de tolerancia (0-100%)

public:
    // Constructor
    Pieza(String^ id, String^ material, double peso, int gradoAcabado) {
        this->id = id;
        this->material = material;
        this->peso = peso;
        this->gradoAcabado = gradoAcabado;
    }

    // Propiedades (getters)
    String^ getId() { return id; }
    String^ getMaterial() { return material; }
    double getPeso() { return peso; }
    int getGradoAcabado() { return gradoAcabado; }

    // Setter para grado de acabado (simula mejora al 100%)
    void setGradoAcabado(int value) { gradoAcabado = value; }
};

// Clase principal del sistema de buffer
public ref class SistemaBufferManufactura {
private:
    Queue<Pieza^>^ colaPiezas;     // Buffer FIFO
    int contadorPiezas;             // Contador para IDs secuenciales
    int piezasProcesadas;           // Contador de piezas atendidas

public:
    // Constructor
    SistemaBufferManufactura() {
        colaPiezas = gcnew Queue<Pieza^>();
        contadorPiezas = 1;
        piezasProcesadas = 0;
    }

    // Método para mostrar mensajes con colores
    void MostrarMensaje(String^ mensaje, ConsoleColor color) {
        Console::ForegroundColor = color;
        Console::WriteLine(mensaje);
        Console::ResetColor();
    }

    // Método para mostrar el menú principal
    void MostrarMenu() {
        Console::ForegroundColor = ConsoleColor::Cyan;
        Console::WriteLine(L"\n=== Sistema de Control de Buffer (Célula de Manufactura) ===");
        Console::ResetColor();
        Console::ForegroundColor = ConsoleColor::Yellow;
        Console::WriteLine(L"1. Registrar pieza en buffer (Entrada CNC)");
        Console::WriteLine(L"2. Procesar pieza (Módulo de Empaque)");
        Console::WriteLine(L"3. Finalizar turno");
        Console::ResetColor();
        Console::ForegroundColor = ConsoleColor::Green;
        Console::Write(L"Seleccione una opción (1-3): ");
        Console::ResetColor();
    }

    // Método para validar material (más de 3 letras)
    bool ValidarMaterial(String^ material) {
        // Verificar que no sea nulo o vacío
        if (String::IsNullOrEmpty(material)) {
            return false;
        }

        // Contar solo caracteres alfabéticos (letras)
        int contadorLetras = 0;
        for (int i = 0; i < material->Length; i++) {
            if (Char::IsLetter(material[i])) {
                contadorLetras++;
            }
        }

        // El material debe tener más de 3 letras
        return contadorLetras > 3;
    }

    // Método para registrar una pieza
    void RegistrarPieza() {
        String^ material;
        double peso;
        int gradoAcabado;

        MostrarMensaje(L"\n--- REGISTRO DE PIEZA (ENTRADA CNC) ---", ConsoleColor::Cyan);

        // Solicitar grado de acabado con validación
        do {
            Console::ForegroundColor = ConsoleColor::White;
            Console::Write(L"Ingrese grado de acabado (0-100%): ");
            Console::ResetColor();
            String^ input = Console::ReadLine();

            if (Int32::TryParse(input, gradoAcabado)) {
                if (gradoAcabado >= 0 && gradoAcabado <= 100) {
                    break;
                }
            }
            MostrarMensaje(L"Error: El grado de acabado debe estar entre 0 y 100.", ConsoleColor::Red);
        } while (true);

        // Solicitar tipo de material con validación
        do {
            Console::ForegroundColor = ConsoleColor::White;
            Console::Write(L"Ingrese tipo de material (más de 3 letras): ");
            Console::ResetColor();
            material = Console::ReadLine();

            if (ValidarMaterial(material)) {
                break;
            }
            MostrarMensaje(L"Error: El material debe tener más de 3 letras.", ConsoleColor::Red);
        } while (true);

        // Solicitar peso con validación
        do {
            Console::ForegroundColor = ConsoleColor::White;
            Console::Write(L"Ingrese peso de la pieza (g): ");
            Console::ResetColor();
            String^ input = Console::ReadLine();

            if (Double::TryParse(input, peso)) {
                if (peso > 0) {
                    break;
                }
            }
            MostrarMensaje(L"Error: El peso debe ser un número positivo.", ConsoleColor::Red);
        } while (true);

        // Generar ID automático con prefijo CNC-
        String^ id = String::Format("CNC-{0:D3}", contadorPiezas);

        // Crear y agregar la pieza a la cola
        Pieza^ nuevaPieza = gcnew Pieza(id, material, peso, gradoAcabado);
        colaPiezas->Enqueue(nuevaPieza);
        contadorPiezas++;

        MostrarMensaje(String::Format(L"Pieza '{0}', ID: {1} registrada en el buffer.", material, id), ConsoleColor::Green);
        MostrarEstadoCola();
    }

    // Método para procesar una pieza (simular empaque)
    void ProcesarPieza() {
        MostrarMensaje(L"\n--- PROCESAMIENTO DE PIEZA (MÓDULO DE EMPAQUE) ---", ConsoleColor::Cyan);

        if (colaPiezas->Count == 0) {
            MostrarMensaje(L"El buffer está vacío. No hay piezas para procesar.", ConsoleColor::Red);
            return;
        }

        // Obtener la primera pieza de la cola
        Pieza^ piezaProcesada = colaPiezas->Dequeue();

        MostrarMensaje(String::Format(L"Procesando pieza '{0}', ID: {1}...",
            piezaProcesada->getMaterial(), piezaProcesada->getId()), ConsoleColor::Yellow);
        MostrarMensaje(String::Format(L"Acabado inicial: {0}%", piezaProcesada->getGradoAcabado()), ConsoleColor::White);

        // Simular mejora del acabado al 100%
        piezaProcesada->setGradoAcabado(100);
        piezasProcesadas++;

        MostrarMensaje(String::Format(L"Pieza '{0}', ID: {1} procesada al 100% (Empaque completado).",
            piezaProcesada->getMaterial(), piezaProcesada->getId()), ConsoleColor::Green);

        MostrarEstadoCola();
    }

    // Método para mostrar el estado actual de la cola
    void MostrarEstadoCola() {
        if (colaPiezas->Count == 0) {
            MostrarMensaje(L"Estado actual: []", ConsoleColor::Gray);
            return;
        }

        // Crear un array temporal para recorrer la cola sin modificarla
        array<Pieza^>^ arrayTemporal = colaPiezas->ToArray();
        Console::ForegroundColor = ConsoleColor::Gray;
        Console::Write("Estado actual: [");

        for (int i = 0; i < arrayTemporal->Length; i++) {
            Console::Write(arrayTemporal[i]->getMaterial());
            if (i < arrayTemporal->Length - 1) {
                Console::Write(", ");
            }
        }

        Console::WriteLine("]");
        Console::ResetColor();
    }

    // Método para mostrar detalles de piezas pendientes
    void MostrarDetallesPendientes() {
        if (colaPiezas->Count == 0) return;

        array<Pieza^>^ arrayTemporal = colaPiezas->ToArray();
        MostrarMensaje(L"\nDetalles de piezas pendientes:", ConsoleColor::Yellow);

        for (int i = 0; i < arrayTemporal->Length; i++) {
            Console::ForegroundColor = ConsoleColor::White;
            Console::WriteLine(L"  {0}. ID: {1}, Material: {2}, Peso: {3:F2}g, Acabado: {4}%",
                i + 1,
                arrayTemporal[i]->getId(),
                arrayTemporal[i]->getMaterial(),
                arrayTemporal[i]->getPeso(),
                arrayTemporal[i]->getGradoAcabado());
            Console::ResetColor();
        }
    }

    // Método para finalizar la ejecución
    bool FinalizarEjecucion() {
        MostrarMensaje(L"\n--- FINALIZAR TURNO ---", ConsoleColor::Cyan);

        if (colaPiezas->Count > 0) {
            MostrarMensaje(String::Format(L"Advertencia: Aún queda {0} pieza(s) pendiente(s) en el buffer.",
                colaPiezas->Count), ConsoleColor::Red);
            MostrarEstadoCola();
            MostrarDetallesPendientes();

            Console::ForegroundColor = ConsoleColor::Yellow;
            Console::Write(L"\n¿Seguro que desea finalizar el turno? (s/n): ");
            Console::ResetColor();
            String^ respuesta = Console::ReadLine();

            if (respuesta->ToLower() == "s") {
                MostrarResumenFinal();
                return true;
            }
            return false;
        }
        else {
            MostrarResumenFinal();
            return true;
        }
    }

    // Método para mostrar el resumen final
    void MostrarResumenFinal() {
        MostrarMensaje(L"\n=== REPORTE DE PRODUCCIÓN ===", ConsoleColor::Cyan);
        MostrarMensaje(String::Format(L"Piezas procesadas: {0}", piezasProcesadas), ConsoleColor::Green);
        MostrarMensaje(String::Format(L"Piezas pendientes: {0}", colaPiezas->Count), ConsoleColor::Yellow);

        if (colaPiezas->Count > 0) {
            Console::Write(L"Estado final del buffer: ");
            MostrarEstadoCola();
        }
        else {
            MostrarMensaje(L"Estado final del buffer: Vacío", ConsoleColor::Gray);
        }

        MostrarMensaje(L"\nSistema detenido.", ConsoleColor::Red);
    }

    // Método para ejecutar el sistema
    void Ejecutar() {
        int opcion;

        do {
            MostrarMenu();

            String^ input = Console::ReadLine();
            if (Int32::TryParse(input, opcion)) {
                switch (opcion) {
                case 1:
                    RegistrarPieza();
                    break;
                case 2:
                    ProcesarPieza();
                    break;
                case 3:
                    if (FinalizarEjecucion()) {
                        return;
                    }
                    break;
                default:
                    MostrarMensaje(L"Opción no válida. Por favor, seleccione 1, 2 o 3.", ConsoleColor::Red);
                    break;
                }
            }
            else {
                MostrarMensaje(L"Entrada no válida. Por favor, ingrese un número.", ConsoleColor::Red);
            }
        } while (true);
    }
};

// Función principal
int main() {
    Console::WindowWidth = 100;
    Console::WindowHeight = 40;
    Console::Title = L"Sistema de Control de Buffer - Célula de Manufactura";

    SistemaBufferManufactura^ sistema = gcnew SistemaBufferManufactura();
    sistema->Ejecutar();

    return 0;
}