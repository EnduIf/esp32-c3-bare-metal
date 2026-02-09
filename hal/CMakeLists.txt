include(FetchContent)

# Set the target
set(target "esp32c3")
string(TOUPPER ${target} target_uppercase)

# 1. Try to find local ESP-IDF to avoid 500MB download
if(NOT DEFINED esp_idf_srcdir)
    if(EXISTS "$ENV{IDF_PATH}")
        set(esp_idf_srcdir "$ENV{IDF_PATH}")
        message(STATUS "Using local ESP-IDF from environment: ${esp_idf_srcdir}")
    elseif(EXISTS "F:/Espressif/frameworks/esp-idf-v5.4")
        set(esp_idf_srcdir "F:/Espressif/frameworks/esp-idf-v5.4")
        message(STATUS "Using local ESP-IDF from default path: ${esp_idf_srcdir}")
    else()
        # 2. Fallback to Download if no local path found
        message(STATUS "No local ESP-IDF found. Downloading ESP-IDF v5.4...")
        FetchContent_Declare(
            esp-idf
            GIT_REPOSITORY https://github.com/espressif/esp-idf.git
            GIT_TAG v5.4
            GIT_SHALLOW TRUE
            GIT_PROGRESS TRUE
        )
        FetchContent_MakeAvailable(esp-idf)
        FetchContent_GetProperties(esp-idf SOURCE_DIR esp_idf_srcdir)
    endif()
endif()

# Generate sdkconfig.h from template
set(config_dir ${CMAKE_CURRENT_BINARY_DIR}/config)
file(MAKE_DIRECTORY ${config_dir})
configure_file(${CMAKE_CURRENT_LIST_DIR}/sdkconfig.h.in ${config_dir}/sdkconfig.h)

# Create HAL static library
add_library(hal STATIC)

# Include directories
target_include_directories(hal PUBLIC
    ${esp_idf_srcdir}/components/soc/include
    ${esp_idf_srcdir}/components/soc/${target}/include
    ${esp_idf_srcdir}/components/soc/${target}/register
    ${esp_idf_srcdir}/components/hal/include
    ${esp_idf_srcdir}/components/hal/${target}/include
    ${esp_idf_srcdir}/components/hal/platform_port/include
    ${esp_idf_srcdir}/components/esp_common/include
    ${esp_idf_srcdir}/components/esp_rom/include
    ${esp_idf_srcdir}/components/esp_rom/${target}/include
    ${esp_idf_srcdir}/components/esp_rom/${target}/include/${target}
    ${config_dir}
)

# HAL source files
target_sources(hal PRIVATE
    ${esp_idf_srcdir}/components/soc/${target}/gpio_periph.c
    ${esp_idf_srcdir}/components/hal/gpio_hal.c
    ${esp_idf_srcdir}/components/hal/usb_serial_jtag_hal.c
    ${esp_idf_srcdir}/components/hal/wdt_hal_iram.c
    ${esp_idf_srcdir}/components/hal/timer_hal.c
)

# Suppress warnings from HAL code
target_compile_options(hal PUBLIC -Wno-unused-parameter)

# Add peripheral linker script
target_link_options(hal PUBLIC
    -T ${esp_idf_srcdir}/components/soc/${target}/ld/${target}.peripherals.ld
)
