find_package(MPI REQUIRED COMPONENTS CXX)
find_package(Boost CONFIG REQUIRED)

find_path(
    MFEM_INCLUDE_DIR
    NAMES mfem.hpp
    HINTS ENV CONDA_PREFIX
    PATH_SUFFIXES include
    REQUIRED
)

find_library(
    MFEM_LIBRARY
    NAMES mfem
    HINTS ENV CONDA_PREFIX
    PATH_SUFFIXES lib
    REQUIRED
)

add_library(
    trimuse_core
    STATIC
    fem/mesh_data.cpp
    fem/region_mesh_data.cpp
    fem/finite_element_space_data.cpp
    fem/field_data.cpp
    fem/field_view.cpp
    fem/region_field_data.cpp
    fem/fem_system.cpp
    fem/material_coordinate_system.cpp
    solver/solver_system.cpp
    solver/cg_solver.cpp
    output/output_manager.cpp
    output/domain_output.cpp
    output/domain_statistics_output.cpp
    output/interface_statistics_output.cpp
    output/scalar_output.cpp
    
)

file(GLOB_RECURSE PROPERTY_SOURCES CONFIGURE_DEPENDS
    "${CMAKE_CURRENT_SOURCE_DIR}/properties/*.cpp"
)
file(GLOB_RECURSE PHYSICS_COMMON_SOURCES CONFIGURE_DEPENDS
    "${CMAKE_CURRENT_SOURCE_DIR}/physics/common/*.cpp"
)
file(GLOB_RECURSE THERMAL_SOURCES CONFIGURE_DEPENDS
    "${CMAKE_CURRENT_SOURCE_DIR}/physics/thermal/*.cpp"
)

file(GLOB_RECURSE RADIOACTIVITY_SOURCES CONFIGURE_DEPENDS
    "${CMAKE_CURRENT_SOURCE_DIR}/physics/radioactivity/*.cpp"
)

file(GLOB_RECURSE MECHANICS_SOURCES CONFIGURE_DEPENDS
    "${CMAKE_CURRENT_SOURCE_DIR}/physics/mechanics/*.cpp"
)

target_sources(trimuse_core PRIVATE
    common/linear_interpolation.cpp
    common/value_reduction.cpp
    common/scalar_face_reconstruction.cpp
    common/required_state.cpp
    ${PROPERTY_SOURCES}
    ${THERMAL_SOURCES}
    ${RADIOACTIVITY_SOURCES}
    ${MECHANICS_SOURCES}
    ${PHYSICS_COMMON_SOURCES}
)

target_include_directories(
    trimuse_core
    PUBLIC
    ${CMAKE_CURRENT_SOURCE_DIR}
    ${MFEM_INCLUDE_DIR}
)

target_link_libraries(
    trimuse_core
    PUBLIC
    ${MFEM_LIBRARY}
    MPI::MPI_CXX
    PRIVATE
    Boost::headers
)

# macOS 的 Conda MFEM 使用随包 libc++; 扩展也应链接同一运行库。
get_filename_component(MFEM_LIBRARY_DIRECTORY "${MFEM_LIBRARY}" DIRECTORY)
if(APPLE AND EXISTS "${MFEM_LIBRARY_DIRECTORY}/libc++.dylib")
    target_link_libraries(trimuse_core PUBLIC "${MFEM_LIBRARY_DIRECTORY}/libc++.dylib")
endif()

set_target_properties(
    trimuse_core
    PROPERTIES
    POSITION_INDEPENDENT_CODE ON
)

option(TRIMUSE_BUILD_THERMAL_TESTS "Build thermal assembly/interface regression checks" OFF)
if(TRIMUSE_BUILD_THERMAL_TESTS)
    add_executable(trimuse_thermal_test ../tests/thermal_regression.cpp)
    target_link_libraries(trimuse_thermal_test PRIVATE trimuse_core)
endif()

target_sources(trimuse_core PRIVATE
    fem/geometric_weighted_coefficient.cpp
    common/angular_range.cpp
    common/state_value.cpp
)
