package com.quickjs;

import android.text.TextUtils;

import java.util.Collections;
import java.util.HashMap;
import java.util.Map;

public class JSCache {
    private Map<String, JSClass> classRegistry = Collections.synchronizedMap(new HashMap<>());
    private static JSCache instance = new JSCache();

    private JSCache() { }

    public static JSCache getInstance() {
        return instance;
    }


    private JSClass getJSClass(String className) {
        if(TextUtils.isEmpty(className)) {
            return null;
        }
        return this.classRegistry.get(className);
    }

    private void putJSClass(String className, JSClass jsClass) {
        if(TextUtils.isEmpty(className) || jsClass == null) {
            return;
        }
        this.classRegistry.put(className, jsClass);
    }

    public static JSClass fetchJSClass(Class clazz) {
        if(clazz == null) {
            return null;
        }
        String className = clazz.getSimpleName();
        if(TextUtils.isEmpty(className)){
            return null;
        }

        JSClass jsClass = getInstance().getJSClass(className);
        if(jsClass == null){
            jsClass = new JSClass(clazz);
            getInstance().putJSClass(className, jsClass);
        }

        return jsClass;
    }
}
