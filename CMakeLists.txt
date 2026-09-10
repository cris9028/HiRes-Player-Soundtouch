cmake_minimum_required(VERSION 3.22.1)
project("soundtouch")

# Build della sola libreria SoundTouch, con gli stessi sorgenti e gli stessi flag usati
# in HiRez Player. Produce libsoundtouch.so: la medesima libreria condivisa che l'app
# carica a runtime, così da poterla ricompilare e sostituire a quella distribuita
# nell'APK, come previsto dalla LGPL 2.1 §6(b).
#
# Il wrapper JNI dell'app (soundtouch_jni.cpp) NON fa parte di questa distribuzione:
# è codice proprietario di HiRez Player e vi si linka dinamicamente.

set(SOUNDTOUCH_SOURCES
    soundtouch/AAFilter.cpp
    soundtouch/BPMDetect.cpp
    soundtouch/FIFOSampleBuffer.cpp
    soundtouch/FIRFilter.cpp
    soundtouch/InterpolateCubic.cpp
    soundtouch/InterpolateLinear.cpp
    soundtouch/InterpolateShannon.cpp
    soundtouch/PeakFinder.cpp
    soundtouch/RateTransposer.cpp
    soundtouch/SoundTouch.cpp
    soundtouch/TDStretch.cpp
    soundtouch/cpu_detect_x86_android.cpp
)

add_library(
    soundtouch
    SHARED
    ${SOUNDTOUCH_SOURCES}
)

target_include_directories(soundtouch PUBLIC
    ${CMAKE_CURRENT_SOURCE_DIR}/soundtouch
)

# Campioni in virgola mobile: è la configurazione usata dall'app. Ricompilando con un
# valore diverso la libreria non sarebbe compatibile con il wrapper (SAMPLETYPE cambia).
target_compile_definitions(soundtouch PUBLIC
    SOUNDTOUCH_FLOAT_SAMPLES=1
)

target_compile_options(soundtouch PRIVATE -O2 -ffast-math)
