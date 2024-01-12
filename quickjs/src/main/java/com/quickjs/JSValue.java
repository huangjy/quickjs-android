package com.quickjs;
import android.text.TextUtils;

import org.json.JSONException;
import java.util.Objects;

public class JSValue {
    private JSContext context;
    private int valueType;
    private int intValue;
    private boolean boolValue;
    private double doubleValue;
    private String stringValue;
    private JSObject objValue;

    /**
     * Create JSValue instance with value
     * @param context JSContext instance
     * @param object Java object instance
     */
    public JSValue(JSContext context, Object object){
        this.context = context;
        if(JSUtility.jsIntegerType(object.getClass())) {
            this.valueType = JSTypes.TYPE_INTEGER;
            this.intValue = (int)object;
        } else if(JSUtility.jsBooleanType(object.getClass())) {
            this.valueType = JSTypes.TYPE_BOOLEAN;
            this.boolValue = (boolean)object;
        } else if(JSUtility.jsDecimalType(object.getClass())) {
            this.valueType = JSTypes.TYPE_DOUBLE;
            this.doubleValue = (double)object;
        } else if(JSUtility.jsStringType(object.getClass())) {
            this.valueType = JSTypes.TYPE_STRING;
            this.stringValue = (String) object;
        } else if(JSUtility.jsObjectType(object.getClass())){
            this.valueType = ((JSObject)object).getObjectType();
            this.objValue = (JSObject)object;
        } else {
            this.valueType = JSTypes.TYPE_OBJECT;
            this.objValue = (JSObject)JSUtility.convert2JSObject(context, object);
        }
    }

    /**
     * Get inner object of JSValue instance
     * @return Inner object
     */
    public Object objectValue() {
        if(this.valueType == JSTypes.TYPE_UNDEFINED || this.valueType == JSTypes.TYPE_NULL) {
            return null;
        } else if(this.valueType == JSTypes.TYPE_INTEGER) {
            return this.intValue;
        } else if(this.valueType == JSTypes.TYPE_DOUBLE) {
            return this.doubleValue;
        } else if(this.valueType == JSTypes.TYPE_BOOLEAN) {
            return this.boolValue;
        } else if(this.valueType == JSTypes.TYPE_STRING) {
            return this.stringValue;
        } else if(this.valueType == JSTypes.TYPE_EXPORT){
            long contextRef = this.context.getContextRef();
            return this.objValue.getOpaque(contextRef);
        } else {
            return this;
        }
    }

    /**
     * Get JSContext of this instance
     * @return JSContext instance
     */
    public JSContext getContext() {
        return this.context;
    }

    /**
     * Whether JSObject type is function or not
     * @return True or false
     */
    public Boolean isFunction() {
        if(this.objValue == null){
            return false;
        }
        return this.objValue.isFunction();
    }

    /**
     * Whether JSObject type is exception or not
     * @return True or false
     */
    public Boolean isException() {
        if(this.objValue == null){
            return false;
        }
        return this.objValue.isException();
    }

    /**
     * Whether JSObject type is json array or not
     * @return True or false
     */
    public Boolean isJSONArray() {
        if(this.objValue == null){
            return false;
        }
        return this.objValue.isJSONArray();
    }

    /**
     * Whether JSObject type is json object or not
     * @return True or false
     */
    public Boolean isJSONObject() {
        if(this.objValue == null){
            return false;
        }
        return this.objValue.isJSONObject();
    }

    /**
     * Whether JSObject type is export object or not
     * @return True or false
     */
    public boolean isExportObject() {
        if(this.objValue == null){
            return false;
        }
        return this.objValue.isExportObject();
    }

    /**
     * Set object as javascript property JSValue instance
     * @param name Javascript property name
     * @param object Java object to be sot
     */
    public void setObject(String name, Object object) {
        if(name == null || TextUtils.isEmpty(name)){
            return;
        }
        long contextRef = this.context.getContextRef();
        Object value = JSUtility.convert2JSObject(this.context, object);
        this.objValue.setProperty(contextRef, name, value);
    }

    /**
     * Get object at index from JSValue instance
     * @param index Index value
     * @return Java object at index
     */
    public Object getObject(int index) {
        if(index < 0 || this.objValue == null){
            return null;
        }
        if(!this.objValue.isJSONArray()) {
            return null;
        }
        long contextRef = this.context.getContextRef();
        Object result = this.objValue.getAtIndex(contextRef, index);
        return JSUtility.convert2JavaObject(this.context, result, Object.class);
    }

    /**
     * Get object as javascript property from JSValue instance
     * @param name Javascript property name
     * @return Java object as as javascript property
     */
    public Object getObject(String name) {
        if(name == null || TextUtils.isEmpty(name)){
            return null;
        }
        long contextRef = this.context.getContextRef();
        Object result = this.objValue.getProperty(contextRef, name);
        return JSUtility.convert2JavaObject(this.context, result, Object.class);
    }

    public JSValue getJSValue(String name) {
        if(name == null || TextUtils.isEmpty(name)){
            return null;
        }
        long contextRef = this.context.getContextRef();
        Object result = this.objValue.getProperty(contextRef, name);
        return new JSValue(this.context, result);
    }

    /**
     * Call Javascript function with arguments
     * @param arguments Javascript function arguments
     * @return Function execute result
     */
    public Object callAsFunction(Object... arguments) {
        if(this.objValue == null){
            return null;
        }
        Object[] valArgs = new Object[arguments.length];
        for (int i = 0; i < arguments.length; i++){
            valArgs[i] = JSUtility.convert2JSObject(this.context, arguments[i]);
        }
        long contextRef = this.context.getContextRef();
        Object result = this.objValue.execFunction(contextRef, valArgs);
        return JSUtility.convert2JavaObject(this.context, result, Object.class);
    }

    /**
     * Invoke Javascript method with name and arguments
     * @param name Javascript method name string
     * @param arguments Javascript method arguments
     * @return Javascript method execute result
     */
    public Object invokeMethod(String name, Object... arguments) {
        if(this.objValue == null || TextUtils.isEmpty(name)){
            return null;
        }
        long contextRef = this.context.getContextRef();
        Object[] valArgs = new Object[arguments.length];
        for (int i = 0; i < arguments.length; i++){
            valArgs[i] = JSUtility.convert2JSObject(this.context, arguments[i]);
        }
        Object result = this.objValue.invokeMethod(contextRef, name, valArgs);
        return JSUtility.convert2JavaObject(this.context, result, Object.class);
    }

    /**
     * Convert to int value
     * @return Int value
     */
    public int integerValue() {
        return this.intValue;
    }

    /**
     * Convert to long value
     * @return Long value
     */
    public long longValue() {
        return this.intValue;
    }

    /**
     * Convert to boolean value
     * @return Boolean value
     */
    public boolean booleanValue() {
        return this.boolValue;
    }


    /**
     * Convert to float value
     * @return Float value
     */
    public float floatValue() {
        return (float)this.doubleValue;
    }

    /**
     * Convert to double value
     * @return Double value
     */
    public double doubleValue() {
        return this.doubleValue;
    }

    /**
     * Convert to string
     * @return String
     */
    public String stringValue() {
        return this.stringValue;
    }

    /**
     * Convert to json object
     * @return json object
     */
    public org.json.JSONObject toJSONObject() {
        if(!this.isJSONObject()){
            return null;
        }
        String jsonString = this.objValue.toJSONString();
        try {
            return new org.json.JSONObject(jsonString);
        } catch (JSONException e) {
            e.printStackTrace();
        }
        return null;
    }

    /**
     * Convert to json array
     * @return json array
     */
    public org.json.JSONArray toJSONArray() {
        if(!this.isJSONArray()){
            return null;
        }
        JSObject jsObject = (JSObject) this.objValue;
        String jsonString = jsObject.toJSONString();
        try {
            return new org.json.JSONArray(jsonString);
        } catch (JSONException e) {
            e.printStackTrace();
        }
        return null;
    }


    /**
     * Convert to JSObject instance
     * @return JSObject instance
     */
    public JSObject toJSObject() {
        return this.objValue;
    }


    /**
     * Convert to exception
     * @return Exception instance
     */
    public Exception toException() {
        if(!this.isException()){
            return null;
        }
        String message = this.objValue.toJSONString();
        return new Exception(message);
    }

    /**
     * override equal function
     * @param o Object to be equalate
     * @return True or false
     */
    @Override
    public boolean equals(Object o) {
        if (this == o) return true;
        if (o == null || getClass() != o.getClass()) return false;
        JSValue jsValue = (JSValue) o;
        return (intValue == jsValue.intValue
                && boolValue == jsValue.boolValue
                && Double.compare(jsValue.doubleValue, doubleValue) == 0
                && stringValue == jsValue.stringValue
                && (objValue.equals(jsValue.objValue)));
    }

    /**
     * Override hash code method
     * @return Hash code
     */
    @Override
    public int hashCode() {
        return Objects.hash(context, intValue, boolValue, doubleValue, stringValue, objValue);
    }

    /**
     * Release object of JSContext
     */
    public void release() {
        if(this.objValue == null) {
            return;
        }
        this.objValue.destroy(this.context.getContextRef());
    }
}
