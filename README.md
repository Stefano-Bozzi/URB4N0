<div align="center">

# URB4N0

**Interactive C++ simulator for visualizing graph routing algorithms on real-world city maps**

[![Language](https://img.shields.io/badge/Language-C%2B%2B17-00599C?style=flat-square&logo=c%2B%2B)](https://isocpp.org/)
[![CMake](https://img.shields.io/badge/CMake-3.15%2B-064F8C?style=flat-square&logo=cmake)](https://cmake.org/)
[![SFML](https://img.shields.io/badge/SFML-3.0-8CC445?style=flat-square&logo=sfml)](https://www.sfml-dev.org/)
[![Data](https://img.shields.io/badge/Data-OpenStreetMap-7EBC6F?style=flat-square&logo=openstreetmap)](https://www.openstreetmap.org/)

[Overview](#overview) •
[Architecture & Complexity](#architecture--complexity) •
[Prerequisites](#prerequisites) •
[Data Preparation](#data-preparation-workflow) •
[Building](#building) •
[Usage](#usage) •
[Future Improvements](#future-improvements) •
[Contributing](#contributing) •
[License](#license) •
[Acknowledgements](#acknowledgements) •
[Author](#author)

</div>

---

## Overview

**URB4N0** is an interactive C++ application that solves and visualizes the Single-Source Shortest Path problem on urban road networks using **Dijkstra's algorithm**. 

The program parses a road network graph extracted from OpenStreetMap (`.pycgrc` / `.pycgr` format) and overlays it onto the corresponding raster map image using **SFML 3**. It is designed to compare—both theoretically and empirically—how different data structures and edge-weight metrics affect shortest-path computation.

<div align="center">
<table style="width: 100%; table-layout: fixed;">
   <tr>
     <td align="center"><b>Metric Comparison: <code>time</code> vs <code>space</code></b></td>
     <td align="center"><b>Performance: <code>priority-queue</code> vs <code>matrix</code></b></td>
   </tr>
   <tr>
     <td>
       <img src="assets/demo_space_vs_time.gif"
            alt="Space vs Time Routing Demo"
            style="width: 100%; max-width: 100%; height: auto;"/>
     </td>
     <td>
       <img src="assets/demo_matrix_vs_pq.gif"
            alt="Matrix vs Priority Queue Benchmark"
            style="width: 100%; max-width: 100%; height: auto;"/>
     </td>
   </tr>
   <tr>
     <td align="center"><i>Vehicular fastest route (left) vs shortest distance (right)</i></td>
     <td align="center"><i>Priority Queue (left, 0.038672 s) vs Matrix (right, 0.794631 s)</i></td>
   </tr>
</table>
</div>

---

## Architecture & Complexity

The solver implements two classic representations of the graph $G = (V, E)$ and the unvisited vertex set $V \setminus S$:

| Mode | Graph Representation | $V \setminus S$ Structure | Initialization | Extract-Min (Total) | Relaxation (Total) | Total Time $T$ | Total Space $S$ |
| :--- | :--- | :--- | :---: | :---: | :---: | :---: | :---: |
| **`matrix`** | Adjacency Matrix | Unordered Array | $O(\|V\|)$ | $O(\|V\|^2)$ | $O(\|V\|^2)$ | $O(\|V\|^2)$ | $O(\|V\|^2)$ |
| **`priority-queue`** | Adjacency List | Binary Min-Heap | $O(\|V\|)$ | $O(\|V\| \log \|V\|)$ | $O(\|E\| \log \|V\|)$ | $O((\|V\| + \|E\|) \log \|V\|)$ | $O(\|V\| + \|E\|)$ |

Both implementations support two strictly positive edge-weight metrics $w: E \to \mathbb{R}^+$:

* **`space`** *(Distance)*: $w(u,v) = length$, minimizing physical distance in meters.
* **`time`** *(Travel Time)*: $w(u,v) = \frac{length}{speed}$, minimizing estimated traversal time based on road lengths and speed limits.

---

## Prerequisites

| Dependency | Minimum Version | Purpose |
| :--- | :--- | :--- |
| **C++ Compiler** | C++17 (`g++` / `clang++`) | Core application compilation |
| **CMake** | 3.15+ | Build system configuration |
| **[SFML](https://www.sfml-dev.org/)** | 3.0 (`Graphics`, `Window`, `System`) | Hardware-accelerated 2D rendering and windowing |
| **Python 3** *(optional)* | 3.x | Required only to convert raw `.osm` files via [OsmToRoadGraph](https://github.com/AndGem/OsmToRoadGraph) |

---

## Data Preparation Workflow

`URB4N0` does not fetch map data from the internet at runtime. It requires two local files: a raster background image and a plain-text road graph file (`.pycgrc` or `.pycgr`).

> [!NOTE]
> If you already have a matching map image and `.pycgrc` dataset, you can skip directly to the [Building](#building) section.

### 1. Exporting the OpenStreetMap Data (`.osm`) and Map Image

1. Open [OpenStreetMap](https://www.openstreetmap.org/), navigate to the **Export** tab, and manually select the bounding box of the target area.
2. Record the exact coordinates of the 4 bounding box borders:
   * `min_lon` (West border)
   * `min_lat` (South border)
   * `max_lon` (East border)
   * `max_lat` (North border)
3. Export the `.osm` XML file for the selected region.
4. Save a raster map image covering the **exact same bounding box**.

> [!TIP]
> SFML supports `.png`, `.jpg`/`.jpeg`, `.bmp`, `.tga`, `.gif`, `.psd`, `.hdr`, `.pic`, and `.pnm` formats. Lossless `.png` is recommended for sharp street rendering.

> [!IMPORTANT]
> **Coordinate Alignment & Bounding Box Calibration**  
> To project geographical node coordinates $(\text{lon}, \text{lat})$ onto window pixel coordinates $(x, y)$, the program requires the geographical boundaries of the background image.  
> If no coordinates are passed via the CLI, `URB4N0` falls back to the minimum and maximum coordinates found among the graph nodes (`get_min_x()`, `get_max_x()`, `get_min_y()`, `get_max_y()`). Because road nodes rarely lie on the exact corners of a cropped image (e.g., due to parks, rivers, or buildings along the borders), passing the 4 image border coordinates explicitly via the CLI is strongly recommended to guarantee pixel-accurate alignment.

### 2. Generating the Graph File (`.pycgrc`)

Use **[OsmToRoadGraph](https://github.com/AndGem/OsmToRoadGraph)** to convert the `.osm` XML file into a road graph:

```bash
git clone https://github.com/AndGem/OsmToRoadGraph.git
cd OsmToRoadGraph
python3 run.py -f /path/to/map.osm -n c -c

```

| Flag | Description |
| :--- | :--- |
| `-f <file.osm>` | Path to the input `.osm` XML file. |
| `-n {p,b,c}` | Selects the transportation network (`p` = pedestrian, `b` = bicycle, `c` = car). |
| `-c` (`--contract`) | Generates a contracted **`.pycgrc`** file in addition to the raw `.pycgr` file. |

> [!WARNING]
> Raw `.pycgr` files retain every intermediate geometry node used by OpenStreetMap to approximate road curves, inflating $|V|$. Always prefer the contracted **`.pycgrc`** output generated by the `-c` flag: it merges intermediate degree-2 vertices into single edges while preserving intersection topology and exact road lengths.

---

## Building

*(If you already have a pre-built binary, skip to [Usage](#usage)).*

From the root directory of the repository:

```bash
# 1. Configure the build directory
cmake -S . -B build

# 2. Compile the executable
cmake --build build
```

The compiled binary will be generated at `./build/urb4n0`.

---

## Usage

### Syntax

Arguments are positional; optional parameters must be provided in the following order:

```bash
./build/urb4n0 <map_image.png> <map_data.pycgrc> [priority-queue|matrix [space|time [min_lon min_lat max_lon max_lat]]]
```

### Command-Line Arguments

| Argument | Status | Default | Description |
| :--- | :--- | :--- | :--- |
| `<map_image.png>` | **Required** | — | Path to the background raster map image. |
| `<map_data.pycgrc>` | **Required** | — | Path to the `.pycgrc` (or `.pycgr`) road network file. |
| `[priority-queue|matrix]` | Optional | `matrix` | Data structure used for the graph and $V \setminus S$. |
| `[space|time]` | Optional | `space` | Edge weight metric (`space` = meters, `time` = length / speed limit). |
| `[min_lon] [min_lat] [max_lon] [max_lat]` | Optional | Node bounds | Explicit geographical bounding box of the map image. |

### Examples

**1. Adjacency Matrix + Unordered Array (`space` metric, explicit bounding box):**

```bash
./build/urb4n0 map_U_1.png map.pycgrc matrix space 9.1420000 45.4425500 9.2186500 45.4992500
```

**2. Adjacency List + Binary Min-Heap (`time` metric, explicit bounding box):**

```bash
./build/urb4n0 map_U_1.png map.pycgrc priority-queue time 9.1420000 45.4425500 9.2186500 45.4992500
```

**3. Default configuration (`matrix`, `space`, automatic node-based bounding box):**

```bash
./build/urb4n0 map_U_1.png map.pycgrc
```

### Interactive Controls

| Input | Action | Visual / Terminal Feedback |
| :--- | :--- | :--- |
| **Mouse Hover** | Inspect road nodes | Highlights the nearest node within a 5px radius in **Light Blue**. |
| **1st Left-Click** | Select Start Node ($v_0$) | Marks the source vertex in **Green**. |
| **2nd Left-Click** | Select End Node ($v_{\text{end}}$) | Marks the destination vertex in **Red**. |
| **Enter Key** | Run Dijkstra's Algorithm | Logs real-time $D[v]$ relaxations and phase timings to the terminal; animates the visited set $S$ (**Blue/Violet**) and optimal path (**Purple**) on the map. |
| **3rd Left-Click** | Reset & New Selection | Clears the previous run's visualization and sets a new Start Node. |

---

## Future Improvements

Planned extensions and architectural refinements for future releases include:

- **Multi-Modal Network Profiles**: Support dedicated network graphs and traversal rules for different transportation modes (`pedestrian`, `bicycle`, `car`), rather than relying solely on distance vs. speed-limit weighting on a single road graph.
- **Native Graph Format & Parser**: Decouple the application from the external `.pycgrc` / `.pycgr` format by introducing a custom, standardized graph format with stricter schema validation and file-type checking.
- **Flexible CLI Argument Parsing**: Replace strict positional arguments with flag-based options (e.g., `--mode`, `--metric`, `--bbox`) for a more intuitive command-line interface.
- **Automated OpenStreetMap Pipeline**: Integrate a built-in data fetching and conversion pipeline to download bounding-box `.osm` data and matching map tiles directly, removing manual preprocessing steps.

---

## Contributing

If you'd like to report a bug, suggest a feature, or submit code, feel free to open an issue or a pull request.  
Please include a clear and detailed description of your changes or suggestions.

## License

The code is released under the MIT License. The MIT License is a permissive software license from the Massachusetts Institute of Technology that places very few restrictions on reuse. For more details and the complete license text, see the [LICENSE](./LICENSE) file.

## Acknowledgements

URB4N0 does not depend on the external data preparation tools listed below. Its implementation is self-contained and operates on road network datasets provided in the `.pycgrc` format, introduced by OsmToRoadGraph.

The following resources are acknowledged for their contribution to the data preparation workflow and as a possible way to obtain the required input format:

- [OpenStreetMap](https://www.openstreetmap.org/) for providing the geographical road network data.
- [OsmToRoadGraph](https://github.com/AndGem/OsmToRoadGraph) for introducing the `.pycgrc` format and providing an optional tool to convert OpenStreetMap `.osm` data into contracted road graph datasets.

Neither tool is a software dependency of URB4N0. The application does not rely on OsmToRoadGraph's implementation or conversion pipeline, but only on the resulting graph file format.

## Author

Developed by [Stefano-Bozzi](https://github.com/Stefano-Bozzi).
