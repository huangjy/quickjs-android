package com.quickjs;

import android.text.TextUtils;
import android.util.Log;

import java.lang.reflect.Constructor;
import java.lang.reflect.Field;
import java.lang.reflect.Method;
import java.util.LinkedHashMap;
import java.util.Map;

public class JSClass {
    // don't delete, used in C++
    private String name;
    private Class clazz;
    private Constructor constructor;
    private Map<String, JSFunction> functions;
    private Map<String, JSProperty> properties;

    public JSClass(Class clazz) {
        this.clazz = clazz;
        this.name = clazz.getSimpleName();
        this.loadConstructors();
        this.loadExportFields();
        this.loadExportFunctions();
    }

    /**
     * Load constructor of current class
     */
    private void loadConstructors() {
        Constructor[] constructors = this.clazz.getConstructors();
        for(Constructor constructor : constructors){
            if(constructor.isAnnotationPresent(JSExport.class)) {
                this.constructor = constructor;
                break;
            }
        }
        if(this.constructor == null){
            Log.e("QuickJS","No public constructor of class " + this.clazz.getSimpleName());
        }
    }

    /**
     * Load all JSExport fields of current class
     */
    private void loadExportFields() {
        this.properties = new LinkedHashMap<>();

        Class clazz = this.clazz;
        while (clazz != Object.class) {
            this.loadClassFields(clazz);
            clazz = clazz.getSuperclass();
        }
    }

    /**
     * Load class fields
     * @param clazz Java class
     */
    private void loadClassFields(Class clazz) {
        if(clazz == null || clazz == Object.class) {
            return;
        }

        Field[] fields = clazz.getDeclaredFields();
        for(Field field : fields){
            if(field.isAnnotationPresent(JSExport.class)){
                JSProperty property = new JSProperty(field);
                this.properties.put(property.getName(), property);
            }
        }
    }

    /**
     * Load all JSExport methods of current class
     */
    public void loadExportFunctions() {
        this.functions = new LinkedHashMap<>();

        Class clazz = this.clazz;
        while (clazz != Object.class) {
            this.loadClassFunctions(clazz);
            clazz = clazz.getSuperclass();
        }
    }


    private void loadClassFunctions(Class clazz) {
        if(clazz == null || clazz == Object.class) {
            return;
        }

        Method[] methods = clazz.getDeclaredMethods();
        for(Method method : methods){
            if(method.isAnnotationPresent(JSExport.class)){
                JSFunction function = new JSFunction(method);
                this.functions.put(function.getName(), function);
            }
        }
    }

    /**
     * Get super class name which will be used in C++
     * @return Super class name
     */
    public String getSuperClassName() {
        Class superClass = this.clazz.getSuperclass();
        if(superClass == Object.class){
            return null;
        }
        return superClass.getSimpleName();
    }

    /**
     * Get all JSExport fields which will be used in C++
     * @return JSExport fields array of JSProperty type
     */
    private JSProperty[] getExportFields() {
        int size = this.properties.values().size();
        JSProperty[] properties = new JSProperty[size];
        return this.properties.values().toArray(properties);
    }

    /**
     * Get all JSExport methods which will be used in C++
     * @return JSExport methods array of JSFunction type
     */
    private JSFunction[] getExportFunctions() {
        int size = this.functions.values().size();
        JSFunction[] functions = new JSFunction[size];
        return this.functions.values().toArray(functions);
    }

    /**
     * Create instance of current class
     * @param context JSContext instance
     * @param className Class name
     * @param arguments Constructor arguments
     * @return Current class instance
     */
    public Object newInstance(JSContext context, String className, Object[] arguments) {
        if(this.clazz == null || TextUtils.isEmpty(className)){
            return null;
        }

        Object result = null;
        try {
            if(this.constructor == null){
                return this.clazz.newInstance();
            }
            Class[] paramTypes = this.constructor.getParameterTypes();
            if(paramTypes.length <= 0){
                return this.clazz.newInstance();
            }
            Object[] valArgs = getMatchArguments(context, arguments, paramTypes);
            result = this.constructor.newInstance(valArgs);
        } catch (Exception e) {
            e.printStackTrace();
        }
        return result;
    }

    /**
     * Convert arguments to given argument types object array
     * @param context JSContext instance
     * @param arguments Constructor arguments
     * @param argTypes Given arguments types
     * @return Object array has been converted
     */
    private Object[] getMatchArguments(JSContext context, Object[] arguments, Class[] argTypes) {
        int typeIndex = 0, argIndex = 0;
        Object[] valArgs = new Object[argTypes.length];

        for(Class argType : argTypes){
            if(argType.isArray()) {
                if(argType.getComponentType() == JSValue.class){
                    JSValue[] lastParam = new JSValue[argTypes.length - argIndex];
                    for(int j = 0; j < argTypes.length - argIndex; j++){
                        if(argIndex + j < arguments.length){
                            lastParam[j] = new JSValue(context, arguments[argIndex + j]);
                        } else {
                            lastParam[j] = null;
                        }
                    }
                    valArgs[typeIndex] = lastParam;
                } else {
                    Object[] lastParam = new Object[argTypes.length - argIndex];
                    for(int j = 0; j < argTypes.length - argIndex; j++){
                        Object object = argIndex + j < arguments.length ? arguments[argIndex + j] : null;
                        lastParam[j] = JSUtility.convert2JavaObject(context, object, argType);
                    }
                    valArgs[typeIndex] = lastParam;
                } break;
            } else {
                if(argType == JSValue.class) {
                    Object object = argIndex < arguments.length ? arguments[argIndex] : null;
                    if (object == null) {
                        valArgs[typeIndex] = null;
                    } else {
                        valArgs[typeIndex] = new JSValue(context, object);
                    }
                    argIndex ++;
                } else {
                    Object object = argIndex < arguments.length ? arguments[argIndex] : null;
                    valArgs[typeIndex] = JSUtility.convert2JavaObject(context, object, argType);
                    argIndex++;
                } typeIndex ++;
            }
        } return valArgs;
    }


    /**
     * Get Java object field value
     * @param context JSContext instance
     * @param target Java object
     * @param propName Field name
     * @return Java object field value
     */
    public Object getFieldValue(JSContext context, Object target, String propName) {
        if(target == null || TextUtils.isEmpty(propName)){
            return null;
        }
        JSProperty property = this.properties.get(propName);
        if(property == null){
            return null;
        }
        Field field = property.getField();
        if(field == null){
            return null;
        }
        Object result = null; Method method = null;
        try {
            String funcName = "get" + capitalFieldName(field);
            method = this.clazz.getMethod(funcName);
        } catch (Exception e) {
            // ignore no get method
        }

        try {
            if (method == null) {
                result = field.get(target);
            } else {
                result = method.invoke(target);
            }
        } catch (Throwable e) {
            e.printStackTrace();
        }

        return result;
    }

    /**
     * Set value to java object field
     * @param context JSContext instance
     * @param target Java object
     * @param propName Field name
     * @param object Value to be set
     */
    public void setFieldValue(JSContext context, Object target, String propName, Object object) {
        if(target == null || TextUtils.isEmpty(propName)){
            return;
        }
        JSProperty property = this.properties.get(propName);
        if(property == null){
            return;
        }

        Field field = property.getField();
        if(field == null){
            return;
        }

        Method method = null;
        try {
            String funcName = "set" + capitalFieldName(field);
            method = this.clazz.getMethod(funcName, field.getType());
        } catch (Exception e) {
            // ignore no set method
        }

        try {
            Object value = JSUtility.convert2JavaObject(context, object, field.getType());
            if(method == null) {
                field.set(target, value);
            } else {
                method.invoke(target, value);
            }
        } catch (Exception e) {
            e.printStackTrace();
        }
    }


    /**
     * Call function of Java object with function name and arguments
     * @param context JSContext instance
     * @param target Java object
     * @param funcName Function name to be invoked
     * @param arguments Function arguments
     * @return Return value of function
     */
    public Object callFunction(JSContext context, Object target, String funcName, Object[] arguments) {
        if(target == null || TextUtils.isEmpty(funcName)){
            return null;
        }

        JSFunction function = this.functions.get(funcName);
        if(function == null){
            return null;
        }
        Method method = function.getMethod();
        if(method == null){
            return null;
        }
        Object result = null;
        try {
            Class[] paramTypes = method.getParameterTypes();
            Object[] valArgs = getMatchArguments(context, arguments, paramTypes);
            result = method.invoke(target, valArgs);
        } catch (Exception e) {
            e.printStackTrace();
        }
        // 针对无返回值的函数调用，直接返回 null 即可
        if (method.getReturnType() == Void.TYPE) {
            return null;
        }
        return result;
    }

    /**
     * Convert first Character of property name to be capital
     * @param field Class field
     * @return Property name with first character is capital
     */
    private String capitalFieldName(Field field) {
        if(field == null){
            return "";
        }
        String name = field.getName();
        if(TextUtils.isEmpty(name)){
            return "";
        }
        char[] cs=name.toCharArray();
        cs[0]-=32;
        return String.valueOf(cs);
    }
}
