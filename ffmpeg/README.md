# FFmpeg — sorgenti corrispondenti alla build usata da HiRes Player

Questa cartella contiene i **sorgenti corrispondenti** ai binari FFmpeg distribuiti
dentro l'app Android [HiRes Player](https://play.google.com/store/apps/details?id=com.hirezplayer.app),
dove servono a decodificare i formati audio non gestiti da ExoPlayer (WMA, APE, AIFF, DSD…).

È pubblicata per adempiere alla **GNU LGPL v3**, la licenza sotto cui la build FFmpeg
inclusa nell'app è distribuita: chiunque deve poter ricompilare le librerie e
sostituirle a quelle presenti nell'APK.

## Contenuto

| File | Cosa è |
|---|---|
| `ffmpeg-6.0.tar.xz` | Sorgenti FFmpeg 6.0, rilascio ufficiale non modificato, da ffmpeg.org |
| `ffmpeg-kit-fork-v6.0.tar.gz` | Snapshot del progetto ffmpeg-kit (fork maitrungduc1410), tag `v6.0`, commit `d6be56d7aec286eb3c292d6b23ff07a6b70d8693` — contiene gli script che compilano FFmpeg per Android |
| `build-configuration.txt` | I flag di `./configure` **estratti dal binario spedito**, non dichiarati a mano |
| `SHA256SUMS` | Checksum dei due archivi |

## Cosa esce dalla build

Le librerie condivise presenti in `lib/arm64-v8a/` e `lib/armeabi-v7a/` dentro l'APK:
`libavcodec`, `libavformat`, `libavutil`, `libavfilter`, `libavdevice`, `libswresample`,
`libswscale`.

## Come è stata verificata la versione

La stringa di configurazione è incorporata dentro `libavcodec.so`. Da una copia
dell'APK:

```bash
unzip -o app-release.apk "lib/arm64-v8a/libavcodec.so"
grep -aoE "\-\-(enable|disable)[a-z0-9=-]*" lib/arm64-v8a/libavcodec.so | sort -u
grep -aoE "Lavc[0-9.]+" lib/arm64-v8a/libavcodec.so | sort -u
```

Risultato: `Lavc60.3.100`, cioè **FFmpeg 6.0**, con marcatore di licenza
`LGPL version 3 or later`.

## Licenza: LGPL v3, non GPL

Nei flag di configurazione **non compaiono `--enable-gpl` né `--enable-nonfree`**,
mentre è presente `--enable-version3`. La build distribuita è quindi LGPL v3 e non
include alcun componente GPL. Il testo integrale della licenza è consultabile anche
dentro l'app, in *Impostazioni → Crediti → Licenze open source*.

Il wrapper `ffmpeg-kit` è distribuito dal suo autore sotto licenza MIT ed è incluso qui
per completezza, perché contiene gli script di build; l'obbligo LGPL riguarda FFmpeg.

## Come sono collegate all'app

Le librerie FFmpeg sono **file `.so` separati**, caricati dinamicamente: possono essere
sostituite con una propria build senza toccare il resto dell'applicazione. È la
condizione prevista dalla LGPL v3 §4(d)(0) per l'uso dentro un'applicazione
proprietaria.

## Ricompilare

Gli script del fork si occupano di scaricare e compilare FFmpeg per Android; servono
NDK e le dipendenze elencate nel README dello snapshot:

```bash
tar xzf ffmpeg-kit-fork-v6.0.tar.gz
cd maitrungduc1410-ffmpeg-kit-*/
./android.sh --lts --enable-android-media-codec --enable-openssl
```

Per ottenere esattamente la stessa build, confrontare i flag risultanti con
`build-configuration.txt`.

## Disponibilità

Questi sorgenti restano disponibili qui per **almeno tre anni** dalla data di
distribuzione delle versioni dell'app che li includono, come previsto dalla LGPL.
In alternativa se ne può richiedere copia all'indirizzo email indicato sulla scheda
Play Store dell'app.
