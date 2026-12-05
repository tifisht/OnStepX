#pragma once

struct SolarPosition {
  double raHours;
  double decDegrees;
  double altitudeDegrees;
  double raArcsecondsPerSecond;
  double decArcsecondsPerSecond;
};

// Body order is Sun, Moon, Mercury, Venus, Mars, Jupiter, Saturn, Uranus, Neptune.
bool calculateSolarPosition(int body, double julianDateUt, double latitudeDegrees,
  double longitudeEastDegrees, double elevationMeters, SolarPosition &result);
