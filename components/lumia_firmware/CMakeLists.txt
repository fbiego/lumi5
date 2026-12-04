get_filename_component(lumia_dir "${CMAKE_CURRENT_LIST_DIR}/../lumia" ABSOLUTE)
include("${lumia_dir}/file_list_gen.cmake")
include("${lumia_dir}/user_config.cmake")

set(wallpaper_sources ${LV_EDITOR_PROJECT_SOURCES})
list(FILTER wallpaper_sources INCLUDE REGEX "/images/img_[^/]+_(portrait|landscape|preview)_data\\.c$")
foreach(source IN LISTS wallpaper_sources)
    get_filename_component(asset "${source}" NAME)
    list(REMOVE_ITEM LV_EDITOR_PROJECT_SOURCES "${source}")
    list(APPEND LV_EDITOR_PROJECT_SOURCES "${CMAKE_CURRENT_BINARY_DIR}/${asset}")
endforeach()

idf_component_register(SRCS ${LV_EDITOR_PROJECT_SOURCES}
                       INCLUDE_DIRS "${lumia_dir}"
                       REQUIRES lvgl__lvgl)

# Optimize LVGL's software rendering without changing the rest of the firmware's build mode.
idf_component_get_property(lvgl_lib lvgl__lvgl COMPONENT_LIB)
target_compile_options(${lvgl_lib} PRIVATE "$<$<COMPILE_LANGUAGE:C,CXX>:-O2>")

idf_build_get_property(python PYTHON)
set(wallpaper_converter "${CMAKE_CURRENT_LIST_DIR}/compress_wallpaper.py")
foreach(source IN LISTS wallpaper_sources)
    get_filename_component(asset "${source}" NAME)
    set(output "${CMAKE_CURRENT_BINARY_DIR}/${asset}")
    add_custom_command(OUTPUT "${output}"
                       COMMAND "${python}" "${wallpaper_converter}" "${source}" "${output}"
                       DEPENDS "${wallpaper_converter}" "${source}"
                       VERBATIM)
endforeach()

target_compile_definitions(${COMPONENT_LIB} PUBLIC LV_LVGL_H_INCLUDE_SIMPLE=1)
