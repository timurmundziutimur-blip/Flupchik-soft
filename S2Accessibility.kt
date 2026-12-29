package com.flupchik.soft

import android.accessibilityservice.AccessibilityService
import android.accessibilityservice.GestureDescription
import android.graphics.Path
import android.view.accessibility.AccessibilityEvent

class S2Accessibility : AccessibilityService() {
    companion object {
        var instance: S2Accessibility? = null
        var aimEnabled = true
        var fov = 120.0
        var smooth = 8.0
        var screenW = 0
        var screenH = 0
    }

    override fun onServiceConnected() { instance = this }
    override fun onAccessibilityEvent(event: AccessibilityEvent?) {}
    override fun onInterrupt() {}

    fun aimAt(cx: Float, cy: Float) {
        if (!aimEnabled) return
        val centerX = screenW / 2f
        val centerY = screenH / 2f
        val dx = cx - centerX
        val dy = cy - centerY

        val angle = Math.toDegrees(Math.atan2(dy.toDouble(), dx.toDouble()))
        if (Math.abs(angle) > fov) return

        val steps = smooth.toInt().coerceAtLeast(1)
        val path = Path()
        path.moveTo(centerX, centerY)
        for (i in 1..steps) {
            val t = i.toFloat() / steps
            path.lineTo(centerX + dx * t, centerY + dy * t)
        }

        val stroke = GestureDescription.StrokeDescription(path, 0, 50L)
        val gesture = GestureDescription.Builder().addStroke(stroke).build()
        dispatchGesture(gesture, null, null)
    }
}
