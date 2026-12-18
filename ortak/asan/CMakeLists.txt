# AddressSanitizer ile derlenen ödevler. Bu klasörde /RTC1 kapalı (ASan ile uyumsuz); diğer ödevler etkilenmez.
string(REPLACE "/RTC1" "" CMAKE_CXX_FLAGS_DEBUG "${CMAKE_CXX_FLAGS_DEBUG}")

foreach(klasor ${PATIKA_ASAN_KLASORLERI})
  get_filename_component(ad ${klasor} NAME)
  patika_hedef(${ad} ${klasor})
  if(MSVC)
    target_compile_options(${ad} PRIVATE /fsanitize=address)
    target_link_options(${ad} PRIVATE /INCREMENTAL:NO)
    # ASan çalışma zamanı DLL'i derleyicinin yanında; exe'nin yanına kopyala ki konsoldan da çalışsın
    get_filename_component(msvc_bin "${CMAKE_CXX_COMPILER}" DIRECTORY)
    file(GLOB asan_dll "${msvc_bin}/clang_rt.asan*_dynamic-x86_64.dll")
    if(asan_dll)
      add_custom_command(TARGET ${ad} POST_BUILD
        COMMAND ${CMAKE_COMMAND} -E copy_if_different ${asan_dll} $<TARGET_FILE_DIR:${ad}>)
    endif()
  else()
    target_compile_options(${ad} PRIVATE -fsanitize=address -fno-omit-frame-pointer)
    target_link_options(${ad} PRIVATE -fsanitize=address)
  endif()
endforeach()
