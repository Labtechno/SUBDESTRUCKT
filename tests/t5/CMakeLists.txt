# T5. Même banc audio en Release et dans la construction instrumentée sans JUCE.
find_package(Threads REQUIRED)
add_executable(t5_audio Main.cpp Playback.cpp)
target_include_directories(t5_audio PRIVATE "${PROJECT_SOURCE_DIR}/tests")
target_link_libraries(t5_audio PRIVATE subdestruckt_core Threads::Threads)
if(MSVC)
  target_compile_options(t5_audio PRIVATE /fp:strict)
  target_link_options(t5_audio PRIVATE /STACK:8388608)
else()
  target_compile_options(t5_audio PRIVATE -fno-fast-math -ffp-contract=off)
endif()

if(CMAKE_CXX_FLAGS MATCHES "-DSBD_RTSAN" AND CMAKE_CXX_FLAGS MATCHES "-fsanitize=realtime")
  add_custom_target(t5_rtsan ALL
    COMMAND $<TARGET_FILE:t5_audio>
    DEPENDS t5_audio
    VERBATIM)
endif()
