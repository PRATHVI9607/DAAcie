# DAA Lab — CIE

A collection of Design & Analysis of Algorithms (DAA) programs written in C.

## Downloading a single file directly (Linux)

You don't need to clone the whole repository to grab one file. Every file has a
**raw** URL of the form:

```
https://raw.githubusercontent.com/PRATHVI9607/DAAcie/main/<FILENAME>
```

Pick whichever tool you have installed.

### Using `wget`

```bash
wget https://raw.githubusercontent.com/PRATHVI9607/DAAcie/main/dijkstra.c
```

This saves `dijkstra.c` into your current directory. To save under a different
name, use `-O`:

```bash
wget -O myfile.c https://raw.githubusercontent.com/PRATHVI9607/DAAcie/main/dijkstra.c
```

### Using `curl`

```bash
curl -O https://raw.githubusercontent.com/PRATHVI9607/DAAcie/main/dijkstra.c
```

`-O` keeps the original filename. To choose your own name, use lowercase `-o`:

```bash
curl -o myfile.c https://raw.githubusercontent.com/PRATHVI9607/DAAcie/main/dijkstra.c
```

> Just replace `dijkstra.c` with any file you want, e.g. `heapsort.c`,
> `knapsack.c`, `prim.c`, etc.

## Available programs

| File                | Algorithm                          |
|---------------------|------------------------------------|
| `dijkstra.c`        | Dijkstra's shortest path           |
| `floydwarshall.c`   | Floyd–Warshall all-pairs shortest path |
| `heapsort.c`        | Heap Sort                          |
| `horspool.c`        | Horspool's string matching         |
| `knapsack.c`        | 0/1 Knapsack (dynamic programming) |
| `mergesort.c`       | Merge Sort                         |
| `nqueens.c`         | N-Queens (backtracking)            |
| `prim.c`            | Prim's minimum spanning tree       |
| `toposort.c`        | Topological Sort                   |

Files ending in `_imp.c` are the shorter/simplified ("important") versions of
the same programs.

## Compiling and running (Linux)

After downloading, compile with `gcc` and run the resulting binary:

```bash
gcc dijkstra.c -o dijkstra
./dijkstra
```
