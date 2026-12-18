cmake_minimum_required(VERSION 3.20)
project(cpp_patika CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

if(MSVC)
  # /utf-8: Türkçe karakterli çıktılar bozulmasın. /W4: uyarıları ciddiye al.
  set(PATIKA_UYARI /W4 /permissive- /utf-8)
else()
  set(PATIKA_UYARI -Wall -Wextra -Wpedantic)
endif()

# OpenCV (ucuncu/opencv/build). Yalnız içinde OPENCV dosyası olan ödevler (26–28) bağlanır.
set(PATIKA_OPENCV ${CMAKE_CURRENT_SOURCE_DIR}/ucuncu/opencv/build)
find_package(OpenCV QUIET PATHS ${PATIKA_OPENCV} NO_DEFAULT_PATH)
file(GLOB PATIKA_OPENCV_DLL ${PATIKA_OPENCV}/x64/vc16/bin/*.dll)

# Ortak ayarlar: başlık klasörleri, Eigen, uyarılar, gerekiyorsa OpenCV
function(patika_hedef ad klasor)
  add_executable(${ad} ${klasor}/test.cpp ${klasor}/cozum.cpp)
  target_include_directories(${ad} PRIVATE ${klasor} ${PROJECT_SOURCE_DIR}/ortak)
  # Eigen (yalnız başlık, ucuncu/eigen). SYSTEM: Eigen'in kendi uyarıları seninkilere karışmasın.
  target_include_directories(${ad} SYSTEM PRIVATE ${PROJECT_SOURCE_DIR}/ucuncu/eigen)
  target_compile_options(${ad} PRIVATE ${PATIKA_UYARI})
  # Bütün ödevlerin exe'si aynı yerde: build/Debug/odevXX.exe
  set_target_properties(${ad} PROPERTIES RUNTIME_OUTPUT_DIRECTORY ${CMAKE_BINARY_DIR}/$<CONFIG>)
  if(EXISTS ${klasor}/OPENCV)
    target_include_directories(${ad} SYSTEM PRIVATE ${OpenCV_INCLUDE_DIRS})
    target_link_libraries(${ad} PRIVATE ${OpenCV_LIBS})
    if(PATIKA_OPENCV_DLL)  # çalışırken DLL'leri bulabilsin
      add_custom_command(TARGET ${ad} POST_BUILD
        COMMAND ${CMAKE_COMMAND} -E copy_if_different ${PATIKA_OPENCV_DLL} $<TARGET_FILE_DIR:${ad}>)
    endif()
  endif()
endfunction()

# Her odevler/odevXX klasörü ayrı bir program: test.cpp + cozum.cpp
file(GLOB GUN_KLASORLERI LIST_DIRECTORIES true ${CMAKE_CURRENT_SOURCE_DIR}/odevler/odev*)
set(PATIKA_ASAN_KLASORLERI "")
foreach(klasor ${GUN_KLASORLERI})
  if(IS_DIRECTORY ${klasor} AND EXISTS ${klasor}/test.cpp)
    get_filename_component(ad ${klasor} NAME)
    if(EXISTS ${klasor}/OPENCV AND NOT OpenCV_FOUND)
      message(STATUS "${ad} atlandı: OpenCV bulunamadı (ucuncu/opencv/build)")
    elseif(EXISTS ${klasor}/ASAN)
      list(APPEND PATIKA_ASAN_KLASORLERI ${klasor})  # ortak/asan'da ayrı ayarlarla derlenir
    else()
      patika_hedef(${ad} ${klasor})
    endif()
  endif()
endforeach()

# AddressSanitizer'lı ödevler (29). Ayrı klasör: Debug'daki /RTC1 ASan ile birlikte kullanılamıyor,
# onu yalnız bu hedeflerden kaldırmak için.
if(PATIKA_ASAN_KLASORLERI)
  add_subdirectory(ortak/asan)
endif()
