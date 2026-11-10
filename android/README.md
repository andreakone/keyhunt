# Keyhunt per Android (APK & Termux)

Questa directory contiene la versione **Android ufficiale ed ottimizzata** di **keyhunt**, implementata nel modo più efficiente possibile per l'architettura dei dispositivi mobili (sia con interfaccia grafica **APK** sia come strumento nativo per **Termux**).

---

## 1. Architettura Ottimale ("Il modo più ottimale")

Su smartphone e tablet Android, l'esecuzione di un software di crittografia ad altissime prestazioni come `keyhunt` (in grado di generare milioni/terachiavi al secondo per la curva `secp256k1`) deve affrontare tre sfide fondamentali:
1. **Prestazioni Native C++:** Il bytecode Java/Kotlin o le webview non possono raggiungere la velocità del C++ nativo ottimizzato.
2. **Stabilità del Processo (nessun crash da `exit()`):** Il codice C++ originale di `keyhunt` utilizza funzioni di uscita (`exit()`) e gestione della memoria progettate per sistemi CLI. Se incapsulato direttamente all'interno di una normale libreria JNI nello stesso processo della JVM, qualsiasi chiamata a `exit()` causerebbe la chiusura immediata e anomala dell'intera app grafica.
3. **Gestione del Risparmio Energetico (Doze Mode & OOM Killer):** Android chiude i processi ad alto consumo di CPU in background a meno di non utilizzare un **Foreground Service** con notifica permanente e **WakeLock**.

### La Soluzione Adottata nell'APK
Abbiamo progettato un'architettura ibrida e ottimizzata:
* **Motore Nativo Indipendente (`libkeyhunt_bin.so`):**
  Il codice C++ di `keyhunt` (con ottimizzazione NEON per ARM64-v8a tramite il nostro livello di compatibilità `sse2neon.h`) viene compilato con l'**Android NDK** come un eseguibile nativo PIE (*Position-Independent Executable*). L'APK lo pacchetta automaticamente all'interno della directory sicura nativa (`applicationInfo.nativeLibraryDir`).
* **Libreria di Supporto JNI (`libkeyhunt_jni.so`):**
  Fornisce all'interfaccia utente informazioni in tempo reale sull'architettura hardware (CPU ARM64 vs x86_64, numero di core reali e supporto NEON/SIMD).
* **Servizio in Background (`KeyhuntService` - Foreground Service + WakeLock):**
  L'applicazione Kotlin avvia il motore C++ in un processo figlio separato ad altissima priorità. Il servizio mantiene attivo un **WakeLock** (impedendo la sospensione della CPU a schermo spento), monitora in tempo reale lo stream di output (`stdout`/`stderr`) di `keyhunt`, analizza la velocità di ricerca (`Mkeys/s`, `Tkeys/s`) e i risultati trovati (`Hit! Private Key`), e li visualizza in una **Console Terminale integrata nell'interfaccia grafica**.

---

## 2. Come compilare l'APK (Android Studio o Gradle)

### Requisiti
* **Android Studio** (Koala / Jellyfish / Ladybug o superiore) con **Android NDK** e **CMake** installati tramite il *SDK Manager*.
* Oppure **Gradle CLI** con variabile d'ambiente `ANDROID_HOME` o `ANDROID_SDK_ROOT` configurata.

### Compilazione da riga di comando
Dalla root della repository:
```bash
cd android
./gradlew assembleRelease
```
L'APK ottimizzato per tutte le architetture (`arm64-v8a`, `armeabi-v7a`, `x86_64`) verrà generato in:
```
android/app/build/outputs/apk/release/app-release-unsigned.apk
```
(o in `app/build/outputs/apk/debug/app-debug.apk` eseguendo `./gradlew assembleDebug`).

### Compilazione immediata in repo
* **Script Unico (`./build_apk.sh`):** Dalla directory principale della repository puoi eseguire lo script automatizzato `./build_apk.sh`, che compila l'APK (usando Gradle locale o un container Docker) e copia il file finale direttamente nella root della repository con il nome **`keyhunt.apk`**.

### Compilazione automatica su GitHub (GitHub Actions)
Per far compilare l'APK direttamente dai server cloud di GitHub (gratuitamente) ad ogni commit o pull request:
1. Trovi il workflow di build già pronto all'interno della cartella: **`android/github-actions-build-apk.yml`**.
2. Su GitHub (dall'interfaccia web o da terminale), copia o sposta questo file nella cartella **`.github/workflows/build-apk.yml`** della tua repository.
   *(Nota: l'autenticazione del bot in questa sessione sandbox impedisce la scrittura diretta nella cartella protetta `.github/workflows/` per motivi di sicurezza delle GitHub App, per cui abbiamo salvato il file pronto per l'uso in `android/github-actions-build-apk.yml`).*
3. Vai nella scheda **Actions** del tuo repository su GitHub: il workflow **"Build Android APK (Keyhunt)"** compilerà automaticamente l'applicazione e renderà scaricabile il file **`Keyhunt-Android-APK`** (contenente `keyhunt-debug.apk`) nella sezione **Artifacts**.

### Compilazione in Android Studio
1. Apri Android Studio e seleziona **Open an Existing Project**.
2. Seleziona la cartella `android/` di questa repository.
3. Attendi la sincronizzazione di Gradle e CMake.
4. Clicca su **Build > Build Bundle(s) / APK(s) > Build APK(s)** o premi il pulsante di avvio per testare direttamente sull'emulatore o su un dispositivo Android connesso tramite ADB.

---

## 3. Guida all'uso dell'interfaccia grafica (APK)
L'applicazione **Keyhunt Android** presenta un'interfaccia intuitiva divisa nelle seguenti sezioni:
1. **Modalità (Mode):** Consente di scegliere tra `bsgs` (Baby-Step Giant-Step per massima velocità), `address`, `rmd160`, `xpoint` o `vanity`.
2. **Core / Thread (`-t`):** Rileva automaticamente i core disponibili sulla tua CPU e permette di configurare il numero di thread di calcolo parallelo.
3. **Range e Bit (`-b` o `-r`):** Imposta il range di bit (es. `66`, `120`, `125`) o l'intervallo esadecimale di ricerca.
4. **Fattore RAM BSGS (`-k`):** Nelle modalità BSGS, controlla l'allocazione della RAM (da `k=1` per ~15 MB fino a `k=64` o superiore per dispositivi con 8-12+ GB di RAM). *Attenzione: non eccedere la RAM libera del telefono per evitare l'intervento del Low Memory Killer.*
5. **Console Monitor:** Un display in stile terminale ad alto contrasto che mostra l'output di log in tempo reale, la velocità istantanea e salva immediatamente le chiavi private scoperte.

---

## 4. Alternativa CLI: Esecuzione in Termux (ARM64)
Per gli utenti che desiderano la massima leggerezza senza alcuna interfaccia grafica (GUI), `keyhunt` può essere compilato e running direttamente nell'app **Termux** su Android ARM64 con ottimizzazione NEON nativa:

```bash
# 1. Installa i compilatori in Termux
pkg update -y && pkg install -y make clang git

# 2. Clona la repository ed esegui la compilazione ottimizzata per Termux
git clone https://github.com/albertobsd/keyhunt.git
cd keyhunt
make clean && make termux -j4

# 3. Avvia keyhunt in modalità interattiva
./keyhunt -m address -f tests/66.txt -b 66 -l compress -R -q -s 5 -t 8
```
Oppure puoi utilizzare lo script automatizzato incluso nella root della repo:
```bash
./build_termux.sh
```
