add_library(mathx STATIC estrin.cpp horner.cpp)

target_include_directories(mathx PUBLIC ${PROJECT_SOURCE_DIR}/include)
target_compile_features(mathx PUBLIC cxx_std_20)
target_link_libraries(mathx PUBLIC mathx_warnings)
target_compile_definitions(
    mathx
    PUBLIC "$<$<CONFIG:Debug>:MATHX_DEBUG_BUILD=1>")
