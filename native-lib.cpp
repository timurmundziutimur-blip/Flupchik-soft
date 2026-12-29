// native-lib.cpp — OpenCV HSV-маска + поиск контура + расчёт точки
#include <jni.h>
#include <android/log.h>
#include <android/bitmap.h>
#include <opencv2/opencv.hpp>
#include <opencv2/core.hpp>
#include <opencv2/imgproc.hpp>
#include <vector>

#define LOG_TAG "Flupchik"
#define LOGI(...) __android_log_print(ANDROID_LOG_INFO, LOG_TAG, __VA_ARGS__)
#define LOGE(...) __android_log_print(ANDROID_LOG_ERROR, LOG_TAG, __VA_ARGS__)

static double g_hMin = 0.0;
static double g_hMax = 20.0;
static double g_sMin = 120.0;
static double g_sMax = 255.0;
static double g_vMin = 70.0;
static double g_vMax = 255.0;
static double g_minArea = 1500.0;

extern "C" JNIEXPORT void JNICALL
Java_com_flupchik_soft_NativeBridge_setThresholds(
    JNIEnv*, jobject,
    jdouble hMin, jdouble hMax,
    jdouble sMin, jdouble sMax,
    jdouble vMin, jdouble vMax,
    jdouble minArea
) {
    g_hMin = hMin; g_hMax = hMax;
    g_sMin = sMin; g_sMax = sMax;
    g_vMin = vMin; g_vMax = vMax;
    g_minArea = minArea;
}

extern "C" JNIEXPORT jfloatArray JNICALL
Java_com_flupchik_soft_NativeBridge_findTarget(
    JNIEnv* env, jobject, jobject bitmap
) {
    AndroidBitmapInfo info;
    void* pixels = nullptr;

    if (AndroidBitmap_getInfo(env, bitmap, &info) < 0) return nullptr;
    if (info.format != ANDROID_BITMAP_FORMAT_RGBA_8888) return nullptr;
    if (AndroidBitmap_lockPixels(env, bitmap, &pixels) < 0) return nullptr;

    cv::Mat rgba(info.height, info.width, CV_8UC4, pixels);
    cv::Mat rgb;
    cv::cvtColor(rgba, rgb, cv::COLOR_RGBA2RGB);

    cv::Mat hsv;
    cv::cvtColor(rgb, hsv, cv::COLOR_RGB2HSV);

    cv::Mat mask;
    cv::inRange(hsv,
        cv::Scalar(g_hMin, g_sMin, g_vMin),
        cv::Scalar(g_hMax, g_sMax, g_vMax),
        mask);

    std::vector<std::vector<cv::Point>> contours;
    cv::findContours(mask, contours, cv::RETR_EXTERNAL, cv::CHAIN_APPROX_SIMPLE);

    double bestArea = 0.0;
    cv::Point bestPoint(-1, -1);
    for (const auto& c : contours) {
        double area = cv::contourArea(c);
        if (area < g_minArea) continue;
        if (area > bestArea) {
            bestArea = area;
            cv::Rect r = cv::boundingRect(c);
            bestPoint = cv::Point(r.x + r.width / 2, r.y + r.height / 2);
        }
    }

    AndroidBitmap_unlockPixels(env, bitmap);

    jfloatArray result = env->NewFloatArray(2);
    jfloat coords[2] = { (jfloat)bestPoint.x, (jfloat)bestPoint.y };
    env->SetFloatArrayRegion(result, 0, 2, coords);
    return result;
}
