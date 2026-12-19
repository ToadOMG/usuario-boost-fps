# Boost FPS — cómo convertirlo en un mod que puedas instalar

Este proyecto es el código del mod. Para usarlo hay que "compilarlo" (convertirlo en un archivo `.geode`).
No necesitas instalar nada en tu computadora: lo hace GitHub gratis.

## Si ya tenías la versión 1.0.0

Esa versión tenía una función de "liberar memoria" que causaba los cuadros magenta y negros. Esta versión 1.0.1 la quita.

1. Borra el `usuario.boost-fps.geode` viejo de la carpeta `mods`.
2. Reinicia el juego: los cuadros desaparecen al reiniciar, porque las texturas se vuelven a cargar.
3. Compila esta versión nueva (Paso 1 y 2) e instálala (Paso 3).

Para actualizar el repositorio que ya creaste: ábrelo en GitHub → **Add file → Upload files**, arrastra el contenido de este zip (reemplaza los archivos) y pulsa **Commit changes**. La compilación empieza sola.

## Si el juego dice "Invalid File" al instalarlo

Revisa estas cosas, en orden:

1. En la pestaña **Actions** de GitHub, la última ejecución debe tener **todo en ✅** (Windows, macOS, iOS, Android32, Android64 y "Juntar todo en un archivo"). Si algo falló, no se genera el archivo completo.
2. Baja hasta **Artifacts** y descarga solo **Mod-listo**. Los demás archivos de esa lista son partes sueltas y no sirven.
3. Descomprime `Mod-listo.zip` y usa el `.geode` que sale adentro. No cambies el nombre del archivo ni renombres el zip.
4. En vez de usar el botón de instalar desde dentro del juego, copia el `.geode` directamente a `Android/media/com.geode.launcher/game/geode/mods/`, abre el juego y entra a Geode → **Mods**. Si hay un problema, el mod aparece en la lista con un mensaje de error; mándame una captura.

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
| Forzar modo de bajo detalle | Mantiene activado el bajo detalle del juego. Es lo que más FPS da |
| Calidad de partículas | Normal, Reducida (mitad), Muy reducida (cuarta parte) o Ninguna |
| Límite de FPS en niveles / menús | 0 = no toca nada. En menús, 30 ahorra batería y calor |
| Mostrar FPS, posición, tamaño, opacidad | Cómo se ve el contador |
| Mostrar detalles | Agrega FPS mínimos y milisegundos por fotograma |
| Color según rendimiento | Verde, amarillo o rojo |

## Notas

- Hecho para **Geode v6.1.0** y **Geometry Dash 2.2091**. Si tu juego tiene otra versión, el mod no se cargará.
- El bajo detalle y las partículas reducidas cambian cómo se ve el juego. Si prefieres más calidad, desactívalos en los ajustes.
- Si cambias la calidad de partículas, se aplica por completo al volver a entrar a un nivel.
