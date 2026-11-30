#define _USE_MATH_DEFINES
#include <stdio.h>
#include <math.h>

#define KM_PER_DEGREE 111.3
#define EARTH_RAD 6378.388

typedef struct {
    const char* name;
    double lat;
    double lon;
} Coordinate;

double toRad(double angle);

double deltaY(Coordinate p1, Coordinate p2);
double deltaX(Coordinate p1, Coordinate p2);

double localDistanceKm(Coordinate p1, Coordinate p2);
double distanceKm(Coordinate p1, Coordinate p2);

int main(void)
{
    Coordinate points[] = {
        {"HAW Hamburg",        53.557078,   10.023109},
        {"Eiffel Tower",       48.858363,    2.294481},
        {"Palma de Mallorca",  39.562553,    2.661947},
        {"Las Vegas",          36.156214, -115.148736},
        {"Copacabana",        -22.971177,  -43.182543},
        {"Waikiki Beach",      21.281004, -157.837456},
        {"Surfer's Paradise", -28.002695,  153.431781}
    };

    size_t count = sizeof(points) / sizeof(points[0]);

    printf("  %-20s  %12s  %12s  %15s  %21s\n",
        "Location", "Latitude", "Longitude",
        "Distance to HAW", "Local distance to HAW");

    printf("------------------------------------------------------------------------------------\n");

    for (size_t i = 0; i < count; i++)
    {
        printf("  %-20s  %12.6f  %12.6f  %15.1f  %21.1f\n",
            points[i].name,
            points[i].lat,
            points[i].lon,
            distanceKm(points[0], points[i]),
            localDistanceKm(points[0], points[i]));
    }

    getchar();
    return 0;
}

double toRad(double angle)
{
    return angle * M_PI / 180.0;
}

double deltaY(Coordinate p1, Coordinate p2)
{
    return KM_PER_DEGREE * fabs(p1.lat - p2.lat);
}

double deltaX(Coordinate p1, Coordinate p2)
{
    return KM_PER_DEGREE * fabs(p1.lon - p2.lon) * cos(
        toRad((p1.lat + p2.lat) / 2.0)
    );
}

double localDistanceKm(Coordinate p1, Coordinate p2)
{
    return hypot(deltaX(p1, p2), deltaY(p1, p2));
}

double distanceKm(Coordinate p1, Coordinate p2)
{
    double x =
        sin(toRad(p1.lat)) * sin(toRad(p2.lat))
        + cos(toRad(p1.lat)) * cos(toRad(p2.lat))
        * cos(toRad(p2.lon - p1.lon));

    return EARTH_RAD * acos(fmax(-1.0, fmin(1.0, x)));
}