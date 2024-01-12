package com.android.example.export
import android.util.Log
import com.quickjs.JSExport
class Test {
    @JSExport("sayHello")
    open fun sayHelloImpl(string: String) {
        Log.d("Example", "----$string")
    }
}