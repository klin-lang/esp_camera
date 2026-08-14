set(KLIN_C "${CMAKE_SOURCE_DIR}/out/jpeg.c")
set(CAM_C "${CMAKE_SOURCE_DIR}/../../esp_camera/cam_idf.c")

if(NOT EXISTS "${KLIN_C}")
    message(FATAL_ERROR
        "Missing ${KLIN_C}. From examples/jpeg_s3 run: make emit KLIN=...")
endif()

idf_component_register(
    SRCS "app_main.c" "${KLIN_C}" "${CAM_C}"
    INCLUDE_DIRS "." "${CMAKE_SOURCE_DIR}/out" "${CMAKE_SOURCE_DIR}/../../esp_camera"
    REQUIRES freertos esp_driver_ledc
)
