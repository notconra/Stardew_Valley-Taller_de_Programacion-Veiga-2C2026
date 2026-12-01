# Stardew Valley - Grupo 17

Versión reducida y multijugador de Stardew Valley [1], desarrollada como Trabajo Práctico Final para la materia Taller de Programación (cátedra Veiga, 2do cuatrimestre 2026, codigo TA045) - Facultad de Ingeniería, Universidad de Buenos Aires.

El proyecto consta de tres aplicaciones: un **servidor** con la lógica de todas las partidas, un **cliente** (lobby en Qt y juego en SDL) y un **editor de mundos** en Qt.

## Instalación

El script `instalar.sh` instala las dependencias del sistema (SDL2, Qt 6, CMake, GoogleTest, etc.), compila el proyecto, corre los tests y copia los binarios, los assets y la configuración a los directorios estándar:

```bash
./instalar.sh
```

También se puede usar `make install`, que corre el mismo script.

Opciones disponibles:

| Flag | Descripción |
|------|-------------|
| `--sin-dependencias` | No instala dependencias con apt (ya están instaladas) |
| `--sin-tests` | Omite la ejecución de los tests |
| `--solo-copiar` | No instala dependencias, no compila ni corre tests: solo copia lo ya compilado |
| `--pisar-configuracion` | Reemplaza los `.toml` instalados (los anteriores quedan como `.toml.anterior`) |

Queda instalado así (`NAME = stardew-valley-g17`):

- **Lanzadores** en `~/.local/bin`: `stardew-valley-g17-servidor`, `stardew-valley-g17-cliente` y `stardew-valley-g17-editor`.
- **Binarios y assets** en `~/.local/share/stardew-valley-g17/` (`bin/` y `Assets/`). Ahí también quedan los mundos del editor (`mundos/`) y las partidas guardadas (`partidas/`).
- **Configuración** en `~/.config/stardew-valley-g17/` (`servidor.toml` y `cliente.toml`). Una reinstalación no la pisa, salvo con `--pisar-configuracion`.

Cada lanzador entra a la carpeta de datos y ejecuta el binario con su `.toml`.

Para desinstalar:

```bash
./desinstalar.sh
./desinstalar.sh --todo
```

`make uninstall` equivale a `./desinstalar.sh`.

## Compilación manual

```bash
make deps
make build
cmake --build build --target editor
```

Para correr los tests:

```bash
make test
```

Otros targets:

| Target | Descripción |
|--------|-------------|
| `make format` | Da formato al código con el `.clang-format` del repo |
| `make lint` | Revisa el estilo con cpplint (`CPPLINT.cfg`) |
| `make hooks` | Instala pre-commit y activa los hooks |
| `make check` | Corre todos los hooks sobre todo el repo |
| `make clean` | Borra la carpeta de compilación |

## Ejecución

Desde la raíz del repo (los programas buscan `Assets/` en la carpeta actual):

```bash
./build/server config/servidor.toml
./build/client config/cliente.toml
./build/editor
```
La linea ./build/client config/cliente.toml se puede correr con --id <N> para tener más de un cliente corriendo al mismo tiempo.

Con el juego instalado, se usan los lanzadores: `stardew-valley-g17-servidor`, `stardew-valley-g17-cliente` y `stardew-valley-g17-editor`.

El cliente se conecta al `host` y `puerto` de `cliente.toml` (por defecto `127.0.0.1:8081`). Para jugar entre máquinas distintas, alcanza con poner la IP del servidor en `host`; nosotros usamos Tailscale.

## Arquitectura

### Servidor autoritativo

El estado del mundo vive solo en el servidor. El cliente manda **intenciones** (por ejemplo, "moverse hacia arriba" o "usar el ítem de la ranura 3 sobre tal casilla"), nunca resultados. El servidor valida cada comando con sus propios datos, aplica las reglas y les manda los cambios a los clientes como **eventos**, aunque nadie los haya pedido (pasa el tiempo, se mueve un enemigo, otro jugador planta).

### Protocolo

Protocolo binario propio sobre TCP. Cada mensaje empieza con un byte de tipo (`TipoMensaje`), seguido de campos de ancho fijo en orden de red (big-endian, con `htons`/`htonl`). Los textos van con su largo adelante (`uint16_t`) y con un máximo de 1024 caracteres, que se controla en los dos extremos. El socket implementa la interfaz `ISocket`, y eso permite reemplazarlo por un socket en memoria en los tests.

### Arquitectura de threads

Servidor:

```
Servidor (hilo principal)          - espera 'q' por stdin para cerrar
├── Aceptador (Thread)             - acepta conexiones y libera las terminadas
│   └── por cliente: ConexionConCliente
│       ├── ReceptorDeComandos (Thread) - socket → estado de la conexión → cola de la partida
│       └── EmisorDeEventos   (Thread) - Queue<EventoServidor> → socket
├── AdministradorDePartidas        - monitor: partidas protegidas por mutex
└── por partida: SesionDePartida (Thread) - game loop de tick fijo, dueño del mundo
```

El receptor y el emisor de cada conexión comparten el socket: uno solo lee y el otro solo escribe.

### Queue

Las `Queue<T>` son las bloqueantes de la cátedra. Sin `max_size`, se inicializan con `UINT_MAX - 1` y en la práctica funcionan como colas sin límite.

- `Queue<ComandoDeJugador>` (entrada a cada partida): el game loop usa `try_pop()` y vacía la cola al principio de cada tick sin bloquearse.
- `Queue<EventoServidor>` (salida, una por cliente): el emisor usa `pop()` bloqueante. Como cada cliente tiene su propia cola, un cliente lento no frena a la partida ni a los demás jugadores.
- En el cliente, el hilo principal saca los eventos con `try_pop()` en cada cuadro, así la pantalla no se congela esperando al servidor.

### Game loop y tasa constante

Cada `SesionDePartida` corre un loop de paso fijo. En cada tick aplica los cambios de conexión (jugadores que entran o salen), procesa todos los comandos de la cola, actualiza el mundo (tiempo, cultivos, animales, enemigos) y difunde los cambios. Después duerme hasta la hora del próximo tick con `sleep_until`. Si un tick se atrasa, el siguiente arranca enseguida. La tasa se configura con `ticks_por_segundo` en `servidor.toml` (por defecto, 40).

```cpp
proximo_tick += periodo_de_tick;
const auto ahora = Reloj::now();
if (proximo_tick < ahora) {
    proximo_tick = ahora;
}
std::this_thread::sleep_until(proximo_tick);
```

El cliente dibuja con un límite de cuadros por segundo (`fps_maximos` en `cliente.toml`, por defecto 60).

### Estados de la conexión

Cada conexión pasa por las etapas *sin identificar → lobby → en partida* (patrón State). Cada etapa es una clase que acepta solo sus comandos y rechaza el resto. Si un comando cambia de etapa, devuelve la siguiente.

### Sectores

El mundo se divide en sectores, uno por mapa (granja, pueblo, casa, mercado, centro comunitario y cada nivel de la mina). Cada sector solo les notifica a los jugadores que están en él. El estado de los jugadores y de los NPCs se manda únicamente cuando cambió respecto de lo último enviado.

### Mapas y mundos del editor

Los mapas son archivos TMX y se leen con tinyxml2. Las puertas entre mapas no apuntan a coordenadas, sino a **puntos de llegada con nombre** que marca el mapa de destino, por ejemplo `puerta_casa` o `cueva`. Así funcionan igual con los mundos armados con el editor. Si el punto no existe o no se puede pisar, el servidor usa un lugar de respaldo.

## Tests

Los tests del protocolo usan GoogleTest con un socket falso en memoria (166 tests): primitivas, ida y vuelta de cada comando y evento, y entradas inválidas en el cliente y en el servidor.

```bash
make test
```

## Créditos

### Sockets

Las clases `Socket`, `Resolver`, `LibError` y `ResolverError` están basadas en el código provisto por la cátedra:

- https://github.com/eldipa/hands-on-sockets-in-cpp
- Licencia: GPL v2

### Threads y Queue

Las clases `Thread` y `Queue` están basadas en el código provisto por la cátedra:

- https://github.com/eldipa/hands-on-threads
- Licencia: GPL v2

### Bibliotecas incluidas

- **toml++**, de Mark Gillard (licencia MIT): https://github.com/marzer/tomlplusplus
- **tinyxml2**, de Lee Thomason (licencia zlib): https://github.com/leethomason/tinyxml2

### Assets

Las imágenes, los mapas, los sonidos y las fuentes son los del Stardew Valley original, de ConcernedApe. Es un proyecto académico sin fines de lucro y no es un producto oficial de Stardew Valley.

## Integrantes

- Barletta Brenda
- Docampo Daniel
- Garcia Palau Conrado
- Vezzulla Juan Mateo

## Referencias

[1] Stardew Valley: https://www.stardewvalley.net/
