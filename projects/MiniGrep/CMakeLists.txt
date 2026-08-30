add_executable(MiniGrep
    main.cpp
)

target_link_libraries(MiniGrep
    PRIVATE
        AshUtil
)