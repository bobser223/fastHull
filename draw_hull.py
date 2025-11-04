import math
from pathlib import Path
from typing import List, Tuple

import matplotlib.pyplot as plt


def load_points(path: Path) -> List[Tuple[float, float]]:
    points: List[Tuple[float, float]] = []
    with path.open("r", encoding="utf-8") as fh:
        for line in fh:
            stripped = line.strip()
            if not stripped:
                continue
            x_str, y_str = stripped.split()
            points.append((float(x_str), float(y_str)))
    return points


def polar_sort(points: List[Tuple[float, float]]) -> List[Tuple[float, float]]:
    cx = sum(x for x, _ in points) / len(points)
    cy = sum(y for _, y in points) / len(points)
    # Сортуємо за кутом і відстанню, щоби уникнути перетинів при однаковому куті.
    return sorted(
        points,
        key=lambda p: (
            math.atan2(p[1] - cy, p[0] - cx),
            (p[0] - cx) ** 2 + (p[1] - cy) ** 2,
        ),
    )


def main() -> None:
    points_path = Path("points.txt")
    hull_path = Path("hull.txt")

    points = load_points(points_path)
    hull_points = load_points(hull_path)
    if not points or not hull_points:
        raise ValueError("Файли points.txt та hull.txt мають містити принаймні по одній точці.")

    sorted_hull = polar_sort(hull_points)

    xs, ys = zip(*points)
    hx, hy = zip(*sorted_hull)
    hx_closed = list(hx) + [hx[0]]
    hy_closed = list(hy) + [hy[0]]

    plt.figure(figsize=(8, 8))
    plt.scatter(xs, ys, c="steelblue", label="Всі точки")
    plt.plot(hx_closed, hy_closed, c="crimson", linewidth=2, label="Опукла оболонка")
    plt.scatter(hx, hy, c="crimson")
    plt.legend()
    plt.axis("equal")
    plt.title("Точки та їхня оболонка")
    plt.show()


if __name__ == "__main__":
    main()