# Lab 4 - Redes y Sistemas Distribuidos 2026
**Grupo 02 — FAMAF, UNC**

Simulación y análisis de estrategias de enrutamiento en redes de anillo usando OMNeT++.

---

## Estructura del repositorio

```
├── omnetpp.ini          # Configuración de simulaciones
├── network.ned          # Definición de la topología de red
├── src/                 # Código fuente C++ (módulos App, Net, Lnk)
├── paper/               # Artículo científico en LaTeX
│   └── paper.tex
├── poster/              # Poster en LaTeX
│   ├── lab4-poster.tex
│   └── figuras/
├── imgs/                # Gráficos hechos por nosotros a partir de la ejecución de Omnet
└── README.md
```

---

## Tags de entrega

| Tag | Descripción |
|-----|-------------|
| `v0.0.1-EntregaParcial` | Entrega parcial (paper hasta sección 3.2 inclusive) |
| `v0.0.2-EntregaFinal` | Entrega final completa |

Para checkoutear la entrega parcial:

```bash
git checkout v0.0.1-EntregaParcial
```

---

## Requisitos

- [OMNeT++ 6.x](https://omnetpp.org/download/) con el IDE o la herramienta de línea de comandos (`opp_run`)
- Una distribución LaTeX (TeX Live, MiKTeX, etc.) con `pdflatex`

### Configurar el entorno de OMNeT++
 
Los comandos `opp_makemake`, `make` y `opp_run` solo están disponibles después de sourcear el entorno. Hay que hacerlo **en cada terminal nueva** antes de compilar o simular:
 
```bash
source ~/omnetpp-6.x.x/setenv
```
 
Reemplazar `omnetpp-6.x.x` con la versión instalada (ej: `omnetpp-6.0.3`). Para no tener que repetirlo en cada sesión, se puede agregar al `~/.bashrc`:
 
```bash
echo "source ~/omnetpp-6.x/setenv" >> ~/.bashrc
```


## Ejecutar simulaciones en OMNeT++

El proyecto tiene dos versiones del algoritmo de enrutamiento. Para reproducir los resultados de análisis (algoritmo de la cátedra) hay que pararse en la entrega parcial; para el algoritmo propio, en la entrega final.

---

### Algoritmo de la cátedra (kickstarter) — `v0.0.1-EntregaParcial`

```bash
git checkout v0.0.1-EntregaParcial
```

**Compilar:**

```bash
opp_makemake -f --deep
make
```

**Caso 1 — node[0] y node[2] hacia node[5]:**

Configuración `[General]` de `omnetpp.ini`, corre por defecto.

```bash
./redes26lab4g02 -u Cmdenv omnetpp.ini
```

- `node[0]` y `node[2]` generan tráfico con `interArrivalTime = exponential(1)` y `packetByteSize = 125000` bytes hacia `node[5]`.
- El algoritmo enruta siempre por `toLnk[0]` (sentido horario), sin considerar el camino más corto.

**Caso 2 — Todos los nodos hacia node[5], barrido de interArrivalTime:**

Configuración `[Config Caso2]`. Los nodos 0, 1, 2, 3, 4, 6 y 7 generan tráfico hacia `node[5]` variando el `interArrivalTime` de 1 a 7 segundos.

```bash
# Correr todas las combinaciones de iat
./redes26lab4g02 -u Cmdenv omnetpp.ini -c Caso2

# Correr un valor específico (ej: iat=3.0 es la corrida índice 2)
./redes26lab4g02 -u Cmdenv omnetpp.ini -c Caso2 -r 2
```

> El índice de corrida (`-r`) empieza en 0. Los valores de `iat` son: 1.0, 2.0, 3.0, 4.0, 5.0, 6.0, 7.0.

---

### Algoritmo propio (Hello/Echo) — `v0.0.2-EntregaFinal`

```bash
git checkout v0.0.2-EntregaFinal
```

**Compilar:**

```bash
opp_makemake -f --deep
make
```

**Caso 1 y Caso 2** se corren con los mismos comandos que arriba. La diferencia está en `Net.cc`: ahora cada nodo descubre la topología con mensajes Hello/Echo en la inicialización y elige la interfaz de menor costo en saltos.

```bash
# Caso 1
./redes26lab4g02 -u Cmdenv omnetpp.ini

# Caso 2 (todas las corridas)
./redes26lab4g02 -u Cmdenv omnetpp.ini -c Caso2
```

---

### Desde el IDE de OMNeT++ (cualquier versión)

1. Importar el proyecto: **File → Import → General → Existing Projects into Workspace**.
2. Seleccionar la carpeta raíz del repositorio.
3. Compilar con **Project → Build All** (o `Ctrl+B`).
4. Click derecho sobre `omnetpp.ini` → **Run As → OMNeT++ Simulation**.
5. Seleccionar la configuración deseada (**General** para Caso 1, **Caso2** para Caso 2).

---

## Compilar el paper (LaTeX)

El paper se encuentra en la carpeta `paper/`.

```bash
cd paper/
pdflatex lab4-paper.tex
pdflatex lab4-paper.tex   # segunda pasada para referencias cruzadas
```

El PDF resultante queda en `paper/paper.pdf`.

---

## Compilar el poster (LaTeX)

El poster se encuentra en la carpeta `poster/`.

```bash
cd poster/
pdflatex lab4-poster.tex
pdflatex lab4-poster.tex   # segunda pasada para referencias
```

Si hay un script de compilación disponible:

```bash
cd poster/
bash compilar.sh
```

El PDF resultante queda en `poster/lab4-poster.pdf`.

---

## Descripción del modelo

La red consiste en **8 nodos** dispuestos en un anillo, conectados por enlaces full-duplex de **1 Mbps** y **100 µs** de delay.

Cada nodo tiene:
- **App**: generador de tráfico configurable (`interArrivalTime`, `packetByteSize`, `destination`).
- **Net**: capa de red encargada del enrutamiento.
- **Lnk[0] y Lnk[1]**: capas de enlace con buffer hacia cada vecino.

Para más detalle leer el paper.
