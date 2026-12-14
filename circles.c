#include <errno.h>
#include <math.h>
#include <stdio.h>
#include <stdlib.h>

#ifndef M_PI
#define M_PI 3.14159265358979323846
#endif

static int parse_double(const char *str, double *out) {
    if (str == NULL || *str == '\0') {
        return 0;
    }
    char *end = NULL;
    errno = 0;
    double val = strtod(str, &end);
    if (errno != 0 || end == str || *end != '\0' || !isfinite(val)) {
        return 0;
    }
    *out = val;
    return 1;
}

int main(int argc, char *argv[]) {
    if (argc != 2) {
        fprintf(stderr, "Usage: %s <positive_radius>\n", argv[0]);
        return EXIT_FAILURE;
    }

    double radius = 0.0;
    if (!parse_double(argv[1], &radius)) {
        fprintf(stderr, "Error: radius must be a finite number.\n");
        return EXIT_FAILURE;
    }

    if (radius <= 0.0) {
        fprintf(stderr, "Error: radius must be a positive non-zero number.\n");
        return EXIT_FAILURE;
    }

    double diameter = 2.0 * radius;
    double circumference = 2.0 * M_PI * radius;
    double area = M_PI * radius * radius;
    double surface_area = 4.0 * M_PI * radius * radius;
    double volume = (4.0 / 3.0) * M_PI * radius * radius * radius;

    if (!isfinite(diameter) || !isfinite(circumference) ||
        !isfinite(area) || !isfinite(surface_area) || !isfinite(volume)) {
        fprintf(stderr, "Error: calculated dimension overflowed.\n");
        return EXIT_FAILURE;
    }

    printf("Diameter: %.5f\n", diameter);
    printf("Circumference: %.5f\n", circumference);
    printf("Area: %.5f\n", area);
    printf("Sphere surface area: %.5f\n", surface_area);
    printf("Sphere volume: %.5f\n", volume);

    return EXIT_SUCCESS;
}