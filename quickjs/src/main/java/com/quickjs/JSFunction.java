package com.quickjs;

import org.jetbrains.annotations.Nullable;

import java.lang.reflect.Method;

public class JSFunction {
    @Nullable
    private String name;
    @Nullable
    private Method method;

    public JSFunction(Method method) {
        this.method = method;
        JSExport annotation = method.getAnnotation(JSExport.class);
        if (annotation == null) {
            return;
        }
        String name = annotation.value();
        if(name.length() == 0){
            name = method.getName();
        }
        this.name = name;
    }

    @androidx.annotation.Nullable
    public String getName() {
        return this.name;
    }

    @androidx.annotation.Nullable
    public Method getMethod() {
        return this.method;
    }
}
