#pragma once

namespace services::location {

/** Load saved lat/lon from NVS, or use config defaults. Call once before WiFi setup. */
void init();

/** Factory defaults when nothing is stored (also used for portal field prefill). */
double lat();
double lon();

/** Local east/north offsets and distance, with latitude-scaled longitude. */
void offsetKmFromCenter(double lat, double lon, float* east_km, float* north_km,
                        float* distance_km);

/** Check portal coordinates without changing saved or active settings. */
bool validFromStrings(const char* lat_str, const char* lon_str);

/** Parse portal strings, validate, persist to NVS, update runtime values. */
bool saveFromStrings(const char* lat_str, const char* lon_str);

/** Clear stored coordinates (e.g. with WiFi credential reset). */
void clear();

}  // namespace services::location
