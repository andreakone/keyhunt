# ProGuard rules for Keyhunt Android
-keep class com.albertobsd.keyhunt.KeyhuntNative { *; }
-keepclasseswithmembernames class * {
    native <methods>;
}
