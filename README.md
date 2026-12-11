# SPE03_Almeida_Lenin — Planificación de CPU: SRTF (*Shortest Remaining Time First*)

Implementación en lenguaje C del algoritmo de planificación de CPU **SRTF (Shortest Remaining Time First)** correspondiente a la Etapa 1 del Taller de Algoritmos de Planificación de CPU (`ITID452_Sistemas Operativos`).

## Estructura del Repositorio

- `srtf.c`: Código fuente en C implementado con arreglos simples y cumplimiento estricto de las convenciones de desempate, cambio de contexto cero y CPU ociosa.
- `.gitignore`: Exclusión de archivos binarios y ejecutables compilados.
- `README.md`: Documentación de compilación, ejecución y evidencias validadas con los tres conjuntos de prueba.
- `1.PNG`, `2.PNG`, `Captura.PNG`: Capturas de pantalla de la ejecución en Ubuntu Linux.

## Compilación y Ejecución

Compilar sin advertencias utilizando `gcc` con las banderas `-Wall` y `-Wextra`:

```bash
gcc -Wall -Wextra -o srtf srtf.c
./srtf
