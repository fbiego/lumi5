idf_component_register(SRCS "main.c" "camera_preview.c" "tab5_charging.c" "tab5_battery.c"
                            "settings_store.c" "tab5_clock.c" "tab5_screen_power.c" "tab5_sounds.c")

target_link_options(${COMPONENT_LIB} INTERFACE "LINKER:--wrap=esp_io_expander_new_i2c_pi4ioe5v6408")
