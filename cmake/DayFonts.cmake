# Les fontes de CYBERNETIC DAY sont embarquées dans les cibles qui construisent l'éditeur.
set(SBD_DAY_FONTS "${CMAKE_CURRENT_LIST_DIR}/../docs/DA-CYBERNETIC-DAY/fonts")
juce_add_binary_data(sbd_day_fonts HEADER_NAME DayFontsData.h NAMESPACE SbdDayFonts
  SOURCES "${SBD_DAY_FONTS}/Inter-SemiBold.ttf" "${SBD_DAY_FONTS}/Inter-Bold.ttf" "${SBD_DAY_FONTS}/Exo2-wght.ttf"
          "${CMAKE_CURRENT_LIST_DIR}/../ui/day/assets/CeramicMachined.png")
set_target_properties(sbd_day_fonts PROPERTIES POSITION_INDEPENDENT_CODE ON)
