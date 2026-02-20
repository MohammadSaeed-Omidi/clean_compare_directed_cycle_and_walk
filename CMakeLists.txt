cmake_minimum_required(VERSION 3.10.0)
project(directed_cycle_and_walk_smooth_anylsis VERSION 0.1.0 LANGUAGES C)

# Find the igraph library
find_library(IGRAPH_LIBRARY igraph REQUIRED)

add_executable(
    directed_cycle_and_walk_smooth_anylsis
    main.c
    config.h
    create_instance.c 
    create_instance.h
    shortest_path.c
    shortest_path.h
    solve_instance.c
    solve_instance.h
)

# Link against igraph and math libraries
target_link_libraries(directed_cycle_and_walk_smooth_anylsis ${IGRAPH_LIBRARY} m)

# Add include directories
target_include_directories(directed_cycle_and_walk_smooth_anylsis PRIVATE /usr/local/include)
