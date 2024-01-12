package com.quickjs;

import org.jetbrains.annotations.Nullable;

public class JSUtility {
    public static boolean jsIntegerType(Class clazz) {
        return (clazz == Integer.class || clazz == int.class ||
                clazz == Long.class || clazz == long.class);
    }

    public static boolean jsBooleanType(Class clazz) {
        return (clazz == Boolean.class || clazz == boolean.class);
    }

    public static boolean jsDecimalType(Class clazz) {
        return (clazz == Float.class || clazz == float.class ||
                clazz == Double.class || clazz == double.class);
    }

    public static boolean jsStringType(Class clazz) {
        return (clazz == String.class);
    }

    public static boolean jsObjectType(Class clazz) {
        return (clazz == JSObject.class);
    }

    public static boolean jsBasicType(Class clazz) {
        return (jsIntegerType(clazz) ||
                jsBooleanType(clazz) ||
                jsDecimalType(clazz) ||
                jsStringType(clazz));
    }

    public static Object convert2JavaObject(JSContext context, Object object, Class clazz) {
        if(object == null){
            return null;
        }
        JSValue value = new JSValue(context, object);
        if(clazz == JSValue.class) {
            return value;
        } else if(clazz == org.json.JSONObject.class) {
            return value.toJSONObject();
        } else if(clazz == org.json.JSONArray.class) {
            return value.toJSONArray();
        } else if(clazz == Integer.class || clazz == int.class){
            return value.integerValue();
        } else if(clazz == Long.class || clazz == long.class){
            return value.longValue();
        } else if(clazz == Boolean.class || clazz == boolean.class){
            return value.booleanValue();
        } else if(clazz == Float.class || clazz == float.class){
            return value.floatValue();
        } else if(clazz == Double.class || clazz == double.class){
            return value.doubleValue();
        } else if(clazz == String.class){
            return value.stringValue();
        } else {
            return value.objectValue();
        }
    }

    @Nullable
    public static Object convert2JSObject(JSContext context, Object object) {
        if(object == null) {
            return null;
        } else if(JSUtility.jsBasicType(object.getClass())){
            return object;
        } else if(object instanceof JSObject){
            return object;
        } else if(object instanceof JSValue){
            return ((JSValue)object).toJSObject();
        } else if(object instanceof org.json.JSONArray){
            String jsonString = ((org.json.JSONArray)object).toString();
            return JSObject.makeJSON(context.getContextRef(), jsonString);
        } else if(object instanceof org.json.JSONObject){
            String jsonString = ((org.json.JSONObject)object).toString();
            return JSObject.makeJSON(context.getContextRef(), jsonString);
        } else if(object instanceof JSFunctionHandler){
            long contextRef = context.getContextRef();
            return JSObject.makeFunction(contextRef, (JSFunctionHandler)object);
        } else if(object instanceof JSClass) {
            long contextRef = context.getContextRef();
            return JSObject.makeClass(contextRef, (JSClass)object);
        } else {
            return context.fetchObjectValue(object);
        }
    }
}
