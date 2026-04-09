# 🏭 Sistema de Control de Buffer - Célula de Manufactura

## 📋 Descripción

Sistema de gestión de buffer de salida para una célula de manufactura que controla el flujo de piezas entre una estación de fresado CNC y un brazo robotizado de empaque. Implementa una estructura de datos FIFO (cola) para administrar el buffer y evitar colas infinitas o vacías.

### 🎯 Contexto del Problema

Una estación de fresado (CNC) entrega piezas a una velocidad mayor de la que el brazo robótico puede empacar. Este software gestiona el **Buffer de Salida** utilizando una estructura **Cola FIFO** para optimizar el flujo de producción.

## ✨ Características

- ✅ **Registro automático de piezas** con ID único (formato CNC-001, CNC-002, etc.)
- ✅ **Validación completa de datos** de entrada:
  - Grado de acabado superficial (0-100%)
  - Material (más de 3 letras)
  - Peso (número positivo)
- ✅ **Procesamiento FIFO** de piezas en el buffer
- ✅ **Simulación de mejora** del acabado superficial al 100%
- ✅ **Reporte final** con estadísticas de producción
- ✅ **Interfaz coloreada** en consola para mejor experiencia de usuario
- ✅ **Validaciones robustas** contra entradas incorrectas

## 🛠️ Tecnologías Utilizadas

- **Lenguaje**: C++/CLI
- **Framework**: .NET Framework
- **IDE**: Visual Studio 2022
- **Estructura de datos**: `System::Collections::Generic::Queue<T>`
