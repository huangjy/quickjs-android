package com.android.example
import android.app.Application

class MyApplication : Application() {
    override fun onCreate() {
        super.onCreate()
    }

    companion object {
        init {
            System.loadLibrary("quickjs")
        }
    }
}