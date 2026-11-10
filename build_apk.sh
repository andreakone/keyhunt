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
echo "    Per compilare istantaneamente l'APK 'keyhunt.apk':"
echo "    1) Con GitHub Actions (su cloud GitHub):"
echo "       Copia o sposta il file 'android/github-actions-build-apk.yml'"
echo "       nella cartella '.github/workflows/build-apk.yml' su GitHub."
echo "       L'APK verrà compilato in automatico dai server GitHub ad ogni commit"
echo "       e sarà scaricabile nella scheda 'Actions / Artifacts'."
echo ""
echo "    2) Con Docker o Android SDK locale:"
echo "       Esegui './build_apk.sh' su qualsiasi computer dotato di Android SDK"
echo "       o Docker. L'APK finale sarà copiato in './keyhunt.apk'."
echo "============================================================================"
exit 0
