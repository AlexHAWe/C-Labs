#include <stdio.h>
#include <stdbool.h>

typedef struct {
	double lat;
	double lon;
} Coordinate;

bool isNorthernHemisphere(Coordinate point);
bool isSouthernHemisphere(Coordinate point);

int main(void)
{
	// Northern hemisphere
	Coordinate hamburg = { 53.5511, 9.9937 };
	Coordinate lubeck = { 53.8655, 10.6866 };
	Coordinate newYork = { 40.7128, -74.0060 };

	// Southern hemisphere
	Coordinate sydney = { -33.8688, 151.2093 };
	Coordinate melbourne = { -37.8136, 144.9631 };
	Coordinate buenosAires = { -34.6037, -58.3816 };

	printf("Hamburg(%.3f, %.3f): %s\n", hamburg.lat, hamburg.lon, 
		isNorthernHemisphere(hamburg) ? "North" : (isSouthernHemisphere(hamburg) ? "South" : (isEquator(hamburg) ? "Equator" : "Invalid input")));
	printf("Lubeck(%.3f, %.3f): %s\n", lubeck.lat, lubeck.lon, 
		isNorthernHemisphere(lubeck) ? "North" : (isSouthernHemisphere(lubeck) ? "South" : (isEquator(lubeck) ? "Equator" : "Invalid input")));
	printf("NewYork(%.3f, %.3f): %s\n", newYork.lat, newYork.lon, 
		isNorthernHemisphere(newYork) ? "North" : (isSouthernHemisphere(newYork) ? "South" : (isEquator(newYork) ? "Equator" : "Invalid input")));
	printf("Sydney(%.3f, %.3f): %s\n", sydney.lat, sydney.lon, 
		isNorthernHemisphere(sydney) ? "North" : (isSouthernHemisphere(sydney) ? "South" : (isEquator(sydney) ? "Equator" : "Invalid input")));
	printf("Melbourne(%.3f, %.3f): %s\n", melbourne.lat, melbourne.lon, 
		isNorthernHemisphere(melbourne) ? "North" : (isSouthernHemisphere(melbourne) ? "South" : (isEquator(melbourne) ? "Equator" : "Invalid input")));
	printf("BuenosAires(%.3f, %.3f): %s\n", buenosAires.lat, buenosAires.lon, 
		isNorthernHemisphere(buenosAires) ? "North" : (isSouthernHemisphere(buenosAires) ? "South" : (isEquator(buenosAires) ? "Equator" : "Invalid input")));

	getchar();
	return 0;
}

bool isNorthernHemisphere(Coordinate point)
{
	return point.lat > 0 && point.lat <= 90;
}

bool isSouthernHemisphere(Coordinate point)
{
	return point.lat < 0 && point.lat >= -90;
}

bool isEquator(Coordinate point) {
	return point.lat == 0;
}