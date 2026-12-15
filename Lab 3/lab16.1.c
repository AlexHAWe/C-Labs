#define _USE_MATH_DEFINES
#include <stdio.h>
#include <math.h>

#define EARTH_RAD 6378.388

typedef struct {
    const char* name;
    double lat;
    double lon;
} Coordinate;

double toRad(double angle);
double distanceKm(Coordinate p1, Coordinate p2);

double getRouteLengthKm(const double latitudes[], const double longitudes[], int count);

int main(void)
{
    double latitudes[] = {
        53.557029, 53.557166, 53.557274, 53.560288, 53.561306,
        53.562015, 53.558241, 53.557900, 53.557203
    };
    double longitudes[] = {
        10.022918, 10.021343, 10.020297, 10.014906, 10.015426,
        10.016568, 10.023244, 10.022142, 10.022632
    };

    int count = sizeof(latitudes) / sizeof(latitudes[0]);

    printf("Route length: %.3f km\n", getRouteLengthKm(latitudes, longitudes, count));

    getchar();
    return 0;
}

double getRouteLengthKm(const double latitudes[], const double longitudes[], int count)
{
    double length = 0.0;

    for (int i = 1; i < count; i++)
    {
        Coordinate from = { "", latitudes[i - 1], longitudes[i - 1] };
        Coordinate to = { "", latitudes[i], longitudes[i] };
        length += distanceKm(from, to);
    }

    return length;
}

double toRad(double angle)
{
    return angle * M_PI / 180.0;
}

double distanceKm(Coordinate p1, Coordinate p2)
{
    double x =
        sin(toRad(p1.lat)) * sin(toRad(p2.lat))
        + cos(toRad(p1.lat)) * cos(toRad(p2.lat))
        * cos(toRad(p2.lon - p1.lon));

    return EARTH_RAD * acos(fmax(-1.0, fmin(1.0, x)));
}
