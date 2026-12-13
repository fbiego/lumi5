#ifndef TAB5_WEATHER_API_H
#define TAB5_WEATHER_API_H

#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>

enum { WEATHER_QUERY_SIZE = 96, WEATHER_MAX_PLACES = 6, WEATHER_DAYS = 4 };

typedef struct {
    char name[96];
    char region[160];
    int32_t latitude_e5;
    int32_t longitude_e5;
} weather_place_t;

typedef struct {
    char date[11];
    int code;
    int high;
    int low;
} weather_day_t;

typedef struct {
    char local_time[17];
    int temperature;
    int code;
    weather_day_t days[WEATHER_DAYS];
} weather_forecast_t;

bool tab5_weather_search(const char *query, weather_place_t places[WEATHER_MAX_PLACES], size_t *count);
bool tab5_weather_forecast(const weather_place_t *place, weather_forecast_t *forecast);
const char *tab5_weather_condition_tag(int code);

#endif
