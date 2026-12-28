# Validación y alcance

## Evidencia de esta entrega

Se compilaron los núcleos en Linux con GCC 14.2, -std=c2x, -Wall, -Wextra,
-Werror y -pedantic. Pasaron las pruebas C y los oráculos Python.
Las pruebas nativas ASan/UBSan pasaron con ASAN_OPTIONS=detect_leaks=0
por una limitación del entorno de ejecución. La detección de fugas queda pendiente.
Los adaptadores se verificaron con -fsyntax-only contra cabeceras públicas
consultadas de ModelFSTC. El enlace y la prueba de integración con el proveedor
real quedan pendientes. CMake y R no estaban disponibles en este entorno.
No se certifica macOS ni se declara aceptación final H10.

## Validación en macOS

Requisitos CMake 3.21 o posterior, Apple Clang con C23/C2x, Python 3 y R.
Desde la raíz del repositorio ejecutar en RStudio

    source("validar_local.R", encoding="UTF-8")

El script configura Release, ejecuta CTest con R y Python si se encuentran
disponibles, instala en stage y ejecuta una compilación SAN independiente.
R es obligatorio para validar_local.R. Python se descubre de forma opcional
por CMake; revisar que aparezca python_oracle en CTest.

Para integración, instalar primero vMAR.ModelFSTC 0.3.0 y sus dependencias
en un prefijo local. Ejecutar

    cmake -S . -B build-model -DCMAKE_BUILD_TYPE=Release -DVF_WITH_MODELFSTC=ON -DVF_WITH_R=ON -DCMAKE_PREFIX_PATH="/ruta/al/prefijo"
    cmake --build build-model --parallel 4
    ctest --test-dir build-model --output-on-failure

La prueba model_integration requiere el proveedor instalado. El ejemplo lineal
procede de examples/lineal.json del repositorio vMAR.ModelFSTC.
El perfil sin proveedor sirve para pruebas numéricas y no acredita integración.

## Consumidor instalado

    cmake -S examples/consumer -B build-consumer -DCMAKE_PREFIX_PATH="$PWD/stage"
    cmake --build build-consumer
    ctest --test-dir build-consumer --output-on-failure

Añadir el prefijo de ModelFSTC separado por punto y coma si se instaló con
el perfil integrado. Registrar HEAD, compilador, arquitectura, opciones y
resultados antes de aprobar la versión local.
