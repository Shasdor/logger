file(GLOB  LOGGER_SOURCES "${CMAKE_CURRENT_SOURCE_DIR}/*.cpp")

add_library(logger
    ${LOGGER_SOURCES}
)

target_include_directories(logger PUBLIC
    ${PROJECT_SOURCE_DIR}
)
