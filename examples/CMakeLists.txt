add_executable(ctti-example main.cpp)
target_link_libraries(ctti-example PRIVATE ctti)

add_executable(ctti-advanced-features advanced_features.cpp)
target_link_libraries(ctti-advanced-features PRIVATE ctti)
