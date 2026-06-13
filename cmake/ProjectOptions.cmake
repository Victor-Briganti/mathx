include_guard(GLOBAL)

function(mathx_configure_global_options)
    add_library(mathx_warnings INTERFACE)

    if(NOT MATHX_ENABLE_WARNINGS)
        return()
    endif()

    if(CMAKE_CXX_COMPILER_ID MATCHES "Clang|GNU")
        target_compile_options(
            mathx_warnings
            INTERFACE
                -Wall
                -Wextra
                -Wpedantic
                -Wconversion
                -Wsign-conversion
                -Wshadow
                -Wundef
                -Wnon-virtual-dtor
                -Wold-style-cast
                -Woverloaded-virtual
                -Wnull-dereference
                -Wdouble-promotion
                -Wformat=2)
    elseif(MSVC)
        target_compile_options(mathx_warnings INTERFACE /W4 /permissive-)
    endif()
endfunction()
