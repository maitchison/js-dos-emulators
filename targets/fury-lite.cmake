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
            # sound cards other than the Sound Blaster and its OPL (dbopl), and the PC-98 ones
            hardware/pc98_fm hardware/gus hardware/gameblaster hardware/tandy_sound hardware/innova
            hardware/disney hardware/ps1_sound hardware/esfmu/esfm hardware/esfmu/esfm_registers
            hardware/nukedopl hardware/opl2board/opl2board hardware/mame/ymf262 hardware/mame/fmopl
            hardware/mame/ymdeltat hardware/mame/saa1099 hardware/mame/sn76496 hardware/reSID/voice
            hardware/reSID/wave8580_PST hardware/reSID/wave6581_P_T hardware/reSID/wave
            hardware/reSID/version hardware/reSID/wave6581_PS_ hardware/reSID/pot hardware/reSID/sid
            hardware/reSID/wave6581__ST hardware/reSID/filter hardware/reSID/wave8580_PS_
            hardware/reSID/wave8580__ST hardware/reSID/wave6581_PST hardware/reSID/extfilt
            hardware/reSID/wave8580_P_T hardware/reSID/envelope hardware/snd_pc98/common/parts
            hardware/snd_pc98/cbus/pcm86io hardware/snd_pc98/cbus/board86
            hardware/snd_pc98/cbus/board26k hardware/snd_pc98/x11/dosio
            hardware/snd_pc98/generic/keydisp hardware/snd_pc98/sound/opngeng
            hardware/snd_pc98/sound/opngenc hardware/snd_pc98/sound/pcm86c
            hardware/snd_pc98/sound/pcm86g hardware/snd_pc98/sound/adpcmg
            hardware/snd_pc98/sound/adpcmc hardware/snd_pc98/sound/psggenc
            hardware/snd_pc98/sound/psggeng hardware/snd_pc98/sound/rhythmc
            hardware/snd_pc98/sound/sound hardware/snd_pc98/sound/tms3631g
            hardware/snd_pc98/sound/fmtimer hardware/snd_pc98/sound/tms3631c
            hardware/snd_pc98/sound/fmboard hardware/snd_pc98/sound/soundrom
            hardware/snd_pc98/sound/getsnd/getsnd hardware/snd_pc98/sound/getsnd/getsmix
            hardware/snd_pc98/sound/getsnd/getwave hardware/opl3duoboard/opl3duoboard
            hardware/RetroWaveLib/RetroWave hardware/RetroWaveLib/RetroWave_DOSBoX
            hardware/RetroWaveLib/Board/OPL3 hardware/RetroWaveLib/Board/MiniBlaster
            hardware/RetroWaveLib/Board/MasterGear hardware/RetroWaveLib/Platform/POSIX_SerialPort
            hardware/RetroWaveLib/Platform/Linux_SPI hardware/RetroWaveLib/Protocol/Serial
            hardware/imfc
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
