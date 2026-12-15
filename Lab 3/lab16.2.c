#define _USE_MATH_DEFINES
#include <stdio.h>
#include <math.h>

#define EARTH_RAD 6378.388
#define LOCATION_COUNT 7

typedef struct {
    const char* name;
    double lat;
    double lon;
} Coordinate;

double toRad(double angle);
double distanceKm(Coordinate p1, Coordinate p2);

double getMaximumDistance(const double coords[][2], int n, int* indexA, int* indexB);

int main(void)
{
    const char* names[LOCATION_COUNT] = {
        "HAW Hamburg",
        "Eiffel Tower",
        "Palma de Mallorca",
        "Las Vegas",
        "Copacabana",
        "Waikiki Beach",
        "Surfer's Paradise"
    };

    const double coords[LOCATION_COUNT][2] = {
        { 53.557078,   10.023109 },
        { 48.858363,    2.294481 },
        { 39.562553,    2.661947 },
        { 36.156214, -115.148736 },
        { -22.971177, -43.182543 },
        { 21.281004, -157.837456 },
        { -28.002695, 153.431781 }
    };

    int indexA = 0;
    int indexB = 0;
    double maxDistance = getMaximumDistance(coords, LOCATION_COUNT, &indexA, &indexB);

    printf("%s and %s have the largest distance (%.1f km).\n",
        names[indexA], names[indexB], maxDistance);
    printf("You'd better not walk. Take a flight, instead.\n");

    getchar();
    return 0;
}

double getMaximumDistance(const double coords[][2], int n, int* indexA, int* indexB)
{
    double maxDistance = 0.0;

    for (int a = 0; a < n; a++)
    {
        for (int b = a + 1; b < n; b++)
        {
            Coordinate pointA = { "", coords[a][0], coords[a][1] };
            Coordinate pointB = { "", coords[b][0], coords[b][1] };
            double distance = distanceKm(pointA, pointB);

            if (distance > maxDistance)
            {
                maxDistance = distance;
                *indexA = a;
                *indexB = b;
            }
        }
    }

    return maxDistance;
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
