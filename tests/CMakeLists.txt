include(FetchContent)

FetchContent_Declare(
    unity
    GIT_REPOSITORY https://github.com/ThrowTheSwitch/Unity.git
    GIT_TAG        v2.6.0
)
FetchContent_MakeAvailable(unity)

# Un eseguibile di test per file
set(TEST_SOURCES
    test_rng.c
    test_tdist.c
    test_source_gaussian.c
    test_detector_cusum.c
    test_detector_ewma.c
    test_correction.c
    test_engine.c
    test_metrics.c
)

foreach(test_src ${TEST_SOURCES})
    get_filename_component(test_name ${test_src} NAME_WE)
    add_executable(${test_name} ${test_src})
    target_link_libraries(${test_name} PRIVATE statground unity)
    add_test(NAME ${test_name} COMMAND ${test_name})
endforeach()