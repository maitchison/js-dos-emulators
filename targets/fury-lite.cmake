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
            # CD drives and images, with their audio codecs
            dos/cdrom dos/eltorito dos/cdrom_image dos/cdrom_ioctl_linux dos/cdrom_ioctl_os2
            dos/dos_mscdex dos/drive_iso libs/decoders/internal/ogg/framing
            libs/decoders/internal/ogg/bitwise libs/decoders/internal/opus/celt/kiss_fft
            libs/decoders/internal/opus/celt/rate libs/decoders/internal/opus/celt/mdct
            libs/decoders/internal/opus/celt/cwrs libs/decoders/internal/opus/celt/modes
            libs/decoders/internal/opus/celt/celt_decoder
            libs/decoders/internal/opus/celt/quant_bands libs/decoders/internal/opus/celt/vq
            libs/decoders/internal/opus/celt/mathops libs/decoders/internal/opus/celt/celt_lpc
            libs/decoders/internal/opus/celt/celt_encoder libs/decoders/internal/opus/celt/pitch
            libs/decoders/internal/opus/celt/laplace libs/decoders/internal/opus/celt/entenc
            libs/decoders/internal/opus/celt/entdec libs/decoders/internal/opus/celt/entcode
            libs/decoders/internal/opus/celt/bands libs/decoders/internal/opus/celt/celt
            libs/decoders/internal/opus/silk/decode_parameters
            libs/decoders/internal/opus/silk/gain_quant libs/decoders/internal/opus/silk/VQ_WMat_EC
            libs/decoders/internal/opus/silk/init_encoder
            libs/decoders/internal/opus/silk/NLSF_encode
            libs/decoders/internal/opus/silk/tables_pulses_per_block
            libs/decoders/internal/opus/silk/check_control_input
            libs/decoders/internal/opus/silk/control_audio_bandwidth
            libs/decoders/internal/opus/silk/interpolate
            libs/decoders/internal/opus/silk/NLSF_decode
            libs/decoders/internal/opus/silk/control_codec
            libs/decoders/internal/opus/silk/resampler
            libs/decoders/internal/opus/silk/LPC_analysis_filter
            libs/decoders/internal/opus/silk/stereo_LR_to_MS
            libs/decoders/internal/opus/silk/tables_gain libs/decoders/internal/opus/silk/PLC
            libs/decoders/internal/opus/silk/quant_LTP_gains libs/decoders/internal/opus/silk/NSQ
            libs/decoders/internal/opus/silk/LPC_fit libs/decoders/internal/opus/silk/table_LSF_cos
            libs/decoders/internal/opus/silk/decode_indices
            libs/decoders/internal/opus/silk/NLSF_unpack
            libs/decoders/internal/opus/silk/stereo_find_predictor
            libs/decoders/internal/opus/silk/shell_coder
            libs/decoders/internal/opus/silk/LP_variable_cutoff
            libs/decoders/internal/opus/silk/process_NLSFs
            libs/decoders/internal/opus/silk/decode_core
            libs/decoders/internal/opus/silk/pitch_est_tables
            libs/decoders/internal/opus/silk/tables_pitch_lag
            libs/decoders/internal/opus/silk/stereo_quant_pred
            libs/decoders/internal/opus/silk/resampler_down2
            libs/decoders/internal/opus/silk/ana_filt_bank_1 libs/decoders/internal/opus/silk/A2NLSF
            libs/decoders/internal/opus/silk/sort libs/decoders/internal/opus/silk/decode_pulses
            libs/decoders/internal/opus/silk/NLSF_stabilize
            libs/decoders/internal/opus/silk/resampler_private_AR2
            libs/decoders/internal/opus/silk/tables_NLSF_CB_WB
            libs/decoders/internal/opus/silk/resampler_private_IIR_FIR
            libs/decoders/internal/opus/silk/dec_API libs/decoders/internal/opus/silk/debug_silk
            libs/decoders/internal/opus/silk/LPC_inv_pred_gain
            libs/decoders/internal/opus/silk/tables_NLSF_CB_NB_MB
            libs/decoders/internal/opus/silk/sigm_Q15 libs/decoders/internal/opus/silk/NSQ_del_dec
            libs/decoders/internal/opus/silk/bwexpander
            libs/decoders/internal/opus/silk/decode_frame
            libs/decoders/internal/opus/silk/control_SNR libs/decoders/internal/opus/silk/enc_API
            libs/decoders/internal/opus/silk/stereo_decode_pred
            libs/decoders/internal/opus/silk/encode_indices
            libs/decoders/internal/opus/silk/HP_variable_cutoff
            libs/decoders/internal/opus/silk/code_signs libs/decoders/internal/opus/silk/log2lin
            libs/decoders/internal/opus/silk/biquad_alt libs/decoders/internal/opus/silk/tables_LTP
            libs/decoders/internal/opus/silk/resampler_private_up2_HQ
            libs/decoders/internal/opus/silk/NLSF_del_dec_quant
            libs/decoders/internal/opus/silk/bwexpander_32
            libs/decoders/internal/opus/silk/resampler_rom
            libs/decoders/internal/opus/silk/resampler_private_down_FIR
            libs/decoders/internal/opus/silk/NLSF_VQ_weights_laroia
            libs/decoders/internal/opus/silk/resampler_down2_3
            libs/decoders/internal/opus/silk/tables_other libs/decoders/internal/opus/silk/CNG
            libs/decoders/internal/opus/silk/NLSF_VQ libs/decoders/internal/opus/silk/lin2log
            libs/decoders/internal/opus/silk/stereo_encode_pred
            libs/decoders/internal/opus/silk/NLSF2A libs/decoders/internal/opus/silk/stereo_MS_to_LR
            libs/decoders/internal/opus/silk/VAD libs/decoders/internal/opus/silk/decode_pitch
            libs/decoders/internal/opus/silk/decoder_set_fs
            libs/decoders/internal/opus/silk/encode_pulses
            libs/decoders/internal/opus/silk/inner_prod_aligned
            libs/decoders/internal/opus/silk/init_decoder
            libs/decoders/internal/opus/silk/sum_sqr_shift
            libs/decoders/internal/opus/silk/float/LPC_analysis_filter_FLP
            libs/decoders/internal/opus/silk/float/LTP_analysis_filter_FLP
            libs/decoders/internal/opus/silk/float/regularize_correlations_FLP
            libs/decoders/internal/opus/silk/float/process_gains_FLP
            libs/decoders/internal/opus/silk/float/inner_product_FLP
            libs/decoders/internal/opus/silk/float/LPC_inv_pred_gain_FLP
            libs/decoders/internal/opus/silk/float/find_pred_coefs_FLP
            libs/decoders/internal/opus/silk/float/encode_frame_FLP
            libs/decoders/internal/opus/silk/float/find_pitch_lags_FLP
            libs/decoders/internal/opus/silk/float/schur_FLP
            libs/decoders/internal/opus/silk/float/energy_FLP
            libs/decoders/internal/opus/silk/float/sort_FLP
            libs/decoders/internal/opus/silk/float/warped_autocorrelation_FLP
            libs/decoders/internal/opus/silk/float/find_LTP_FLP
            libs/decoders/internal/opus/silk/float/apply_sine_window_FLP
            libs/decoders/internal/opus/silk/float/burg_modified_FLP
            libs/decoders/internal/opus/silk/float/LTP_scale_ctrl_FLP
            libs/decoders/internal/opus/silk/float/scale_copy_vector_FLP
            libs/decoders/internal/opus/silk/float/scale_vector_FLP
            libs/decoders/internal/opus/silk/float/pitch_analysis_core_FLP
            libs/decoders/internal/opus/silk/float/noise_shape_analysis_FLP
            libs/decoders/internal/opus/silk/float/bwexpander_FLP
            libs/decoders/internal/opus/silk/float/corrMatrix_FLP
            libs/decoders/internal/opus/silk/float/find_LPC_FLP
            libs/decoders/internal/opus/silk/float/autocorrelation_FLP
            libs/decoders/internal/opus/silk/float/wrappers_FLP
            libs/decoders/internal/opus/silk/float/residual_energy_FLP
            libs/decoders/internal/opus/silk/float/k2a_FLP libs/decoders/internal/opus/src/mlp
            libs/decoders/internal/opus/src/opussrc libs/decoders/internal/opus/src/opus_decoder
            libs/decoders/internal/opus/src/opus_projection_decoder
            libs/decoders/internal/opus/src/analysis
            libs/decoders/internal/opus/src/opus_multistream_encoder
            libs/decoders/internal/opus/src/opus_multistream_decoder
            libs/decoders/internal/opus/src/repacketizer
            libs/decoders/internal/opus/src/opus_projection_encoder
            libs/decoders/internal/opus/src/opus_encoder libs/decoders/internal/opus/src/mlp_data
            libs/decoders/internal/opus/src/mapping_matrix
            libs/decoders/internal/opus/src/opus_multistream libs/decoders/internal/speexdsp/buffer
            libs/decoders/internal/speexdsp/fftwrap libs/decoders/internal/speexdsp/kiss_fftr
            libs/decoders/internal/speexdsp/jitter libs/decoders/internal/speexdsp/kiss_fft_speex
            libs/decoders/internal/speexdsp/filterbank libs/decoders/internal/speexdsp/resample
            libs/decoders/internal/speexdsp/smallft libs/decoders/internal/speexdsp/preprocess
            libs/decoders/internal/speexdsp/mdf libs/decoders/internal/speexdsp/scal
            libs/decoders/internal/opusfile/opusfile libs/decoders/internal/opusfile/info
            libs/decoders/internal/opusfile/internal libs/decoders/internal/opusfile/http
            libs/decoders/internal/opusfile/wincerts libs/decoders/internal/opusfile/stream
            # drives other than a mounted folder, and disk controllers
            hardware/ide hardware/floppy dos/drive_physfs dos/drive_overlay dos/drive_fat
            ints/bios_vhd ints/bios_memdisk ints/qcow2_disk
            # the DOS programs: replaced by lite/lite-programs.cpp
            dos/dos_programs builtin/xcopy_exe
            # PC-98, DOS/V, and the ATI, Tseng and Paradise cards
            hardware/dongle hardware/vga_ati hardware/vga_pc98_egc
            hardware/vga_pc98_dac hardware/vga_pc98_cg hardware/pc98 hardware/pc98_artic
            hardware/vga_tseng hardware/vga_pc98_crtc hardware/vga_pc98_gdc hardware/vga_paradise
            hardware/vga_pc98_gdc_draw ints/int_dosv ints/pc98_lio
            # keyboard layouts and code page fonts
            dos/dos_keyboard_layout
            # network cards, printer and parallel ports, serial devices, MIDI
            misc/ethernet_slirp misc/ethernet_nothing misc/ethernet misc/ethernet_pcap
            hardware/mpu401 hardware/ne2000 hardware/serialport/serialfile
            hardware/serialport/serialmouse hardware/serialport/libserial
            hardware/serialport/seriallog hardware/serialport/nullmodem
             hardware/serialport/softmodem
            hardware/serialport/misc_util hardware/serialport/directserial
            hardware/parport/printer_redir hardware/parport/printer hardware/parport/filelpt
            hardware/parport/parport hardware/parport/directlpt hardware/parport/printer_charmaps
            libs/fluidsynth/fluid_event libs/fluidsynth/fluid_iir_filter libs/fluidsynth/fluid_seq
            libs/fluidsynth/fluid_mdriver libs/fluidsynth/fluid_aufile libs/fluidsynth/fluid_hash
            libs/fluidsynth/fluid_conv libs/fluidsynth/fluid_rvoice_dsp libs/fluidsynth/fluid_sdl2
            libs/fluidsynth/fluid_seqbind libs/fluidsynth/fluid_defsfont libs/fluidsynth/fluid_dll
            libs/fluidsynth/fluid_chorus libs/fluidsynth/fluid_rev libs/fluidsynth/fluid_rvoice
            libs/fluidsynth/fluid_tuning libs/fluidsynth/fluid_rvoice_mixer
            libs/fluidsynth/fluid_synth libs/fluidsynth/fluid_midi_router libs/fluidsynth/fluid_chan
            libs/fluidsynth/fluid_gen libs/fluidsynth/fluid_list libs/fluidsynth/fluid_lfo
            libs/fluidsynth/fluid_sys libs/fluidsynth/fluid_dsound
            libs/fluidsynth/fluid_filerenderer libs/fluidsynth/fluid_adsr_env
            libs/fluidsynth/fluid_ramsfont libs/fluidsynth/fluid_cmd libs/fluidsynth/fluid_midi
            libs/fluidsynth/fluid_rvoice_event libs/fluidsynth/fluid_settings
            libs/fluidsynth/fluid_mod libs/fluidsynth/fluid_ringbuffer libs/fluidsynth/fluid_voice
            libs/fluidsynth/fluid_adriver gui/midi debug/debug debug/debug_disasm 
            # messages: replaced by lite/lite-text.cpp
            misc/messages
            # clipboard: no part of the page reaches it
            misc/clipboard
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
            "${NATIVE_DIR}/jsdos/jsdos-voodoo-vogl.cpp"
            "${NATIVE_DIR}/jsdos/jsdos-drive.cpp" "${NATIVE_DIR}/jsdos/sockdrive/sockdrive.cpp") # disk images over the network
    list(APPEND SOURCES_X_JSDOS_CORE "${LITE_DIR}/lite-stubs.cpp" "${LITE_DIR}/lite-keyboard.cpp" "${LITE_DIR}/lite-text.cpp" "${LITE_DIR}/lite-sdl.cpp" "${LITE_DIR}/lite-programs.cpp" "${LITE_DIR}/lite-machines.cpp" "${LITE_DIR}/lite-scalers.cpp")
    # -Oz for what runs at a DOS or BIOS call, at start-up or never. The processor, the memory and port handlers, the
    # display, the sound and the timers keep JSDOS_OPT, and so do js-dos's own files
    set(LITE_HOT "/src/cpu/(cpu|core_normal|core_dynrec|flags|paging|mmx|modrm|callback)\\.cpp|/src/fpu/|/src/hardware/(pic|timer|memory|iohandler|dma|sblaster|dbopl|adlib|opl|vga.*)\\.cpp|/src/gui/render\\.cpp|jsdos-x-mixer|jsdos-log")
    foreach (source ${SOURCES_X_SDL} ${SOURCES_X_CORE} ${SOURCES_X_JSDOS_MAIN} "${LITE_DIR}/lite-stubs.cpp" "${LITE_DIR}/lite-keyboard.cpp"
            "${LITE_DIR}/lite-text.cpp" "${LITE_DIR}/lite-programs.cpp" "${LITE_DIR}/lite-machines.cpp")
        if (NOT source MATCHES "${LITE_HOT}")
            set_property(SOURCE "${source}" APPEND PROPERTY COMPILE_OPTIONS -Oz)
        endif ()
    endforeach ()
    list(APPEND DEFINITIONS_CORE_X -DFURY_LITE=1)
    set(GL4ES_LIBRARY "")
    list(APPEND LITE_LINK_OPTIONS "-Wl,--error-limit=0")
endif ()
