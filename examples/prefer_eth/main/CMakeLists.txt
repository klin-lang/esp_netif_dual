set(KLIN_C "${CMAKE_SOURCE_DIR}/out/prefer.c")
set(DUAL_C "${CMAKE_SOURCE_DIR}/../../esp_netif_dual/dual_idf.c")

if(NOT EXISTS "${KLIN_C}")
    message(FATAL_ERROR "Missing ${KLIN_C}. Run: make emit KLIN=...")
endif()

idf_component_register(
    SRCS "app_main.c" "${KLIN_C}" "${DUAL_C}"
    INCLUDE_DIRS "." "${CMAKE_SOURCE_DIR}/out" "${CMAKE_SOURCE_DIR}/../../esp_netif_dual"
    REQUIRES esp_netif
)
