add_executable(ash_example
    main.cpp
)

target_link_libraries(ash_example
    PRIVATE
        AshUtil
)