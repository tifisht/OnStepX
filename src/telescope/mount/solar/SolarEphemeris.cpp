#include "SolarEphemeris.h"
#include "../../../lib/astronomy-engine/astronomy.h"
#include <cmath>

bool calculateSolarPosition(int body, double julianDateUt, double latitudeDegrees,
  double longitudeEastDegrees, double elevationMeters, SolarPosition &result) {
  static const astro_body_t bodies[] = { BODY_SUN, BODY_MOON, BODY_MERCURY, BODY_VENUS,
    BODY_MARS, BODY_JUPITER, BODY_SATURN, BODY_URANUS, BODY_NEPTUNE };
  if (body < 0 || body >= 9 || !std::isfinite(julianDateUt) ||
      julianDateUt < 2415020.5 || julianDateUt > 2488069.5 ||
      !std::isfinite(latitudeDegrees) || std::fabs(latitudeDegrees) > 90.0 ||
      !std::isfinite(longitudeEastDegrees) || std::fabs(longitudeEastDegrees) > 180.0 ||
      !std::isfinite(elevationMeters) || elevationMeters < -500.0 || elevationMeters > 10000.0) return false;

  astro_observer_t observer = Astronomy_MakeObserver(latitudeDegrees, longitudeEastDegrees, elevationMeters);
  astro_time_t now = Astronomy_TimeFromDays(julianDateUt - 2451545.0);
  astro_time_t before = Astronomy_TimeFromDays(now.ut - 60.0 / 86400.0);
  astro_time_t after = Astronomy_TimeFromDays(now.ut + 60.0 / 86400.0);
  astro_equatorial_t position = Astronomy_Equator(bodies[body], &now, observer, EQUATOR_OF_DATE, ABERRATION);
  astro_equatorial_t previous = Astronomy_Equator(bodies[body], &before, observer, EQUATOR_OF_DATE, ABERRATION);
  astro_equatorial_t next = Astronomy_Equator(bodies[body], &after, observer, EQUATOR_OF_DATE, ABERRATION);
  if (position.status != ASTRO_SUCCESS || previous.status != ASTRO_SUCCESS || next.status != ASTRO_SUCCESS) return false;

  astro_horizon_t horizon = Astronomy_Horizon(&now, observer, position.ra, position.dec, REFRACTION_NONE);
  result.raHours = position.ra;
  result.decDegrees = position.dec;
  result.altitudeDegrees = horizon.altitude;
  // RA is a coordinate rate, without a cos(declination) factor. Wrap across 0h.
  result.raArcsecondsPerSecond = std::remainder(next.ra - previous.ra, 24.0) * 54000.0 / 120.0;
  result.decArcsecondsPerSecond = (next.dec - previous.dec) * 3600.0 / 120.0;
  return std::isfinite(result.raHours) && std::isfinite(result.decDegrees) &&
    std::isfinite(result.altitudeDegrees) && std::isfinite(result.raArcsecondsPerSecond) &&
    std::isfinite(result.decArcsecondsPerSecond);
}
