cmake_minimum_required(VERSION 3.16)

include($ENV{IDF_PATH}/tools/cmake/project.cmake)

# The LVGL Pro export has its own CMake build. Register its sources via lumia_firmware.
idf_build_set_property(EXTRA_COMPONENT_EXCLUDE_DIRS "${CMAKE_CURRENT_SOURCE_DIR}/components/lumia" APPEND)
project(lumi5)

# Include ESP-IDF's merged flash image in the normal build.
add_dependencies(merge-bin app partition_table_bin)
add_custom_target(firmware-images ALL DEPENDS merge-bin)
