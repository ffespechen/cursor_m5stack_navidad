# M5Stack Christmas Tree

Aplicacion navidena para M5Stack Basic Development Kit creada con PlatformIO,
Arduino y M5Unified. Muestra un arbol de Navidad animado en pantalla, reproduce
una melodia clasica por el speaker y permite activar nieve cayendo con el boton B.

## Caracteristicas

- Arbol de Navidad con estrella, regalos, nieve, luces parpadeantes y leyenda
  `Feliz Navidad`.
- Colores festivos: verde, rojo, amarillo, blanco, azul y violeta.
- Melodia `Jingle Bells` reproducida por el speaker interno.
- Animacion no bloqueante basada en `millis()`, sin `delay()` en el bucle principal.
- Boton A: silencia o reactiva la musica.
- Boton B: activa o detiene la nieve cayendo.
- Doble buffer con `M5Canvas` de 8 bits para reducir titileo sin consumir tanta
  RAM como un sprite de 16 bits a pantalla completa.

## Tecnologias

- Hardware: M5Stack Basic Development Kit.
- Build system: PlatformIO.
- Framework: Arduino para ESP32.
- Libreria principal: M5Unified.
- Plataforma: `espressif32`.
- Board: `m5stack-core-esp32`.

## Estructura

```text
.
|-- platformio.ini
|-- src
|   |-- main.cpp
|   |-- melody.cpp
|   |-- melody.h
|   |-- tree_scene.cpp
|   `-- tree_scene.h
|-- README.md
`-- ARCHITECTURE.md
```

## Requisitos

- PlatformIO instalado.
- M5Stack Basic conectado por USB.
- Permisos de acceso al puerto serie en el sistema operativo.

> [!NOTE]
> En este equipo el ejecutable funcional de PlatformIO esta en
> `~/.platformio/penv/bin/pio`. Si tu instalacion expone `pio` directamente,
> puedes reemplazar ese prefijo por `pio`.

## Compilar

```bash
~/.platformio/penv/bin/pio run
```

## Subir al M5Stack

Conecta el M5Stack por USB y ejecuta:

```bash
~/.platformio/penv/bin/pio run -t upload
```

## Monitor Serie

```bash
~/.platformio/penv/bin/pio device monitor
```

## Uso

Al iniciar, la pantalla muestra la escena navidena y comienza la musica.

- Presiona `A` para silenciar o reactivar la musica.
- Presiona `B` para activar o detener la nieve cayendo.
