# Quadtree Visualization

This program builds a simple 2D quadtree from randomly generated points and exports the result in two formats:

- `quadtree.svg` for a static vector graphic
- Gnuplot data and script files for a 2D plot

The implementation lives in `quadtree.cpp`.

## Requirements

- CMake 3.16 or newer
- A C++17 compiler
- Gnuplot on `PATH` if you want the plot window to open automatically

## Build

From the `coding_interview` directory:

```bash
cmake -S . -B build
cmake --build build
```

This produces the `quadtree` executable inside `build/`.

## Run

Run without opening Gnuplot:

```bash
./build/quadtree
```

Run and ask the program to launch Gnuplot:

```bash
./build/quadtree --plot
```

On execution, the program:

1. Generates random 2D points
2. Inserts them into a quadtree
3. Writes visualization output files in the current working directory
4. Optionally launches Gnuplot when `--plot` is passed

## Files Generated

When the program runs from the build directory, it writes:

- `build/quadtree.svg`
- `build/quadtree_points.dat`
- `build/quadtree_rectangles.dat`
- `build/quadtree_plot.gnuplot`

If you run the executable from another directory, the files are created there instead.

## Manual Gnuplot Execution

If Gnuplot does not open automatically, run:

```bash
gnuplot -persist build/quadtree_plot.gnuplot
```

## Testing

CTest is enabled through CMake. After building, run:

```bash
ctest --test-dir build --output-on-failure
```

This runs the `quadtree_smoke_test`, which executes the program and checks that it completes successfully.

## CI/CD

A GitHub Actions workflow is included at `.github/workflows/quadtree-ci.yml`.

The pipeline:

- configures the project with CMake
- builds the executable
- runs the CTest smoke test
- checks that the visualization output files were generated
- uploads the generated files as workflow artifacts

## Notes

- The quadtree boundary is currently fixed in `quadtree.cpp`.
- The input points are randomly generated on each run, so the visualization changes each time.
- The CI pipeline does not open Gnuplot; it only verifies the exported files.
