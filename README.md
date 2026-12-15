# Geometry Tool

An interactive C++17 calculator for plane geometry, originally written for the Introduction to Programming course at Sofia University.

## Build and try it

```sh
c++ -std=c++17 -Wall -Wextra -Wpedantic Geometry-Tool-Project.cpp -o geometry
./geometry --self-test
./geometry
```

Choose `Y` at the welcome prompt. Option `11` classifies a triangle. Enter each vertex as an x-coordinate, a y-coordinate and a name. You can also pipe a complete session into the program.

```sh
printf 'Y 11 0 0 A 3 0 B 0 4 C N\n' | ./geometry
```

The report for those vertices gives area `6`, sides `3, 5, 4`, type `scalene` and angle classification `right`. Use the same input with option `5` to see the medians, altitudes and perpendicular bisectors.

## Menu

| Options | Operations |
| --- | --- |
| 1–4 | Check point membership, construct parallels and perpendiculars, intersect lines |
| 5, 11 | Construct triangle lines or classify a triangle |
| 6, 7, 12, 13 | Find tangents, intersect a parabola with a line or inspect its vertex and discriminant |
| 8 | Classify a quadrilateral from four lines |
| 9, 10 | Measure point-to-line distance or build a line through two points |
| 0 | Exit |

Type coefficients in the order shown by the prompts. Direct line input uses `y = ax + b`. Option `10` can construct vertical lines from points with equal x-coordinates. Parabolas use `y = ax² + bx + c`. Names are single words containing letters, digits or underscores.

Calculations use double precision. Most geometric comparisons treat differences smaller than `1e-6` as zero. The quadratic solver compares the discriminant with a scale-dependent rounding bound and derives the smaller root from the product of the roots to reduce cancellation.

The built-in checks return a nonzero exit status on failure. They cover line intersections, triangle degeneracy, tangent and near-miss cases, widely separated quadratic roots and invalid sets of quadrilateral sides.
