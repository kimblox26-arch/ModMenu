#include <list>
#include <vector>
#include <cstring>
#include <pthread.h>
#include <thread>
#include <string>
#include <jni.h>
#include <unistd.h>
#include <fstream>
#include <iostream>
#include <dlfcn.h>
#include "Includes/Logger.h"
#include "Includes/obfuscate.h"
#include "Includes/Utils.hpp"
#include "Menu/Menu.hpp"
#include "Menu/Jni.hpp"
#include "Includes/Macros.h"
#include "dobby.h"

#define targetLibName OBFUSCATE("libil2cpp.so")

jobjectArray GetFeatureList(JNIEnv *env, jobject context) {
    jobjectArray ret;
    const char *features[] = {
        OBFUSCATE("Category_매크로"),
        OBFUSCATE("Button_자연스러움"),
        OBFUSCATE("Button_최대 모드"),
        OBFUSCATE("Button_지정"),
        OBFUSCATE("Toggle_자동 등반 켜기/끄기"),
        
        OBFUSCATE("Category_재화"),
        OBFUSCATE("Button_재화 무한 적용"),
        OBFUSCATE("InputValue_돈 지정"),
        OBFUSCATE("Button_돈 적용"),
        OBFUSCATE("InputValue_루비 지정"),
        OBFUSCATE("Button_루비 적용"),
        
        OBFUSCATE("Category_PVP"),
        OBFUSCATE("InputValue_4인 협동전 데미지"),
        OBFUSCATE("Button_데미지 지정"),
        OBFUSCATE("Toggle_신호위반 (카운트다운 무시)"),
        
        OBFUSCATE("Category_스킨"),
        OBFUSCATE("Button_모든 스킨 잠금해제"),
        OBFUSCATE("Button_모든 펫 잠금해제"),
        OBFUSCATE("Button_모든 배경 잠금해제"),
        
        OBFUSCATE("Category_설정"),
        OBFUSCATE("InputText_닉네임 변경"),
        OBFUSCATE("Button_닉네임 적용"),
        OBFUSCATE("Toggle_광고 없애기 (보상 수령)")
    };
    int Total_Feature = (sizeof features / sizeof features[0]);
    ret = (jobjectArray) env->NewObjectArray(Total_Feature, env->FindClass(OBFUSCATE("java/lang/String")), env->NewStringUTF(""));
    for (int i = 0; i < Total_Feature; i++) env->SetObjectArrayElement(ret, i, env->NewStringUTF(features[i]));
    return (ret);
}

void Changes(JNIEnv *env, jclass clazz, jobject obj, jint featNum, jstring featName, jint value, jlong Lvalue, jboolean boolean, jstring text) {
    switch (featNum) {
        case 1: case 2: case 3: case 4:
        case 6: case 7: case 8: case 9: case 10:
        case 12: case 13:
        case 16: case 17: case 18:
        case 20: case 21: case 22:
            break;
    }
}

void *hack_thread(void *) {
    while (!isLibraryLoaded(targetLibName)) {
        sleep(1);
    }
    LOGI(OBFUSCATE("Mod Menu Loaded Successfully!"));
    return NULL;
}

__attribute__((constructor))
void lib_main() {
    pthread_t ptid;
    pthread_create(&ptid, NULL, hack_thread, NULL);
}
