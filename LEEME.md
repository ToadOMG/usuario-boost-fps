# Boost FPS — cómo convertirlo en un mod que puedas instalar

Este proyecto es el código del mod. Para usarlo hay que "compilarlo" (convertirlo en un archivo `.geode`).
No necesitas instalar nada en tu computadora: lo hace GitHub gratis.

## Paso 1: subir el proyecto a GitHub

1. Crea una cuenta en https://github.com (si no tienes).
2. Arriba a la derecha pulsa **+ → New repository**.
3. Nombre: `boost-fps`. Márcalo como **Public** (así la compilación es gratis sin límites). Pulsa **Create repository**.
4. Pulsa **uploading an existing file**.
5. Descomprime el zip del proyecto y arrastra TODO su contenido a la página (incluida la carpeta `.github`; si no la ves, activa "mostrar archivos ocultos" en tu sistema).
6. Abajo pulsa **Commit changes**.

## Paso 2: compilar

1. En tu repositorio abre la pestaña **Actions**.
2. Si te pide habilitarlas, acepta. La compilación empieza sola (tarda unos 10–20 minutos).
3. Cuando termine con ✅, entra en la ejecución y baja hasta **Artifacts**. Descarga **Mod-listo**.
4. Descomprime: dentro está `usuario.boost-fps.geode`, que sirve para Windows, Android, Mac y iOS.

Si sale ❌ en alguna plataforma, entra a ese paso, copia el texto rojo del error y pásamelo para corregirlo.

## Paso 3: instalarlo

- **Windows:** copia el `.geode` a la carpeta `geode\mods` dentro de la carpeta de Geometry Dash.
- **Android:** cópialo a `Android/media/com.geode.launcher/game/geode/mods/`.
- Abre el juego, ve a Geode → **Mods** y comprueba que "Boost FPS" aparece activado.

## Ajustes

Dentro del juego: Geode → Mods → Boost FPS → ajustes.

| Ajuste | Qué hace |
|---|---|
| Mostrar FPS | Enciende o apaga el contador |
| Posición / Tamaño / Opacidad | Cómo se ve el contador |
| Mostrar detalles | Agrega FPS mínimos y milisegundos por fotograma |
| Color según rendimiento | Verde, amarillo o rojo |
| Límite de FPS en niveles / menús | 0 = no toca nada. En menús, 30 ahorra batería y calor |
| Liberar memoria al salir de un nivel | Descarga texturas sin uso |

## Notas

- Hecho para **Geode v6.1.0** y **Geometry Dash 2.2091**. Si tu juego tiene otra versión, el mod no se cargará.
- Para ir todavía más ligero, activa también la opción de bajo detalle del propio juego en sus ajustes.
