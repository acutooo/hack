#include <sys/types.h>
#include <pthread.h>
#include <jni.h>
#include <string>
#include "Oxorany/oxorany.h"
#include "ESP.h"
#include "Hacks.h"
#include "StrEnc.h"
#include "Tools.h"
#include "HackShooter.h"
#include "json.hpp"
#include "Includes.h"
//#include <ctime>

ESP espOverlay;
int type = 1, utype = 2;

#define AUTH_SUCCESS_CODE 0xABCDE123
#define AUTH_FAIL_CODE    0x75BCD15
#define AUTH_ERROR_CODE   0x11223344

using json = nlohmann::json;

int expiredDate;
static bool DaddyXerr0r = false;

/* ================ SERVER FUNCTION =========================*/


extern "C"
JNIEXPORT jstring JNICALL
Java_pubgm_loader_material_LoginActivity_GetKey(JNIEnv *env, jclass thiz) {
    return env->NewStringUTF(oxorany("https://t.me/sanabakmam")); // CHANNEL LINK
}

/* ================ ESP FUNCTION =========================*/

extern "C" JNIEXPORT void JNICALL
Java_pubgm_loader_floating_Overlay_Close(JNIEnv *, jobject) {
    Close();
    options.openState = -1;
    options.aimBullet = -1;
    options.aimT = -1;
}


extern "C" JNIEXPORT jboolean JNICALL
Java_pubgm_loader_floating_Overlay_getReady(JNIEnv *, jobject thiz) {
    int sockCheck = 1;

    if (!Create()) {
        perror("Creation failed");
        return false;
    }
    setsockopt(sock, SOL_SOCKET, SO_REUSEADDR, &sockCheck, sizeof(int));
    if (!Bind()) {
        perror("Bind failed");
        return false;
    }

    if (!Listen()) {
        perror("Listen failed");
        return false;
    }
    if (Accept()) {
        return true;
    }
}


extern "C"
JNIEXPORT void JNICALL
Java_pubgm_loader_floating_ToggleAim_ToggleAim(JNIEnv *, jobject thiz, jboolean value) {
    if (value)
        options.openState = 0;
    else
        options.openState = -1;
}

extern "C"
JNIEXPORT void JNICALL
Java_pubgm_loader_floating_ToggleBullet_ToggleBullet(JNIEnv *, jobject thiz, jboolean value) {
    if (value)
        options.aimBullet = 0;
    else
        options.aimBullet = -1;
}

extern "C"
JNIEXPORT void JNICALL
Java_pubgm_loader_floating_ToggleSimulation_ToggleSimulation(JNIEnv *, jobject thiz, jboolean value) {
    if (value)
        options.aimT = 0;
    else
        options.aimT = -1;
}

extern "C" JNIEXPORT void JNICALL
Java_pubgm_loader_floating_FloatService_SettingValue(JNIEnv *, jobject, jint code, jboolean jboolean1) {

    switch ((int) code) {
        case 2:
            isPlayerLine = jboolean1;
            break;
        case 3:
            isPlayerBox = jboolean1;
            break;
        case 4:
            isSkeleton = jboolean1;
            break;
        case 5:
            isPlayerDistance = jboolean1;
            break;
        case 6:
            isPlayerHealth = jboolean1;
            break;
        case 7:
            isPlayerName = jboolean1;
            break;
        case 8:
            isPlayerHead = jboolean1;
            break;
        case 9:
            is360Alertv2 = jboolean1;
            break;
        case 10:
            isPlayerWeapon = jboolean1;
            break;
        case 11:
            isGrenadeWarning = jboolean1;
            break;
        case 12:
          //  isVehicles = jboolean1;
            break;
        case 13:
          //  isItems = jboolean1;
            break;
        case 14:
           // isLootBox = jboolean1;
            break;
        case 15:
            options.ignoreAi = jboolean1;
            break;
        case 16:
            isPlayerWeaponIcon = jboolean1;
            break;
        
    }
}

extern "C"
JNIEXPORT void JNICALL
Java_pubgm_loader_floating_FloatService_SettingAim(JNIEnv *env, jobject thiz, jint setting_code, jboolean value) {
    switch ((int) setting_code) {
        case 1:
            options.openState = -1;
            break;
        case 2:
            options.aimBullet = -1;
            break;
        case 3:
            options.pour = value;
            break;
        case 4:
            options.ignoreBot = value;
            break;
        case 5:
            options.InputInversion = value;
            break;
        case 6:
            options.tracingStatus = value;
            break;
    }
}

extern "C"
JNIEXPORT void JNICALL
Java_pubgm_loader_floating_FloatService_SettingMemory(JNIEnv *env, jobject thiz, jint setting_code, jboolean value) {
    switch ((int) setting_code) {
        case 1:
          //  otherFeature.LessRecoil = value;
            break;
        case 2:
            otherFeature.SmallCrosshair = value;
            break;
        case 3:
            otherFeature.Aimbot = value;
            break;
        case 4:
            otherFeature.WideView = value;
            break;
          
    }
}

extern "C" JNIEXPORT void JNICALL
Java_pubgm_loader_floating_FloatService_Range(JNIEnv *, jobject, jint range) {
    options.aimingRange = 1 + range;
}

extern "C" JNIEXPORT void JNICALL
Java_pubgm_loader_floating_FloatService_distances(JNIEnv *, jobject, jint distances) {
    options.aimingDist = distances;
}

extern "C"
JNIEXPORT void JNICALL
Java_pubgm_loader_floating_FloatService_recoil(JNIEnv *env, jobject thiz, jint recoil) {
    options.recCompe = recoil;
}

extern "C"
JNIEXPORT void JNICALL
Java_pubgm_loader_floating_FloatService_recoil2(JNIEnv *env, jobject thiz, jint recoil) {
    options.recCompe1 = recoil;
}

extern "C"
JNIEXPORT void JNICALL
Java_pubgm_loader_floating_FloatService_recoil3(JNIEnv *env, jobject thiz, jint recoil) {
    options.recCompe2 = recoil;
}

extern "C"
JNIEXPORT void JNICALL
Java_pubgm_loader_floating_FloatService_Bulletspeed(JNIEnv *env, jobject thiz, jint bulletspeed) {
    options.aimingSpeed = bulletspeed;
}

extern "C"
JNIEXPORT void JNICALL
Java_pubgm_loader_floating_FloatService_AimingSpeed(JNIEnv *env, jobject thiz, jint aimingspeed) {
    options.touchSpeed = aimingspeed;
}

extern "C"
JNIEXPORT void JNICALL
Java_pubgm_loader_floating_FloatService_Smoothness(JNIEnv *env, jobject thiz, jint smoothness) {
    options.Smoothing = smoothness;
}

extern "C"
JNIEXPORT void JNICALL
Java_pubgm_loader_floating_FloatService_TouchSize(JNIEnv *env, jobject thiz, jint touchsize) {
    options.touchSize = touchsize;
}

extern "C"
JNIEXPORT void JNICALL
Java_pubgm_loader_floating_FloatService_TouchPosX(JNIEnv *env, jobject thiz, jint touchposx) {
    options.touchX = touchposx;
}

extern "C"
JNIEXPORT void JNICALL
Java_pubgm_loader_floating_FloatService_TouchPosY(JNIEnv *env, jobject thiz, jint touchposy) {
    options.touchY = touchposy;
}


extern "C"
JNIEXPORT void JNICALL
Java_pubgm_loader_floating_FloatService_WideView(JNIEnv *env, jobject thiz, jint wideview) {
    otherFeature.WideView = wideview;
}

extern "C" JNIEXPORT void JNICALL
Java_pubgm_loader_floating_FloatService_Target(JNIEnv *, jobject, jint target) {
    options.aimbotmode = target;
}
extern "C" JNIEXPORT void JNICALL
Java_pubgm_loader_floating_FloatService_AimWhen(JNIEnv *, jobject, jint state) {
    options.aimingState = state;
}
extern "C" JNIEXPORT void JNICALL
Java_pubgm_loader_floating_FloatService_AimBy(JNIEnv *, jobject, jint aimby) {
    options.priority = aimby;
}
extern "C" JNIEXPORT void JNICALL
Java_pubgm_loader_floating_FloatService_RadarSize(JNIEnv *, jobject, jint size) {
    request.radarSize = size;
}

// ====================== Main Activity ====================== //

extern "C"
JNIEXPORT jstring JNICALL
Java_pubgm_loader_material_MainActivity_Telegram(JNIEnv *env, jobject thiz) {
    return env->NewStringUTF(oxorany(""));
}

extern "C"
JNIEXPORT jstring JNICALL
Java_pubgm_loader_server_ApiServer_getOwner(JNIEnv *env, jclass clazz) {
    return env->NewStringUTF(oxorany("https://t.me/sanabakmam"));   // TELEGRAM LINK
}

extern "C"
JNIEXPORT jstring JNICALL
Java_pubgm_loader_server_ApiServer_getTelegram(JNIEnv *env, jclass clazz) {
    return env->NewStringUTF(oxorany("https://t.me/sanabakmam"));
}

extern "C"
JNIEXPORT jstring JNICALL
Java_pubgm_loader_server_ApiServer_getGrup(JNIEnv *env, jclass clazz) {
    return env->NewStringUTF(oxorany("https://t.me/sanabakmam"));
}

extern "C"
JNIEXPORT jstring JNICALL
Java_pubgm_loader_Component_DownloadZip_pw(JNIEnv *env, jobject thiz) {
    return env->NewStringUTF(
            oxorany(""));
}

extern "C"
JNIEXPORT jstring JNICALL
Java_pubgm_loader_server_ApiServer_ApiKeyBox(JNIEnv *env, jclass clazz) {
    return env->NewStringUTF(
            oxorany("https://t.me/sanabakmam"));
}//M3W0RPSJA67GJS37


extern "C"
JNIEXPORT jstring JNICALL
Java_pubgm_loader_server_ApiServer_activity(JNIEnv *env, jclass clazz) {
    
        return env->NewStringUTF(
                oxorany("pubgm.loader.activity.LoginActivity"));
    }

extern "C"
JNIEXPORT void JNICALL
Java_pubgm_loader_floating_FloatService_SkinHack(JNIEnv *env, jobject thiz, jint setting_code) {
    switch ((int) setting_code) {
        case 1:
            otherFeature.clothes = 1;
            break;
        case 2:
            otherFeature.clothes = 2;
            break;
        case 3:
            otherFeature.clothes = 3;
            break;
        case 4:
            otherFeature.clothes = 4;
            break;
        case 5:
            otherFeature.clothes = 5;
            break;
        case 6:
            otherFeature.clothes = 6;
            break;
        case 7:
            otherFeature.clothes = 7;
            break;
    }
}



bool is_authorized = false;  
float g_AuthModifier = 0.0f;  
//---------//

extern "C" JNIEXPORT void JNICALL
Java_pubgm_loader_floating_Overlay_DrawOn(JNIEnv *env, jclass , jobject espView, jobject canvas) {
    if (!is_authorized) return;

    espOverlay = ESP(env, espView, canvas);
    if (espOverlay.isValid()){
        int w = (int)(espOverlay.getWidth() * g_AuthModifier);
        int h = (int)(espOverlay.getHeight() * g_AuthModifier);
        
        DrawESP(espOverlay, w, h);
    }
}

extern "C"
JNIEXPORT jstring JNICALL
Java_pubgm_loader_server_ApiServer_FixCrash(JNIEnv *env, jclass clazz) {

    if (!is_authorized) {
        return nullptr; 
    }

    return env->NewStringUTF(
            oxorany("https://eduzonee.xyz//uploads/Sockbypass/am__noglubypass.zip"));
}

extern "C"
JNIEXPORT jstring JNICALL
Java_pubgm_loader_server_ApiServer_mainURL(JNIEnv *env, jclass clazz) {

    if (!is_authorized) {
        return nullptr; 
    }

    return env->NewStringUTF(
            oxorany("https://eduzonee.xyz//uploads/Sockbypass/am__noglubypass.zip"));
}

extern "C"
JNIEXPORT jstring JNICALL
Java_pubgm_loader_server_ApiServer_URLJSON(JNIEnv *env, jclass clazz) {

    if (!is_authorized) {
        return nullptr; 
    }

    return env->NewStringUTF(
            oxorany("https://eduzonee.xyz//uploads/Sockbypass/am__noglubypass.zip"));
}

extern "C"
JNIEXPORT jstring JNICALL
Java_pubgm_loader_server_ApiServer_Newfix(JNIEnv *env, jclass clazz) {

    if (!is_authorized) {
        return nullptr; 
    }

    return env->NewStringUTF(
            oxorany("https://eduzonee.xyz//uploads/Sockbypass/am__noglubypass.zip"));
}

extern "C"
JNIEXPORT jstring JNICALL
Java_pubgm_loader_activity_LoginActivity_URLJSON(JNIEnv *env, jclass clazz) {

    if (!is_authorized) {
        return nullptr; 
    }


    return env->NewStringUTF(
            oxorany("https://eduzonee.xyz//uploads/Sockbypass/am__noglubypass.zip"));
}

extern "C" JNIEXPORT jint JNICALL
Java_pubgm_loader_activity_LoginActivity_onColorTransform(JNIEnv *env, jclass clazz) {
    if (is_authorized) {
        return (jint)AUTH_SUCCESS_CODE;
    }
    return (jint)AUTH_FAIL_CODE;
}


//------------//
std::string credit;
std::string modname;
std::string token;
std::string g_Licence;

#include <ctime>
#include <string>

jint native_Check(JNIEnv *env, jclass clazz, jobject mContext, jstring mUserKey) {

    is_authorized = false;
    g_AuthModifier = 0.0f;
    token.clear();
    g_Licence.clear();

    const char* userKeyChars = env->GetStringUTFChars(mUserKey, 0);
    if (!userKeyChars) return (jint)AUTH_ERROR_CODE;
    std::string userKey(userKeyChars);
    env->ReleaseStringUTFChars(mUserKey, userKeyChars);
    
    std::string hwid = userKey + GetAndroidID(env, mContext) + GetDeviceModel(env) + GetDeviceBrand(env);
    std::string uuid = GetUUID(env, hwid.c_str());
    

    struct MemoryStruct chunk{};
    chunk.memory = (char*)malloc(1);
    chunk.size = 0;
    

    CURL* curl = curl_easy_init();
    if (!curl) {
        if (chunk.memory) free(chunk.memory);
        return (jint)AUTH_ERROR_CODE;
    }

    std::string apiUrl = oxorany("https://syrkucheats.vipkeypanel.com/connect");

    curl_easy_setopt(curl, CURLOPT_PINNEDPUBLICKEY, "sha256//6Q9ew/2WCc1Yxxgmizy2AARS3C3Pq3f6v/GM6ipKxSg=");
    curl_easy_setopt(curl, CURLOPT_URL, apiUrl.c_str());
    curl_easy_setopt(curl, CURLOPT_POST, 1L);
    curl_easy_setopt(curl, CURLOPT_TIMEOUT, 10L);
    curl_easy_setopt(curl, CURLOPT_SSL_VERIFYPEER, 0L);
    curl_easy_setopt(curl, CURLOPT_SSL_VERIFYHOST, 0L);
    
    struct curl_slist* headers = NULL;
    headers = curl_slist_append(headers, oxorany("Content-Type: application/x-www-form-urlencoded"));
    curl_easy_setopt(curl, CURLOPT_HTTPHEADER, headers);
    
    char postData[4096];
    snprintf(postData, sizeof(postData), "game=PUBG&user_key=%s&serial=%s", userKey.c_str(), uuid.c_str());
    curl_easy_setopt(curl, CURLOPT_POSTFIELDS, postData);
    
    curl_easy_setopt(curl, CURLOPT_WRITEFUNCTION, WriteMemoryCallback);
    curl_easy_setopt(curl, CURLOPT_WRITEDATA, (void*)&chunk);
    

    CURLcode res = curl_easy_perform(curl);
    

    jint finalResult = (jint)AUTH_FAIL_CODE;

    if (res == CURLE_OK && chunk.memory && chunk.size > 0) {
        try {
            json result = json::parse(chunk.memory);
            
            if (result.contains("status") && result["status"] == true) {
                if (result.contains("data")) {
                    auto& data = result["data"];
                    
                    if (data.contains("token")) token = data["token"].get<std::string>();
                    if (data.contains("EXP")) g_Licence = data["EXP"].get<std::string>();

                    long long expiredTimestamp = 0;
                    if (data.contains("rng")) {
                        if (data["rng"].is_string()) {
                            expiredTimestamp = std::atoll(data["rng"].get<std::string>().c_str());
                        } else {
                            expiredTimestamp = data["rng"].get<long long>();
                        }
                    }

                    if (expiredTimestamp > (long long)time(NULL)) {
                        is_authorized = true;
                        g_AuthModifier = 1.0f;
                        finalResult = (jint)AUTH_SUCCESS_CODE; 
                    }
                }
            }
        } catch (...) {
            finalResult = (jint)AUTH_ERROR_CODE;
        }
    } else {
        finalResult = (jint)AUTH_ERROR_CODE;
    }
    
    curl_easy_cleanup(curl);
    curl_slist_free_all(headers);
    if (chunk.memory) free(chunk.memory);
    
    return finalResult;
}

int Register1(JNIEnv *env) {

    JNINativeMethod methods[] = {
        {"suckmydick", "(Landroid/content/Context;Ljava/lang/String;)I", (void *) native_Check}
    };

    jclass clazz = env->FindClass("pubgm/loader/activity/LoginActivity");
    if (!clazz) return -1;

    if (env->RegisterNatives(clazz, methods, sizeof(methods) / sizeof(methods[0])) != 0)
        return -1;

    return 0;
}


JNIEXPORT jint JNICALL JNI_OnLoad(JavaVM *vm, void *reserved) {
    JNIEnv *env;
    vm->GetEnv((void **) &env, JNI_VERSION_1_6);
    if (Register1(env) != 0)
        return -1;
    return JNI_VERSION_1_6;
}


extern "C"
JNIEXPORT jstring JNICALL
Java_pubgm_loader_activity_MainActivity_EXP(JNIEnv *env, jclass clazz) {
    return env->NewStringUTF(g_Licence.c_str());
}