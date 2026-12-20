# Geometry Tool

A C++17 command-line calculator for plane geometry. Its 13 operations cover lines, triangles, quadrilaterals and parabolas. I built the [single-file program](Geometry-Tool-Project.cpp) for the Introduction to Programming course at Sofia University.

## Build and run

Use a C++17 compiler and the standard library. Run the following commands from the repository root.

```sh
c++ -std=c++17 -Wall -Wextra -Wpedantic Geometry-Tool-Project.cpp -o geometry
./geometry --self-test
./geometry
```

Enter `Y` at the welcome prompt and choose an operation. Enter each point as an x-coordinate, a y-coordinate and a name. Names can contain letters, digits and underscores.

## Classify a triangle

Option `11` reports the side lengths, area, side and angle classifications, and centroid. This shell command runs a complete session with vertices **A = (0, 0)**, **B = (3, 0)** and **C = (0, 4)**.

```sh
printf 'Y 11 0 0 A 3 0 B 0 4 C N\n' | ./geometry
```

The report includes the following values.

```text
Area: 6
Side AB: 3
Side BC: 5
Side CA: 4
Type by sides: scalene
Type by angles: right
Centroid: (1,1.333333)
```

Change `0 4 C` to `4 0 C` to see how the program handles collinear vertices. For the original triangle, change `11` to `5` to construct its medians, altitudes and perpendicular bisectors.

## Menu guide

| Object | Options |
| --- | --- |
| Lines | `1` Point membership · `2` Parallel · `3` Perpendicular · `4` Intersection · `9` Point-to-line distance · `10` Line through two points |
| Triangles | `5` Construction lines · `11` Classification and measurements |
| Parabolas | `6` Tangents from a point on the x-axis · `7` Intersection with a line · `12` Vertex and discriminant · `13` Tangent at a point |
| Quadrilaterals | `8` Classify a figure from four lines |
| Session | `0` Exit |

Direct line input uses **y = ax + b**. To construct a vertical line, choose `10` and enter two distinct points with the same x-coordinate. Parabola input uses **y = ax² + bx + c**.

## Numerical checks

The calculator accepts double-precision coordinates and uses wider intermediate arithmetic where available. Triangle classification uses a translated determinant and the signs of dot products. The roundoff allowance scales with the terms in each comparison. For line–parabola intersections and tangents from the x-axis, the solver rescales the polynomial before computing its discriminant and recovers the smaller root in magnitude from the product of the roots to reduce cancellation.

[GitHub Actions](.github/workflows/verify.yml) compiles the program and runs `--self-test`. The checks cover intersections, tangency, near misses, tiny and large triangles, translated lines, invalid quadrilaterals, widely separated roots and number formatting. A failed check returns a nonzero exit status.
