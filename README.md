# Portable Research Toolkit (Shell Base)

Framework base en C++20 + LVGL 9 para una aplicacion tecnica modular enfocada en pantalla tactil de 5.5".

## Arquitectura propuesta

- `app`: ciclo de vida general (`Application`).
- `ui`: shell principal (`MainShell`) con barras, menu y contenedor central.
- `navigation`: rutas, secciones y orquestacion (`Navigator`).
- `views`: pantallas desacopladas (`BaseView`, `PlaceholderView`, `ViewFactory`).
- `widgets`: componentes reutilizables (`InfoCard`).
- `theme`: paleta y reglas visuales base.
- `config`: medidas, espaciados y dimensiones tactiles.
- `system`: datos de estado del dispositivo (modo, reloj, info rapida).
- `logging`: salida de logs simple para bootstrap.

## Estructura de carpetas

```text
.
├── CMakeLists.txt
├── include
│   ├── app/Application.hpp
│   ├── config/AppConfig.hpp
│   ├── logging/Logger.hpp
│   ├── navigation/{Navigator.hpp,Route.hpp}
│   ├── system/StatusModel.hpp
│   ├── theme/Theme.hpp
│   ├── ui/MainShell.hpp
│   ├── views/{BaseView.hpp,PlaceholderView.hpp,ViewFactory.hpp}
│   └── widgets/InfoCard.hpp
├── src
│   ├── app/Application.cpp
│   ├── main.cpp
│   ├── navigation/Navigator.cpp
│   ├── system/StatusModel.cpp
│   ├── theme/Theme.cpp
│   ├── ui/MainShell.cpp
│   ├── views/{PlaceholderView.cpp,ViewFactory.cpp}
│   └── widgets/InfoCard.cpp
└── README.md
```

## Navegacion implementada

Menu principal:

- Inicio
- IoT
- Red
- Sistema
- Configuracion
- Acerca de

Submenu IoT:

- Resumen IoT
- Sniffer IoT (placeholder)
- Analizador de protocolos
- Capturas guardadas
- Configuracion IoT

## Placeholders de esta etapa

Todas las vistas actuales son placeholders visuales navegables.  
No existe logica de captura, parsing ni funcionalidades ofensivas/operativas de sniffing.

## Build

Prerequisitos:

- CMake >= 3.20
- compilador C++20
- Git (si se usa descarga automatica de LVGL)

Nota: por defecto el proyecto intenta `find_package(lvgl)`.  
Si no existe LVGL en el sistema, usa `FetchContent` y descarga LVGL 9 automaticamente.

Comandos:

```bash
cmake -S . -B build
cmake --build build -j
```

## Compilacion directa en Raspberry desde GitHub

En Ubuntu Lite / Server:

```bash
git clone <tu-repo>
cd <tu-repo>
chmod +x scripts/install_deps_ubuntu_lite.sh scripts/build_rpi.sh
./scripts/install_deps_ubuntu_lite.sh
./scripts/build_rpi.sh
```

Si queres usar una instalacion local de LVGL en lugar de descarga automatica:

```bash
cmake -S . -B build -DAPP_FETCH_LVGL=OFF
cmake --build build -j
```

## Recomendaciones para Ubuntu Lite / Server (sin escritorio)

1. Usar backend directo de framebuffer o DRM/KMS + input evdev, evitando X11/Wayland.
2. Separar en una capa `platform`:
   - init display
   - init touch
   - flush callback
   - timer tick
3. Ejecutar como servicio `systemd` con restart automatico.
4. Limitar refresco de UI y animaciones para mantener consumo estable en Pi Zero 2 W.
5. Mantener assets (fuentes/imagenes) optimizados para RAM reducida.

## Criterios de UI para pantalla tactil 5.5"

- Botones tactiles de ~40 px de alto minimo.
- Margenes/padding consistentes (8-14 px) para evitar saturacion.
- Jerarquia visual clara: top bar > navegacion > contenido > estado.
- Alto contraste y textos cortos.
- Navegacion por dedos sin dependencia de teclado o mouse.

## Layout aplicado

- **Top Bar**: nombre app + seccion activa + indicador rapido.
- **Main Content**:
  - menu principal lateral,
  - submenu contextual,
  - contenedor de vista activa.
- **Bottom Bar**: modo, info rapida y reloj.

Este layout ya esta preparado para enchufar vistas reales con bajo acoplamiento.

## Estado actual de esta etapa

- El shell UI y la navegacion estan implementados y desacoplados.
- Las vistas son placeholders navegables (incluye `IoT > Sniffer IoT`).
- La logica real de sniffing/captura/procesamiento **aun no** esta implementada.
- El proyecto queda listo para compilar en Raspberry desde clon de GitHub.
