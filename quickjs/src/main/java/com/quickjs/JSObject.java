package com.quickjs;

import java.util.Objects;

public class JSObject {
    private JSContext context;
    private int objectType;
    private long tagValue;
    private long pValue;
    private String jsonStr;

    /**
     * Create JSObject instance with value type, tag value and pointer value
     * @param context Current JSContext instance
     * @param tagValue JSValue tag value
     * @param pValue JSValue pointer value
     */
    public JSObject(JSContext context, int objectType, long tagValue, long pValue, String jsonStr){
        this.context = context;
        this.objectType = objectType;
        this.tagValue = tagValue;
        this.pValue = pValue;
        this.jsonStr = jsonStr;
        this.context.cacheObject(this);
    }

    /**
     * Get Object Type
     * @return object type
     */
    public int getObjectType() { return this.objectType; }

    /**
     * Get current JSContext
     * @return Current JSContext
     */
    public JSContext getContext() {
        return this.context;
    }

    /**
     * Get JSON String
     * @return JSON String
     */
    public String toJSONString() {
        return this.jsonStr;
    }

    /**
     * Whether JSObject type is function or not
     * @return True or false
     */
    public boolean isFunction() {
        return (this.objectType == JSTypes.TYPE_FUNCTION);
    }

    /**
     * Whether JSObject type is exception or not
     * @return True or false
     */
    public boolean isException() {
        return (this.objectType == JSTypes.TYPE_EXCEPTION);
    }

    /**
     * Whether JSObject type is java export or not
     * @return True or false
     */
    public boolean isExportObject() {
        return (this.objectType == JSTypes.TYPE_EXPORT);
    }

    /**
     * Whether JSObject type is json array or not
     * @return True or false
     */
    public Boolean isJSONArray() {
        return (this.objectType == JSTypes.TYPE_ARRAY);
    }

    /**
     * Whether JSObject type is json object or not
     * @return True or false
     */
    public Boolean isJSONObject() {
        return (this.objectType == JSTypes.TYPE_OBJECT);
    }

    /**
     * override equal function
     * @param o Object to be equalate
     * @return Equal or not
     */
    @Override
    public boolean equals(Object o) {
        if (this == o) {
            return true;
        }
        if (o == null || getClass() != o.getClass()) {
            return false;
        }

        JSObject jsObject = (JSObject) o;
        return (objectType == jsObject.objectType
                && tagValue == jsObject.tagValue
                && pValue == jsObject.pValue
                && jsonStr == jsObject.jsonStr);
    }

    /**
     * Override hash code method
     * @return Hash code
     */
    @Override
    public int hashCode() {
        return Objects.hash(objectType, tagValue, pValue, jsonStr);
    }

    /**
     * Create JSClass instance with Java instance
     * @param clazz Java class definition
     * @return JSObject instance
     */
    public native static JSObject makeClass(long context, JSClass clazz);

    /**
     * Create JSObject instance with java instance
     * @param context Current JSContext reference
     * @param object Java instance
     * @return JSObject instance
     */
    public native static JSObject makeObject(long context, Object object);

    /**
     * Create JSObject instance with function ID
     * @param context Current JSContext reference
     * @param function Java function handler
     * @return JSObject instance
     */
    public native static JSObject makeFunction(long context, JSFunctionHandler function);

    /**
     * Create JSObject instance with JSON string
     * @param context Current JSContext reference
     * @param jsonString JSON string
     * @return JSObject instance
     */
    public native static JSObject makeJSON(long context, String jsonString);

    /**
     * Set property with name and value of this instance
     * @param context Current JSContext reference
     * @param key Property name string
     * @param property Property value object
     */
    public native void setProperty(long context, String key, Object property);

    /**
     * Get property with name of this instance
     * @param context Current JSContext reference
     * @param key Property name string
     * @return Property value object
     */
    public native Object getProperty(long context, String key);

    /**
     * Get object at index
     * @param context Current JSContext reference
     * @param index Index value
     * @return Return value
     */
    public native Object getAtIndex(long context, int index);

    /**
     * Execute Javascript function with arguments
     * @param context Current JSContext reference
     * @param arguments Function arguments
     * @return Return value
     */
    public native Object execFunction(long context, Object... arguments);

    /**
     * Call Javascript function of name with arguments
     * @param context Current JSContext reference
     * @param name Function name
     * @param arguments Function arguments
     * @return Return value
     */
    public native Object invokeMethod(long context, String name, Object... arguments);

    /**
     * Get JSObject opaque value
     * @param context Current JSContext
     * @return Opaque data
     */
    public native Object getOpaque(long context);

    /**
     * Destroy current native JSValue
     * @param context Current JSContext reference
     */
    public native void destroy(long context);
}
