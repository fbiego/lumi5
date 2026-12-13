#include "tab5_weather_api.h"

#include <ctype.h>
#include <math.h>
#include <stdio.h>
#include <string.h>

#include "wifi/tab5_http_json.h"

#define GEOCODING_URL "https://geocoding-api.open-meteo.com/v1/search?language=en"
#define FORECAST_URL "https://api.open-meteo.com/v1/forecast"

enum { WEATHER_RESPONSE_CAPACITY = 12 * 1024, WEATHER_TIMEOUT_MS = 8000 };

static void encode_query(const char *query, char encoded[WEATHER_QUERY_SIZE * 3])
{
    static const char hex[] = "0123456789ABCDEF";
    for (const unsigned char *p = (const unsigned char *)query; *p; p++) {
        unsigned char c = *p;
        if ((c >= 'a' && c <= 'z') || (c >= 'A' && c <= 'Z') ||
            (c >= '0' && c <= '9') || c == '-' || c == '_' || c == '.' || c == '~') {
            *encoded++ = (char)c;
        } else {
            *encoded++ = '%';
            *encoded++ = hex[c >> 4];
            *encoded++ = hex[c & 15];
        }
    }
    *encoded = '\0';
}

static const char *read_string(const cJSON *object, const char *key)
{
    const char *text = cJSON_GetStringValue(cJSON_GetObjectItemCaseSensitive(object, key));
    return text ? text : "";
}

static bool read_number(const cJSON *item, double minimum, double maximum, double *value)
{
    if (!cJSON_IsNumber(item) || !(item->valuedouble >= minimum && item->valuedouble <= maximum)) return false;
    *value = item->valuedouble;
    return true;
}

static bool parse_place(const cJSON *entry, weather_place_t *place)
{
    const char *name = read_string(entry, "name");
    const char *region = read_string(entry, "admin1");
    const char *country = read_string(entry, "country");
    if (!*country) country = read_string(entry, "country_code");
    if (!strcmp(region, name)) region = "";
    double latitude, longitude;
    if (!*name ||
        !read_number(cJSON_GetObjectItemCaseSensitive(entry, "latitude"), -90, 90, &latitude) ||
        !read_number(cJSON_GetObjectItemCaseSensitive(entry, "longitude"), -180, 180, &longitude)) return false;

    snprintf(place->name, sizeof(place->name), "%s", name);
    snprintf(place->region, sizeof(place->region), "%s%s%s", region, *region && *country ? ", " : "", country);
    place->latitude_e5 = (int32_t)lround(latitude * 100000);
    place->longitude_e5 = (int32_t)lround(longitude * 100000);
    return true;
}

static bool parse_search(const cJSON *json, weather_place_t places[WEATHER_MAX_PLACES], size_t *count)
{
    *count = 0;
    if (!cJSON_IsObject(json) || cJSON_IsTrue(cJSON_GetObjectItemCaseSensitive(json, "error"))) return false;
    const cJSON *results = cJSON_GetObjectItemCaseSensitive(json, "results");
    if (!results) return true;
    if (!cJSON_IsArray(results)) return false;
    const cJSON *item;
    cJSON_ArrayForEach(item, results) {
        if (parse_place(item, &places[*count]) && ++*count == WEATHER_MAX_PLACES) break;
    }
    return *count > 0 || cJSON_GetArraySize(results) == 0;
}

bool tab5_weather_search(const char *query, weather_place_t places[WEATHER_MAX_PLACES], size_t *count)
{
    if (strlen(query) >= WEATHER_QUERY_SIZE) return false;
    char encoded[WEATHER_QUERY_SIZE * 3];
    char url[sizeof(encoded) + 128];
    encode_query(query, encoded);
    snprintf(url, sizeof(url), GEOCODING_URL "&count=%d&name=%s", WEATHER_MAX_PLACES, encoded);
    cJSON *json = tab5_http_get_json(url, WEATHER_RESPONSE_CAPACITY, WEATHER_TIMEOUT_MS);
    bool success = parse_search(json, places, count);
    cJSON_Delete(json);
    return success;
}

static bool read_temperature(const cJSON *item, int *value)
{
    double number;
    if (!read_number(item, -120, 80, &number)) return false;
    *value = (int)lround(number);
    return true;
}

static bool read_code(const cJSON *item, int *value)
{
    double number;
    if (!read_number(item, 0, 999, &number) || number != (int)number) return false;
    *value = (int)number;
    return true;
}

static bool read_date(const char *date)
{
    if (!date || strlen(date) < 10 || date[4] != '-' || date[7] != '-') return false;
    for (size_t i = 0; i < 10; i++) {
        if (i != 4 && i != 7 && !isdigit((unsigned char)date[i])) return false;
    }
    return true;
}

static bool parse_forecast(const cJSON *json, weather_forecast_t *forecast)
{
    const cJSON *current = cJSON_GetObjectItemCaseSensitive(json, "current");
    const cJSON *daily = cJSON_GetObjectItemCaseSensitive(json, "daily");
    const char *local_time = read_string(current, "time");
    if (!read_date(local_time) || strlen(local_time) != 16 || local_time[10] != 'T' ||
        !read_temperature(cJSON_GetObjectItemCaseSensitive(current, "temperature_2m"), &forecast->temperature) ||
        !read_code(cJSON_GetObjectItemCaseSensitive(current, "weather_code"), &forecast->code)) return false;
    memcpy(forecast->local_time, local_time, sizeof(forecast->local_time));

    const cJSON *dates = cJSON_GetObjectItemCaseSensitive(daily, "time");
    const cJSON *codes = cJSON_GetObjectItemCaseSensitive(daily, "weather_code");
    const cJSON *highs = cJSON_GetObjectItemCaseSensitive(daily, "temperature_2m_max");
    const cJSON *lows = cJSON_GetObjectItemCaseSensitive(daily, "temperature_2m_min");
    if (!cJSON_IsArray(dates) || !cJSON_IsArray(codes) || !cJSON_IsArray(highs) || !cJSON_IsArray(lows)) return false;
    for (int i = 0; i < WEATHER_DAYS; i++) {
        weather_day_t *day = &forecast->days[i];
        const char *date = cJSON_GetStringValue(cJSON_GetArrayItem(dates, i));
        if (!read_date(date) || strlen(date) != 10 ||
            !read_temperature(cJSON_GetArrayItem(highs, i), &day->high) ||
            !read_temperature(cJSON_GetArrayItem(lows, i), &day->low) ||
            !read_code(cJSON_GetArrayItem(codes, i), &day->code)) return false;
        memcpy(day->date, date, sizeof(day->date));
    }
    return true;
}

bool tab5_weather_forecast(const weather_place_t *place, weather_forecast_t *forecast)
{
    char url[384];
    snprintf(url, sizeof(url), FORECAST_URL "?latitude=%.5f&longitude=%.5f&timezone=auto"
             "&forecast_days=%d&current=temperature_2m,weather_code"
             "&daily=weather_code,temperature_2m_max,temperature_2m_min",
             place->latitude_e5 / 100000.0, place->longitude_e5 / 100000.0, WEATHER_DAYS);
    cJSON *json = tab5_http_get_json(url, WEATHER_RESPONSE_CAPACITY, WEATHER_TIMEOUT_MS);
    bool success = parse_forecast(json, forecast);
    cJSON_Delete(json);
    return success;
}

const char *tab5_weather_condition_tag(int code)
{
    switch (code) {
        case 0: return "weather_clear";
        case 1: return "weather_mostly_clear";
        case 2: return "weather_partly_cloudy";
        case 3: return "weather_overcast";
        case 45: case 48: return "weather_fog";
        case 51: case 53: case 55: return "weather_drizzle";
        case 56: case 57: return "weather_freezing_drizzle";
        case 61: case 63: case 65: return "weather_rain";
        case 66: case 67: return "weather_freezing_rain";
        case 71: case 73: case 75: case 77: return "weather_snow";
        case 80: case 81: case 82: return "weather_rain_showers";
        case 85: case 86: return "weather_snow_showers";
        case 95: case 97: return "weather_thunderstorms";
        case 96: case 99: return "weather_hail";
        default: return "weather_unavailable";
    }
}
