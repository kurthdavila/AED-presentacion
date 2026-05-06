# table_calc
AED 2026-1:
Integrantes:
- Roger Zavaleta Alvino 202010438
- Kurth Davila 202220220 

Hoja de cálculo con una implementación de Matriz dispersa + GUI con C++ y Qt 6.

## Requisitos

En Linux Mint / Ubuntu instala las dependencias necesarias con:

```bash
sudo apt-get update
sudo apt-get install -y build-essential cmake qt6-base-dev
```

Opcionalmente, si CMake muestra una advertencia sobre XKB, puedes instalar:

```bash
sudo apt-get install -y libxkbcommon-dev
```

## Compilar en Linux

Desde la carpeta del proyecto:

```bash
cd /ruta/al/proyecto/table_calc
cmake -S . -B build/linux-debug -DCMAKE_BUILD_TYPE=Debug
cmake --build build/linux-debug
```

Si la compilacion termina correctamente, el ejecutable quedara en:

```text
build/linux-debug/table_calc
```

Para ejecutar la aplicacion:

```bash
./build/linux-debug/table_calc
```

## Compilar en Windows 11

La forma mas sencilla es usar Qt Creator con el instalador oficial de Qt.

### Opcion 1: Qt Creator

1. Instala Qt desde https://www.qt.io/download.
2. Durante la instalacion selecciona:
   - Qt 6 para MinGW 64-bit.
   - MinGW incluido con Qt.
   - CMake.
   - Qt Creator.
3. Abre Qt Creator.
4. Selecciona `File > Open File or Project`.
5. Abre el archivo `CMakeLists.txt` de este proyecto.
6. Selecciona un kit como `Desktop Qt 6.x.x MinGW 64-bit`.
7. Presiona `Configure Project`.
8. Usa `Build` para compilar o `Run` para compilar y ejecutar.

El ejecutable normalmente quedara dentro de una carpeta parecida a:

```text
build/Desktop_Qt_6_x_x_MinGW_64_bit-Debug/table_calc.exe
```

### Opcion 2: Terminal de Qt

1. Abre el menu inicio de Windows.
2. Busca y abre una terminal de Qt/MinGW, por ejemplo `Qt 6.x.x (MinGW 64-bit)`.
3. Entra a la carpeta del proyecto:

```bat
cd C:\ruta\al\proyecto\table_calc
```

4. Configura el proyecto con CMake:

```bat
cmake -S . -B build\windows-debug -G "MinGW Makefiles" -DCMAKE_BUILD_TYPE=Debug
```

5. Compila:

```bat
cmake --build build\windows-debug
```

6. Ejecuta:

```bat
build\windows-debug\table_calc.exe
```

Si CMake no encuentra Qt, indica manualmente la ruta de Qt con `CMAKE_PREFIX_PATH`.
Ejemplo:

```bat
cmake -S . -B build\windows-debug -G "MinGW Makefiles" -DCMAKE_BUILD_TYPE=Debug -DCMAKE_PREFIX_PATH=C:\Qt\6.11.0\mingw_64
```

## Notas

- El proyecto requiere Qt 6.4 o superior.
- Si la Aplicacion no se ejecuta por falta de dependencias de QT en windows, copiar el contenido de "Dependencias necesarias para table_calc.exe" a la carpeta donde se encuentra el ejecutable compilado para su ejecución correcta
