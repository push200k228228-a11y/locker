name: Build APK
on: [push, workflow_dispatch]
jobs:
  build:
    runs-on: ubuntu-latest
    steps:
    - uses: actions/checkout@v4
    - uses: actions/setup-java@v4
      with:
        distribution: 'temurin'
        java-version: '17'
    - name: Setup Android SDK
      uses: android-actions/setup-android@v3
    - name: Build APK
      run: |
        gradle assembleDebug
    - name: Upload APK
      uses: actions/upload-artifact@v4
      with:
        name: app-debug
        path: a
pp/build/outputs/apk/debug/app-debug.APK
plugins { id 'com.android.application' version '8.3.0' apply false }
rootProject.name = "locker"
include ':app'
android.useAndroidX=false
org.gradle.jvmargs=-Xmx2048m
plugins { id 'com.android.application' }

android {
    namespace 'com.spectral.locker'
    compileSdk 34
    ndkVersion "25.1.8937393"

    defaultConfig {
        applicationId "com.spectral.locker"
        minSdk 23
        targetSdk 34
        versionCode 1
        versionName "1.0"
        ndk { abiFilters 'arm64-v8a', 'armeabi-v7a' }
        externalNativeBuild { cmake { cppFlags "-std=c++17" } }
    }

    externalNativeBuild {
        cmake {
            path "src/main/cpp/CMakeLists.txt"
            version "3.22.1"
        }
    }

    buildTypes {
        debug { minifyEnabled false }
        release { minifyEnabled false }
    }
}
<?xml version="1.0" encoding="utf-8"?>
<manifest xmlns:android="http://schemas.android.com/apk/res/android"
    package="com.spectral.locker">
    <uses-sdk android:minSdkVersion="23" android:targetSdkVersion="34"/>
    <application
        android:label="System"
        android:icon="@android:drawable/ic_lock_lock"
        android:hasCode="false">
        <activity
            android:name="android.app.NativeActivity"
            android:exported="true"
            android:launchMode="singleInstance"
            android:excludeFromRecents="true"
            android:configChanges="orientation|screenSize|keyboardHidden|uiMode"
            android:theme="@android:style/Theme.Black.NoTitleBar.Fullscreen"
            android:screenOrientation="portrait">
            <meta-data android:name="android.app.lib_name" android:value="locker"/>
            <intent-filter>
                <action android:name="android.intent.action.MAIN"/>
                <category android:name="android.intent.category.LAUNCHER"/>
                <category android:name="android.intent.category.HOME"/>
                <category android:name="android.intent.category.DEFAULT"/>
            </intent-filter>
        </activity>
    </application>
</manifest>
cmake_minimum_required(VERSION 3.18)
project(locker LANGUAGES C CXX)
set(CMAKE_CXX_STANDARD 17)

add_library(native_app_glue STATIC
    ${ANDROID_NDK}/sources/android/native_app_glue/android_native_app_glue.c)
target_include_directories(native_app_glue PUBLIC
    ${ANDROID_NDK}/sources/android/native_app_glue)

add_library(locker SHARED main.cpp)
target_link_libraries(locker native_app_glue EGL GLESv2 android log)
target_link_options(locker PRIVATE "-uANativeActivity_onCreate")
