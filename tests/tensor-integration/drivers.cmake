# Chargé explicitement par ARCH-G4 dans les trois arbres. Aucun changement de la
# référence : chaque pilote est lié aux objets de production de son propre arbre.
function(sbd_add_comparison_drivers)
  add_executable(t2_reference "${CMAKE_CURRENT_FUNCTION_LIST_DIR}/reference.cpp")
  target_link_libraries(t2_reference PRIVATE subdestruckt_core)
  add_executable(t2_cpu "${CMAKE_CURRENT_FUNCTION_LIST_DIR}/cpu.cpp")
  target_link_libraries(t2_cpu PRIVATE subdestruckt_core)

  add_executable(t2_render "${CMAKE_CURRENT_FUNCTION_LIST_DIR}/render.cpp")
  target_link_libraries(t2_render PRIVATE SUBDESTRUCKT subdestruckt_core)
  target_include_directories(t2_render PRIVATE "${CMAKE_SOURCE_DIR}" "${SUBDESTRUCKT_JUCE_DIR}/modules")
  target_compile_definitions(t2_render PRIVATE JUCE_GLOBAL_MODULE_SETTINGS_INCLUDED=1
                             ${SUBDESTRUCKT_JUCE_DEFINITIONS})
  if(T2_CANDIDATE)
    target_compile_definitions(t2_reference PRIVATE T3_CANDIDATE=1)
    target_compile_definitions(t2_cpu PRIVATE T2_CANDIDATE=1)
    target_include_directories(t2_cpu PRIVATE "${CMAKE_SOURCE_DIR}/tests")
    # La mesure des prises T3 ne doit rien ajouter au chemin chronométré de T2.
    add_executable(t3_cpu "${CMAKE_CURRENT_FUNCTION_LIST_DIR}/cpu.cpp")
    target_link_libraries(t3_cpu PRIVATE subdestruckt_core)
    target_include_directories(t3_cpu PRIVATE "${CMAKE_SOURCE_DIR}/tests")
    target_compile_definitions(t3_cpu PRIVATE T2_CANDIDATE=1 T3_CANDIDATE=1)
    target_compile_definitions(t2_render PRIVATE T2_CANDIDATE=1)
    # Même test et mêmes assertions que T1, mais seule la bibliothèque du produit fournit Sequencer.
    add_executable(t2_beta05 "${CMAKE_BINARY_DIR}/tests/tensor/tools/test_beta05.cpp")
    target_link_libraries(t2_beta05 PRIVATE subdestruckt_core tensor_test_options)
  endif()
endfunction()
cmake_language(DEFER CALL sbd_add_comparison_drivers)
