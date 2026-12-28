# EASY DRAW – esqueleto del proyecto (fase 1: interfaz)

Estado actual
- Interfaz: cabecera (título, subtítulo, eslogan) y nueve botones de efecto con paleta amarillo/negro y verde menta.
- Pendiente: onda vocal, lápiz para dibujar regiones, reproducción, panel de parámetros por efecto.
- DSP: pendiente. processBlock deja pasar la señal sin cambios.
- Nombres de efectos: provisionales (FX 3 a FX 9) hasta confirmar la lista definitiva en Source/EffectDefs.h.

Compilar (Windows, Visual Studio 2022)
    cmake -B build -G "Visual Studio 17 2022" -A x64
    cmake --build build --config Release

El VST3 queda en build/EasyDraw_artefacts/Release/VST3/EASY DRAW.vst3
Requiere Git y CMake 3.22 o superior. Si ya tienes JUCE local, añade -DJUCE_DIR=ruta/a/JUCE.
