package com.flupchik.soft

import android.graphics.Bitmap

object NativeBridge {
    init { System.loadLibrary("flupchik_soft") }

    external fun setThresholds(
        hMin: Double, hMax: Double,
        sMin: Double, sMax: Double,
        vMin: Double, vMax: Double,
        minArea: Double
    )

    external fun findTarget(bitmap: Bitmap): FloatArray?
}
