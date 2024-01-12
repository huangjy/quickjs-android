package com.android.example.export;

import android.util.Log;

import com.quickjs.JSExport;

public class TestClass {
    @JSExport("sayHello")
    public void sayHelloImpl(String string) {
        Log.d("Example", "----" + string);
    }
}
