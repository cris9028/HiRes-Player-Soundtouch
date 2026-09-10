# Sorgenti delle librerie LGPL usate da HiRes Player

Questo repository raccoglie i sorgenti corrispondenti alle librerie **LGPL** distribuite
dentro l'app Android [HiRes Player](https://play.google.com/store/apps/details?id=com.hirezplayer.app):

| Libreria | Licenza | Dove |
|---|---|---|
| **SoundTouch 2.4.0** — pitch shifting 432 / 528 Hz | LGPL 2.1 | in questa cartella, vedi sotto |
| **FFmpeg 6.0** — decodifica formati aggiuntivi | LGPL v3 | [`ffmpeg/`](ffmpeg/) |

---

## SoundTouch

Questa parte del repository contiene i sorgenti della libreria **SoundTouch** così come vengono
compilati dentro l'app Android [HiRes Player](https://play.google.com/store/apps/details?id=com.hirezplayer.app),
dove forniscono la funzione di pitch shifting a 432 Hz / 528 Hz.

È pubblicato per adempiere alla **GNU LGPL 2.1**, la licenza sotto cui SoundTouch è
distribuita: chiunque deve poter ricompilare la libreria e sostituirla a quella
inclusa nell'app.

## Origine

- **Versione base:** SoundTouch **2.4.0**
- **Upstream:** https://codeberg.org/soundtouch/soundtouch
- **Autore:** Copyright © Olli Parviainen
- **Licenza:** GNU LGPL 2.1 — vedi [`COPYING.TXT`](COPYING.TXT)

## Differenze rispetto all'upstream

I file sorgente di SoundTouch presenti qui sono ripresi dalla versione 2.4.0
**senza modifiche al loro contenuto**. Le differenze riguardano quali file sono
inclusi e due file di supporto aggiunti per la build Android:

| File | Stato | Motivo |
|---|---|---|
| `cpu_detect_x86.cpp` | **escluso** | Rileva estensioni SIMD x86 (MMX/SSE): non compila sulle ABI ARM di destinazione |
| `cpu_detect_x86_android.cpp` | **aggiunto** | Stub che sostituisce il file sopra: `detectCPUextensions()` restituisce 0 (nessuna estensione) |
| `soundtouch_config.h` | **aggiunto** | Stub vuoto. Nella build autotools questo header è generato da `configure`; qui serve solo a soddisfare l'`#include` |

Sono inclusi solo i file necessari a costruire la libreria: la distribuzione upstream
completa contiene anche programmi di esempio, test e script di build non usati dall'app.

La libreria è compilata con **campioni in virgola mobile**
(`SOUNDTOUCH_FLOAT_SAMPLES=1`, impostato dal `CMakeLists.txt`).

## Compilare

Serve il **NDK Android** con CMake ≥ 3.22.1.

```bash
cmake -B build \
  -DCMAKE_TOOLCHAIN_FILE=$ANDROID_NDK/build/cmake/android.toolchain.cmake \
  -DANDROID_ABI=arm64-v8a \
  -DANDROID_PLATFORM=android-27
cmake --build build
```

Il risultato è **`libsoundtouch.so`**, la stessa libreria condivisa presente in
`lib/arm64-v8a/` dentro l'APK. Le ABI distribuite dall'app sono `arm64-v8a` e
`armeabi-v7a`.

> Ricompilando con un valore diverso di `SOUNDTOUCH_FLOAT_SAMPLES` la libreria non
> sarebbe compatibile con l'app: cambierebbe il tipo `SAMPLETYPE` e con esso la
> firma delle funzioni usate dal wrapper.

## Cosa non è incluso

Il wrapper JNI dell'app (`soundtouch_jni.cpp`, compilato in `libsoundtouch_jni.so`)
**non fa parte** di questa distribuzione: è codice proprietario di HiRes Player.

Nell'app le due librerie sono **separate** e collegate dinamicamente —
`libsoundtouch_jni.so` dichiara `libsoundtouch.so` fra le proprie `DT_NEEDED` — proprio
perché l'utente possa sostituire la parte LGPL con una build propria, come previsto
dalla LGPL 2.1 §6(b).
