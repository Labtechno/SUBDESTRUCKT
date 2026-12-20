# Private, out-of-tree probes. Never install or copy a bundle into a plug-in folder.
if(FO_REFERENCE)
  include("${CMAKE_SOURCE_DIR}/tests/trajets/drivers.cmake")
endif()
function(formant_probes)
  set(here "${CMAKE_CURRENT_FUNCTION_LIST_DIR}")
  foreach(name IN ITEMS Registre Rendus)
    set(t "fo_${name}")
    add_executable(${t} "${here}/${name}.cpp")
    target_include_directories(${t} PRIVATE "${CMAKE_SOURCE_DIR}" "${CMAKE_SOURCE_DIR}/tests"
      "${SUBDESTRUCKT_JUCE_DIR}/modules")
    target_link_libraries(${t} PRIVATE SUBDESTRUCKT subdestruckt_core sbd_day_fonts)
    target_compile_definitions(${t} PRIVATE JUCE_GLOBAL_MODULE_SETTINGS_INCLUDED=1
      ${SUBDESTRUCKT_JUCE_DEFINITIONS} FO_REFERENCE=$<BOOL:${FO_REFERENCE}>)
  endforeach()
  add_executable(fo_host "${here}/Registre.cpp")
  target_link_libraries(fo_host PRIVATE subdestruckt_core juce::juce_audio_processors_headless
    juce::juce_recommended_config_flags)
  target_compile_definitions(fo_host PRIVATE FO_HOST=1 FO_REFERENCE=$<BOOL:${FO_REFERENCE}>
    JUCE_PLUGINHOST_VST3=1 JUCE_WEB_BROWSER=0 JUCE_USE_CURL=0)
endfunction()
cmake_language(DEFER CALL formant_probes)
