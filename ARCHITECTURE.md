# Arquitectura

Este proyecto es una aplicacion embebida pequena para M5Stack Basic. La
arquitectura prioriza bajo consumo de memoria, animaciones fluidas y un bucle
principal simple.

## Objetivos

- Mostrar una escena navidena completa en la pantalla integrada.
- Reproducir una melodia por el speaker sin bloquear la animacion.
- Mantener el proyecto en la estructura estandar de PlatformIO.
- Usar Arduino y las librerias propias de M5Stack mediante M5Unified.
- Permitir interaccion fisica con botones del dispositivo.

## Organizacion

- `platformio.ini`: define la placa `m5stack-core-esp32`, plataforma
  `espressif32`, framework `arduino` y dependencia `m5stack/M5Unified`.
- `src/main.cpp`: inicializa M5Unified, pantalla, speaker y coordina el bucle
  principal.
- `src/tree_scene.h` y `src/tree_scene.cpp`: encapsulan la escena grafica,
  luces del arbol y nieve.
- `src/melody.h` y `src/melody.cpp`: encapsulan la reproduccion no bloqueante
  de la melodia.

## Flujo de ejecucion

```mermaid
flowchart LR
  setupNode[setup] --> loopNode[loop]
  loopNode --> inputNode[Leer botones]
  inputNode --> musicNode[Actualizar musica]
  musicNode --> sceneNode[Actualizar luces y nieve]
  sceneNode --> drawNode[Dibujar frame]
  drawNode --> loopNode
```

## Decisiones de arquitectura

### Separacion entre escena y musica

La escena y la musica viven en clases separadas:

- `ChristmasScene` conoce pantalla, luces, copos y estado de nieve.
- `ChristmasMelody` conoce notas, duraciones y control del speaker.

Esto mantiene `src/main.cpp` como orquestador y evita mezclar dibujo con logica
de audio.

### Animacion no bloqueante

El proyecto usa `millis()` para avanzar luces, nieve y melodia. No se usa
`delay()` en el bucle principal, para que los botones, el audio y la pantalla
respondan al mismo tiempo.

### Doble buffer de 8 bits

La primera planificacion proponia dibujar con un `M5Canvas` de pantalla completa
para evitar titileo. En hardware, un canvas de 16 bits de `320x240` puede ocupar
alrededor de 150 KB contiguos, demasiado para algunos M5Stack Basic y capaz de
dejar la pantalla sin imagen aunque el programa y la musica sigan funcionando.

Luego se probo dibujo directo con `M5.Display`, que corrige el problema de
memoria pero puede generar titileo porque se redibuja todo el fondo en cada
frame.

La decision final usa `M5Canvas` con profundidad de color de 8 bits:

- Conserva doble buffer y reduce el titileo.
- Baja el uso de RAM a aproximadamente la mitad del sprite de 16 bits.
- Mantiene suficiente fidelidad para una escena con colores festivos planos.

### Orientacion de pantalla

La pantalla se configura con `M5.Display.setRotation(0)` para corregir la
rotacion observada en hardware. La escena mantiene una composicion base de
`320x240`, con posiciones deterministicas para simplificar dibujo y animacion.

### Datos deterministas

Los adornos, copos estaticos y copos animados se definen como arreglos con
coordenadas fijas. Esto evita generadores aleatorios y hace que el comportamiento
sea repetible en cada arranque.

### Controles

- Boton A: alterna musica mediante `ChristmasMelody::setEnabled()`.
- Boton B: alterna nieve mediante `ChristmasScene::toggleSnow()`.

## Consideraciones

- Si en otra variante de M5Stack la orientacion no coincide, la decision a
  revisar es el valor de `setRotation()`.
- Si se agregan imagenes mas complejas, conviene medir memoria libre antes de
  aumentar la profundidad de color del canvas.
- Para animaciones mas pesadas, se podria redibujar solo regiones parciales,
  aunque para esta aplicacion el frame completo es mas simple y suficiente.
