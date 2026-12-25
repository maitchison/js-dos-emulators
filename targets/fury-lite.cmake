# fury: "DOSBox-X lite" (-DFURY_LITE=ON), the web build without the parts our games
# never use. Included by dosbox-x-sdl2.cmake after its source lists. Sources are
# removed here; what the rest still calls is stubbed in native/jsdos/lite/, and the
# few header switches test FURY_LITE. See fury/BUILD.md.
option(FURY_LITE "Leave out the emulator parts the fury web games never use" OFF)

if (FURY_LITE)
    set(LITE_DIR "${NATIVE_DIR}/jsdos/lite")
    set(LITE_DROP
            # CPU cores: core=auto, dynamic and normal never reach these. core_full stays:
            # paging.cpp runs it inside page faults
            cpu/core_normal_286 cpu/core_normal_8086 cpu/core_prefetch cpu/core_prefetch_286
            cpu/core_prefetch_8086 cpu/core_simple
            # 3dfx: glide and voodoo, with gl4es behind them
            hardware/glide hardware/voodoo_opengl hardware/voodoo_vogl hardware/voodoo
            hardware/voodoo_interface hardware/voodoo_emu

            # menu, configuration window, key mapper, save states, screenshots and video capture
            gui/menu gui/menu_callback gui/sdl_gui gui/sdl_mapper gui/zipfile gui/zipcrc libs/gui_tk/gui_tk
            misc/savestates output/output_ttf output/direct3d/ScalingEffect output/direct3d/hq2x_d3d
            output/direct3d/direct3d aviwriter/riff_wav_writer aviwriter/avi_rw_iobuf aviwriter/ksdataformat
            aviwriter/avi_writer aviwriter/riff aviwriter/guid
            # replaced by lite/lite-scalers.cpp
            gui/render_scalers
            )
    foreach (name ${LITE_DROP})
        set(found FALSE)
        foreach (ext cpp c)
            if ("${DBX_PATH}/src/${name}.${ext}" IN_LIST SOURCES_X_SDL OR "${DBX_PATH}/src/${name}.${ext}" IN_LIST SOURCES_X_CORE)
                list(REMOVE_ITEM SOURCES_X_SDL "${DBX_PATH}/src/${name}.${ext}")
                list(REMOVE_ITEM SOURCES_X_CORE "${DBX_PATH}/src/${name}.${ext}")
                set(found TRUE)
            endif ()
        endforeach ()
        if (NOT found)
            message(FATAL_ERROR "FURY_LITE: no source named ${name}")
        endif ()
    endforeach ()
    list(REMOVE_ITEM SOURCES_X_JSDOS_CORE
            "${NATIVE_DIR}/jsdos/jsdos-voodoo.cpp"
            "${NATIVE_DIR}/jsdos/jsdos-voodoo-vogl.cpp")
    list(APPEND SOURCES_X_JSDOS_CORE "${LITE_DIR}/lite-stubs.cpp" "${LITE_DIR}/lite-scalers.cpp")
    list(APPEND DEFINITIONS_CORE_X -DFURY_LITE=1)
    set(GL4ES_LIBRARY "")
    list(APPEND LITE_LINK_OPTIONS "-Wl,--error-limit=0")
endif ()
