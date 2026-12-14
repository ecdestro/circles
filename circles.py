import math
import sys


def calc_dimensions(radius: float) -> dict[str, float]:
    if not math.isfinite(radius):
        raise ValueError("Radius must be a finite number.")
    if radius <= 0.0:
        raise ValueError("Radius must be a positive non-zero number.")

    dims = {
        "Diameter": 2.0 * radius,
        "Circumference": 2.0 * math.pi * radius,
        "Area": math.pi * (radius ** 2),
        "Sphere surface area": 4.0 * math.pi * (radius ** 2),
        "Sphere volume": (4.0 / 3.0) * math.pi * (radius ** 3),
    }

    if not all(math.isfinite(val) for val in dims.values()):
        raise OverflowError("Calculated dimension overflowed floating-point range.")

    return dims


def main(argv: list[str]) -> int:
    if len(argv) != 2:
        print(f"Usage: {argv[0]} <positive_radius>", file=sys.stderr)
        return 1

    try:
        radius = float(argv[1])
        dims = calc_dimensions(radius)
    except ValueError as exc:
        print(f"Error: {exc}", file=sys.stderr)
        return 1
    except OverflowError as exc:
        print(f"Math error: {exc}", file=sys.stderr)
        return 1

    for label, value in dims.items():
        print(f"{label}: {value:.5f}")

    return 0


if __name__ == "__main__":
    sys.exit(main(sys.argv))