add_executable(unique_ptr_app)

target_sources(unique_ptr_app PRIVATE src/main.cpp)
target_link_libraries(unique_ptr_app PRIVATE unique_ptr_lib)

target_compile_features(unique_ptr_app PRIVATE cxx_std_23)
set_target_properties(unique_ptr_app PROPERTIES CXX_EXTENSIONS OFF)
