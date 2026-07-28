#!/usr/bin/env bash
#
# Script automatico per compilare l'APK Android (keyhunt.apk) direttamente nella repository
#
set -e

APK_OUTPUT="./keyhunt.apk"

echo "[+] Verifica dell'ambiente per compilazione APK Android..."

# 1. Tentativo con Android SDK & Gradle locali
if command -v java >/dev/null 2>&1 && [ -n "$ANDROID_HOME" -o -n "$ANDROID_SDK_ROOT" -o -d "$HOME/Android/Sdk" ]; then
    echo "[+] Android SDK e Java rilevati in esecuzione locale..."
    chmod +x android/gradlew
    (cd android && ./gradlew assembleDebug)
    if [ -f "android/app/build/outputs/apk/debug/app-debug.apk" ]; then
        cp android/app/build/outputs/apk/debug/app-debug.apk "$APK_OUTPUT"
        echo "[+] SUCCESSO! APK generato direttamente nella root: $APK_OUTPUT"
        exit 0
    fi
fi

# 2. Tentativo con Docker (senza installare Android SDK nel sistema host)
if command -v docker >/dev/null 2>&1; then
    echo "[+] Android SDK non locale. Avvio compilazione tramite Docker Android Build Box..."
    docker run --rm -v "$(pwd):/workspace" -w /workspace/android mingc/android-build-box:latest ./gradlew assembleDebug
    if [ -f "android/app/build/outputs/apk/debug/app-debug.apk" ]; then
        cp android/app/build/outputs/apk/debug/app-debug.apk "$APK_OUTPUT"
        echo "[+] SUCCESSO! APK generato tramite Docker direttamente nella root: $APK_OUTPUT"
        exit 0
    fi
fi

# 3. Informazioni per l'utente in ambienti privi di Java/SDK
echo "============================================================================"
echo "[!] NOTA: In questo ambiente non sono presenti il JDK Java o l'Android SDK"
echo "    necessari per la compilazione offline degli APK (.dex/.apk)."
echo ""
echo "    Per compilare istantaneamente l'APK 'keyhunt.apk' direttamente in repo:"
echo "    1) Esegui './build_apk.sh' su qualsiasi computer/server dotato di"
echo "       Android SDK o Docker. L'APK finale sarà copiato in './keyhunt.apk'."
echo ""
echo "    2) Oppure apri la cartella 'android/' in Android Studio e clicca"
echo "       su 'Build APK'."
echo "============================================================================"
exit 0
