# =============================================================================
# user_config.cmake - Add your custom source files here
# =============================================================================
#
# This file is included by the generated CMakeLists.txt and allows you to
# add extra source files to the project without modifying generated files
# (which may be overwritten).
#
# To add your own sources, append them to LV_EDITOR_PROJECT_SOURCES:
#
#   list(APPEND LV_EDITOR_PROJECT_SOURCES
#       ${CMAKE_CURRENT_LIST_DIR}/src/my_widget.c
#       ${CMAKE_CURRENT_LIST_DIR}/src/my_screen.c
#   )
#
# Tip:
#   - Use ${CMAKE_CURRENT_LIST_DIR} to get paths relative to this file
#
# =============================================================================

list(APPEND LV_EDITOR_PROJECT_SOURCES
    "${CMAKE_CURRENT_LIST_DIR}/custom/app_keypad/app_keypad.c"
    "${CMAKE_CURRENT_LIST_DIR}/custom/app_screens/app_screens.c"
    "${CMAKE_CURRENT_LIST_DIR}/custom/falling_keys/falling_keys.c"
    "${CMAKE_CURRENT_LIST_DIR}/custom/game_theme/game_theme.c"
    "${CMAKE_CURRENT_LIST_DIR}/custom/puzzle_games/puzzle_games.c"
    "${CMAKE_CURRENT_LIST_DIR}/custom/puzzle_games/memory_cards.c"
    "${CMAKE_CURRENT_LIST_DIR}/custom/puzzle_games/circuit_paths.c"
    "${CMAKE_CURRENT_LIST_DIR}/custom/home_screen/home_screen.c"
    "${CMAKE_CURRENT_LIST_DIR}/custom/keyboard/keyboard.c"
    "${CMAKE_CURRENT_LIST_DIR}/custom/lockscreen/lockscreen.c"
    "${CMAKE_CURRENT_LIST_DIR}/custom/messages_screen/messages_screen.c"
    "${CMAKE_CURRENT_LIST_DIR}/custom/m5burner/m5burner.c"
    "${CMAKE_CURRENT_LIST_DIR}/custom/navigation_gesture/navigation_gesture.c"
    "${CMAKE_CURRENT_LIST_DIR}/custom/notifications/notifications.c"
    "${CMAKE_CURRENT_LIST_DIR}/custom/settings_screen/settings_screen.c"
    "${CMAKE_CURRENT_LIST_DIR}/custom/status_overlay/status_overlay.c"
    "${CMAKE_CURRENT_LIST_DIR}/custom/subjects/subjects.c"
    "${CMAKE_CURRENT_LIST_DIR}/custom/wallpaper/wallpaper.c"
)

# The Editor links a prebuilt LVGL library. Supply its missing fonts from the
# same LVGL source used by the Tab5 build.
if(DEFINED LVED_LVGL_VERSION)
    foreach(font_size IN ITEMS 24 36)
        set(font_source
            "${CMAKE_CURRENT_LIST_DIR}/../../managed_components/lvgl__lvgl/src/font/lv_font_montserrat_${font_size}.c")
        if(NOT EXISTS "${font_source}")
            continue()
        endif()

        set(font_preview "${CMAKE_CURRENT_LIST_DIR}/custom/fonts/montserrat_${font_size}_preview.c")
        list(APPEND LV_EDITOR_PROJECT_SOURCES "${font_preview}")
        set_property(SOURCE "${font_preview}" APPEND PROPERTY
            INCLUDE_DIRECTORIES "${LIBS_INCLUDE_DIR}/lvgl")
        set_property(SOURCE "${font_preview}" APPEND PROPERTY
            COMPILE_DEFINITIONS "LUMIA_MONTSERRAT_SOURCE=\"${font_source}\"")

        if(font_size EQUAL 36)
            set_property(SOURCE "${CMAKE_CURRENT_LIST_DIR}/custom/keyboard/keyboard.c" APPEND PROPERTY
                COMPILE_DEFINITIONS LUMIA_PREVIEW_MONTSERRAT_36)
        endif()
    endforeach()
endif()

# LVGL Pro escapes keypad row separators twice when exporting C arrays.
set_property(SOURCE
    "${CMAKE_CURRENT_LIST_DIR}/components/generic/app_keypad/app_keypad_gen.c"
    "${CMAKE_CURRENT_LIST_DIR}/screens/apps/screen_calculator/screen_calculator_gen.c"
    "${CMAKE_CURRENT_LIST_DIR}/screens/apps/screen_phone/screen_phone_gen.c"
    APPEND PROPERTY COMPILE_DEFINITIONS
    lv_buttonmatrix_set_map=lumia_buttonmatrix_set_map
)
