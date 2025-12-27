if (NOT TARGET pico-max1704x)

    add_library(pico-max1704x
        ${CMAKE_CURRENT_LIST_DIR}/src/max1704x.c
    )

    target_include_directories(pico-max1704x PUBLIC
        ${CMAKE_CURRENT_LIST_DIR}/include
    )

    target_link_libraries(pico-max1704x
        hardware_i2c
    )

endif()