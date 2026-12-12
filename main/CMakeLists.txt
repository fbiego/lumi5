idf_component_register(
    SRCS
        "main.c"
        "apps/tab5_city_clocks.c"
        "apps/tab5_espverse.c"
        "apps/tab5_radio_ui.c"
        "apps/tab5_weather.c"
        "apps/tab5_weather_api.c"
        "media/camera_preview.c"
        "media/tab5_radio.c"
        "media/tab5_sounds.c"
        "power/tab5_battery.c"
        "power/tab5_charging.c"
        "power/tab5_screen_power.c"
        "system/settings_store.c"
        "system/tab5_auto_rotate.c"
        "system/tab5_c6_update.c"
        "system/tab5_clock.c"
        "system/tab5_recovery_update.c"
        "system/tab5_screen_lock.c"
        "system/tab5_system_actions.c"
        "system/tab5_update.c"
        "wifi/tab5_wifi.c"
        "wifi/tab5_http_json.c"
        "wifi/tab5_nearby_chat.c"
        "wifi/tab5_wifi_ui.c"
    PRIV_INCLUDE_DIRS "." "../radio"
)

target_link_options(${COMPONENT_LIB} INTERFACE
    "LINKER:--wrap=esp_io_expander_new_i2c_pi4ioe5v6408"
    "LINKER:--wrap=i2s_new_channel"
    "LINKER:--wrap=esp_hosted_init")
