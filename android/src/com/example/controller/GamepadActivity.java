package com.example.controller;

import android.view.InputDevice;
import android.view.MotionEvent;
import org.qtproject.qt.android.bindings.QtActivity;

public class GamepadActivity extends QtActivity {
    private static native void nativeAxis(float x, float y);

    @Override
    public boolean dispatchGenericMotionEvent(MotionEvent ev) {
        if ((ev.getSource() & InputDevice.SOURCE_JOYSTICK) == InputDevice.SOURCE_JOYSTICK
                && ev.getAction() == MotionEvent.ACTION_MOVE) {
            nativeAxis(ev.getAxisValue(MotionEvent.AXIS_X),
                       ev.getAxisValue(MotionEvent.AXIS_Y));
            return true;
        }
        return super.dispatchGenericMotionEvent(ev);
    }
}