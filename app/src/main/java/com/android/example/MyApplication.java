package com.android.example;

import android.app.Application;

public class MyApplication extends Application {
    static {
        System.loadLibrary("quickjs");
    }
    @Override
    public void onCreate() {
        super.onCreate();
    }
}
