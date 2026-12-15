# Le lanceur inclut ce fichier au niveau du projet de référence uniquement.
# Pilotes R1 inchangés. Le même code de dessin est lié aux objets de 755d9a5.
if(CMAKE_CURRENT_SOURCE_DIR STREQUAL CMAKE_SOURCE_DIR)
  include("${CMAKE_CURRENT_LIST_DIR}/../tensor-integration/drivers.cmake")
  function(t5_pixel_reference)
    add_executable(t5_pixels "${CMAKE_CURRENT_FUNCTION_LIST_DIR}/Main.cpp")
    target_include_directories(t5_pixels PRIVATE "${CMAKE_SOURCE_DIR}" "${SUBDESTRUCKT_JUCE_DIR}/modules")
    target_compile_definitions(t5_pixels PRIVATE T5_UI=1 T5_PAINT_REFERENCE=1
                               JUCE_GLOBAL_MODULE_SETTINGS_INCLUDED=1 ${SUBDESTRUCKT_JUCE_DEFINITIONS})
    target_link_libraries(t5_pixels PRIVATE SUBDESTRUCKT subdestruckt_core sbd_day_fonts)
  endfunction()
  cmake_language(DEFER CALL t5_pixel_reference)
  return()
endif()

# Même banc audio en Release et dans la construction instrumentée sans JUCE.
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
