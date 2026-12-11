cmake_minimum_required(VERSION 3.16)

include($ENV{IDF_PATH}/tools/cmake/project.cmake)

# The LVGL Pro export has its own CMake build. Register its sources via lumia_firmware.
idf_build_set_property(EXTRA_COMPONENT_EXCLUDE_DIRS "${CMAKE_CURRENT_SOURCE_DIR}/components/lumia" APPEND)
set(TAB5_RECOVERY_DIR "${CMAKE_CURRENT_SOURCE_DIR}/../tab5-recovery"
    CACHE PATH "Path to the Tab5 recovery project")
set(TAB5_RECOVERY_IMAGE "${CMAKE_CURRENT_SOURCE_DIR}/firmware/recovery.bin")
list(APPEND EXTRA_COMPONENT_DIRS "${TAB5_RECOVERY_DIR}/components/tab5_recovery_client")

include(release.cmake)
set(PROJECT_VER "${LUMI5_VERSION}+${LUMI5_BUILD}")
set(LUMI5_UPDATE_URL "https://raw.githubusercontent.com/fbiego/lumi5/main/firmware/metadata.json"
    CACHE STRING "Public HTTPS URL of the Lumi5 release metadata")
string(REGEX REPLACE "[^/]+$" "recovery_metadata.json" recovery_update_url "${LUMI5_UPDATE_URL}")
string(REGEX REPLACE "[^/]+$" "c6_metadata.json" c6_update_url "${LUMI5_UPDATE_URL}")

project(lumi5)

idf_build_get_property(build_dir BUILD_DIR)
idf_build_get_property(idf_python PYTHON)
idf_component_get_property(main_lib main COMPONENT_LIB)
target_compile_definitions(${main_lib} PRIVATE
    LUMI5_VERSION="${LUMI5_VERSION}"
    LUMI5_BUILD=${LUMI5_BUILD}
    LUMI5_UPDATE_URL="${LUMI5_UPDATE_URL}"
    TAB5_RECOVERY_UPDATE_URL="${recovery_update_url}"
    TAB5_C6_UPDATE_URL="${c6_update_url}")

# ESP-IDF registers the primary image against the default boot partition.
# Move its flash records to the Lumi5 OTA slot before adding the recovery image.
partition_table_get_partition_info(lumi5_offset "--partition-name lumi5" "offset")
partition_table_get_partition_info(default_app_offset "--partition-boot-default" "offset")
foreach(flash_target IN ITEMS app-flash flash)
    foreach(flash_property IN ITEMS FLASH_FILE FLASH_ENTRY IMAGES)
        get_target_property(flash_records ${flash_target} ${flash_property})
        string(REPLACE "${default_app_offset}" "${lumi5_offset}" flash_records "${flash_records}")
        set_property(TARGET ${flash_target} PROPERTY ${flash_property} "${flash_records}")
    endforeach()
endforeach()

set(recovery_bin "${build_dir}/tab5_recovery.bin")
add_custom_command(OUTPUT "${recovery_bin}"
    COMMAND ${CMAKE_COMMAND} -E copy_if_different "${TAB5_RECOVERY_IMAGE}" "${recovery_bin}"
    DEPENDS "${TAB5_RECOVERY_IMAGE}"
    COMMENT "Staging the Tab5 recovery image"
    VERBATIM)
partition_table_add_check_size_target(check_recovery_size
    DEPENDS "${recovery_bin}"
    BINARY_PATH "${recovery_bin}"
    PARTITION_TYPE app
    PARTITION_SUBTYPE factory)
partition_table_add_check_size_target(check_lumi5_size
    DEPENDS gen_project_binary
    BINARY_PATH "${build_dir}/lumi5.bin"
    PARTITION_TYPE app
    PARTITION_SUBTYPE ota_0)
add_dependencies(app check_lumi5_size)

esptool_py_flash_to_partition(flash recovery "${recovery_bin}")
add_dependencies(flash check_recovery_size)

# Include ESP-IDF's merged flash image in the normal build.
add_dependencies(merge-bin app partition_table_bin blank_ota_data check_recovery_size)
add_custom_target(firmware-images ALL
    COMMAND "${idf_python}" "${CMAKE_CURRENT_SOURCE_DIR}/tools/export_firmware.py"
        "${build_dir}/lumi5.bin" "${CMAKE_CURRENT_SOURCE_DIR}/firmware"
        "${LUMI5_VERSION}" "${LUMI5_BUILD}" "${LUMI5_RELEASE_NOTES}"
    DEPENDS merge-bin
    COMMENT "Exporting the Lumi5 OTA image and release metadata"
    VERBATIM)
