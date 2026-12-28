# vMAR.HomeoFSTC

Expansión analítica de vMAR.ModelFSTC · C23 · candidata 0.1.0

La biblioteca proporciona operaciones numéricas sobre trayectorias.
Consulte docs/HITOS.md para conocer los hitos implementados y pendientes.

## Validación local

Abra esta carpeta en Lion C/CLion. Requiere CMake 3.21+, compilador C23/C2x,
Python 3 y R para la validación completa. En RStudio, sitúe el directorio de
trabajo en esta carpeta y ejecute

    source("validar_local.R", encoding="UTF-8")

También puede ejecutar desde Terminal

    cmake -S . -B build-release -DCMAKE_BUILD_TYPE=Release -DVF_WITH_R=ON
    cmake --build build-release --parallel 4
    ctest --test-dir build-release --output-on-failure

Para integrar ModelFSTC 0.3.0 instalado, consulte docs/VALIDACION.md.
El perfil básico permite evaluar datos numéricos externos. Los adaptadores
de modelo se habilitan con VF_WITH_MODELFSTC=ON.

## Ejemplo Python

Después de compilar, indique la ruta real de la biblioteca compartida

    export HOMEOFSTC_LIBRARY="$PWD/build-release/libvmar_homeofstc.dylib"
    python3 examples/demo.py informe.json
    python3 tools/visualizar.py informe.json informe.html

En Linux sustituya .dylib por .so. Abra informe.html en el navegador.

## Distribución

include/ contiene la API pública. src/ contiene el núcleo y los adaptadores.
tests/ reúne pruebas C, R, Python y la prueba opcional de integración.
reference/R/ contiene oráculos independientes. bindings/ ofrece consumidores.
docs/ registra contratos, límites y validación. RELEASE_ID.json identifica
la candidata y SHA256SUMS permite verificar los archivos de esta entrega.

La publicación, licencia y aprobación final corresponden al propietario.
