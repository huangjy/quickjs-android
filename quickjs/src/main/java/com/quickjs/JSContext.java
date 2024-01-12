package com.quickjs;

import android.text.TextUtils;

import java.util.ArrayList;
import java.util.HashMap;
import java.util.List;
import java.util.Map;

public class JSContext {
    private long contextRef;
    private JSRuntime jsRuntime;
    private Map<Object, JSObject> objValues = new HashMap<>();
    private List<JSObject> cacheObjs = new ArrayList<>();
    private Map<String, JSClass> classRegistry = new HashMap<>();
    private JSValue globalObject;
    private JSExceptionHandler jsExceptionHandler;
    private static JSContext currentContext;

    public JSContext(JSRuntime jsRuntime) {
        this.jsRuntime = jsRuntime;
        long runtimeRef = jsRuntime.getRuntimeRef();
        this.contextRef = create(runtimeRef);
        jsRuntime.storeContext(this);
    }

    /**
     * Get current running JSContext
     * @return Current running JSContext
     */
    public static JSContext currentContext() {
        return currentContext;
    }

    /**
     * Get current JSContext instance
     * @return Current JSContext instance
     */
    public long getContextRef() {
        return this.contextRef;
    }

    /**
     * Release current JSContext
     */
    public void release() {
        if(this.jsRuntime == null){
            return;
        }

        // release all values
        this.clearCacheObject();
        this.objValues.clear();

        // remove jscontext
        this.jsRuntime.removeContext(this);

        // destroy jscontext
        this.destroy(this.contextRef);
        this.contextRef = 0;

        // release jsruntime
        this.jsRuntime.syncGarbageCollection();
        this.jsRuntime = null;
    }

    /**
     * Cache JSObject instance
     * @param object
     */
    public void cacheObject(JSObject object){
        if(object == null)
            return;
        this.cacheObjs.add(object);
    }

    /**
     * Clear cache object
     */
    public void clearCacheObject() {
        if(this.cacheObjs.isEmpty()){
            return;
        }
        JSObject[] values = new JSObject[this.cacheObjs.size()];
        values = (JSObject[]) this.cacheObjs.toArray(values);
        this.clearAllValues(contextRef, values);
        this.cacheObjs.clear();
    }

    /**
     * Get JSRuntime placeholder instance
     * @return
     */
    public JSRuntime getRuntime() {
        return jsRuntime;
    }

    /**
     * Register JSClass with name
     * @param name Javascript class name
     * @param clazz Java class
     */
    public void registerClass(String name, Class clazz) {
        if(TextUtils.isEmpty(name) || clazz == null){
            return;
        }

        JSClass jsClass = JSCache.fetchJSClass(clazz);
        if(jsClass == null) {
            return;
        }
        
        String className = clazz.getSimpleName();
        if(this.classRegistry.containsKey(className)){
            return;
        }
        this.classRegistry.put(className, jsClass);

        // register super class
        Class superClass = clazz.getSuperclass();
        while(superClass != Object.class){
            String superClassName = superClass.getSimpleName();
            this.registerClass(superClassName, superClass);
            superClass = superClass.getSuperclass();
        }

        this.getGlobalObject().setObject(name, jsClass);
    }

    /**
     * Fetch JSObject instance with value
     * @param object Java object instance
     * @return JSObject instance
     */
    public JSObject fetchObjectValue(Object object) {
        if(object == null) {
            return null;
        }
        JSObject result = this.objValues.get(object);
        if(result != null){
            return result;
        }
        // register jsclass if it isn't register
        String className = object.getClass().getSimpleName();
        if(!this.classRegistry.containsKey(className)){
            this.registerClass(className, object.getClass());
        }

        // create object instance
        long contextRef = this.getContextRef();
        result = JSObject.makeObject(contextRef, object);
        this.objValues.put(object, result);

        return result;
    }

    /**
     * Register JSFunction with name
     * @param name Javascript function name
     * @param function Java function implementation
     */
    public void registFunction(String name, JSFunctionHandler function){
        if(TextUtils.isEmpty(name) || function == null){
            return;
        }
        this.getGlobalObject().setObject(name, function);
    }

    /**
     * Invoke global object method
     * @param name Function name
     * @param args Function arguments
     */
    public Object invokeMethod(String name, Object... args) {
        if(TextUtils.isEmpty(name)){
            return null;
        }
        return this.getGlobalObject().invokeMethod(name, args);
    }

    /**
     * Export object to current JSContext
     * @param name Property name of Javascript
     * @param object Java object to be exported
     */
    public void setProperty(String name, Object object) {
        if(TextUtils.isEmpty(name) || object == null){
            return;
        }
        this.getGlobalObject().setObject(name, object);
    }

    /**
     * Get property value of current JSContext
     * @param name Property name of Javascript
     * @return Property value instance
     */
    public Object getProperty(String name) {
        if(TextUtils.isEmpty(name)){
            return null;
        }
        return this.getGlobalObject().getObject(name);
    }

    /**
     * Evaluate javascript script string with source url
     * @param script Javascript script string
     * @param sourceURL Source file url name
     * @return Evaluate result
     */
    public Object evaluateScript(String script, String sourceURL) {
        if(script == null || TextUtils.isEmpty(script)) {
            return null;
        }
        sourceURL = TextUtils.isEmpty(sourceURL) ? "" : sourceURL;
        Object result = this.evaluate(this.contextRef, script, sourceURL);
        return JSUtility.convert2JavaObject(this, result, Object.class);
    }

    /**
     * Evaluate javascript script binary with source url
     * @param script Javascript script string
     * @param sourceURL Source file url name
     * @return Evaluate result
     */
    public Object evaluateScriptBinary(byte[] script, String sourceURL) {
        if(script == null) {
            return null;
        }
        sourceURL = TextUtils.isEmpty(sourceURL) ? "" : sourceURL;
        Object result = this.evaluateBinary(this.contextRef, script, sourceURL);
        return JSUtility.convert2JavaObject(this, result, Object.class);
    }

    /**
     * Compile javascript script string with source url
     * @param script Javascript script string
     * @param sourceURL Source file url name
     * @return Compile result
     */
    public byte[] compileScript(String script, String sourceURL) {
        if(script == null || TextUtils.isEmpty(script)) {
            return null;
        }
        sourceURL = TextUtils.isEmpty(sourceURL) ? "" : sourceURL;
        return this.compile(this.contextRef, script, sourceURL);
    }

    /**
     * Register javascript exception handler
     * @param handler Javascript exception handler
     */
    public void registerJSExceptionHandler(JSExceptionHandler handler) {
        if(handler == null){
            return;
        }
        this.jsExceptionHandler = handler;
    }

    /**
     * Get arguments description
     * @param arguments
     * @return
     */
    private String getPrintParams(Object[] arguments) {
        if (arguments == null) {
            return null;
        }

        StringBuilder params = new StringBuilder();
        params.append("[");
        for (int i = 0; i < arguments.length; i++) {
            params.append(arguments[i]);
            params.append(",");
        }
        params.append("]");

        return params.toString();
    }

    /**
     * Constructor callback implement of Javascript
     * @param className Class name of Javascript
     * @param arguments Constructor arguments
     * @return Java instance
     */
    private Object jsConstructor(String className, JSObject value, Object[] arguments) {
        if(TextUtils.isEmpty(className) || value == null || arguments == null){
            return null;
        }

        JSClass jsClass = this.classRegistry.get(className);
        if (jsClass == null){
            return null;
        }
        // set current context
        currentContext = this;
        // new instance
        Object object = jsClass.newInstance(this, className, arguments);
        // cache js object
        this.objValues.put(object, value);

        return object;
    }

    /**
     * Property getter implement of Javascript
     * @param className Class name of Javascript
     * @param target Java class instance to be got
     * @param propName Property name to be got
     * @return Java property instance
     */
    private Object jsPropGetter(String className, Object target, String propName) {
        if(target == null || TextUtils.isEmpty(className) || TextUtils.isEmpty(propName)){
            return null;
        }

        JSClass jsClass = this.classRegistry.get(className);
        if(jsClass == null){
            return null;
        }
        // set current context
        currentContext = this;
        // call field getter
        Object result = jsClass.getFieldValue(this, target, propName);
        return JSUtility.convert2JSObject(this, result);
    }

    /**
     * Property setter implement of Javascript
     * @param className Class name of Javascript
     * @param target Java class instance to be setted
     * @param propName Property name to be setted
     * @param value Java property instance to be setted
     */
    private void jsPropSetter(String className, Object target, String propName, Object value) {
        if(target == null || TextUtils.isEmpty(className) || TextUtils.isEmpty(propName)){
            return;
        }
        JSClass jsClass = this.classRegistry.get(className);
        if (jsClass == null){
            return;
        }
        // set current context
        currentContext = this;
        // call field setter
        jsClass.setFieldValue(this, target, propName, value);
    }

    /**
     * Function callback implement of Javascript
     * @param className Class name of Javascript
     * @param target Java class instance to be invoked
     * @param funcName Name of function to be invoked
     * @param arguments Function to be invoked arguments
     * @return Function result value
     */
    private Object jsCallFunction(String className, Object target, String funcName, Object[] arguments) {
        if(target == null || arguments == null || TextUtils.isEmpty(className) || TextUtils.isEmpty(funcName)){
            return null;
        }
        JSClass jsClass = this.classRegistry.get(className);
        if(jsClass == null){
            return null;
        }
        // set current context
        currentContext = this;
        // call class method
        Object result = jsClass.callFunction(this, target, funcName, arguments);
        return JSUtility.convert2JSObject(this, result);
    }

    /**
     * Throw exception of current JSContext
     * @param exception javascript exception info
     * @param stack javascript exception stack
     */
    private void jsException(String exception, String stack) {
        if (jsExceptionHandler == null) {
            return;
        }
        // set current context
        currentContext = this;
        // call exception handler
        jsExceptionHandler.onException(new JSException(exception, stack));
    }

    /**
     * Function callback implement of Javascript
     * @param functionHandler Function id to be invoked
     * @param arguments Function to be invoked arguments
     * @return Function result value
     */
    private Object jsCallMethod(JSFunctionHandler functionHandler, Object[] arguments) {
        if(functionHandler == null){
            return null;
        }
        // set current context
        currentContext = this;
        // call function handler
        JSValue[] valArgs = new JSValue[arguments.length];
        for(int i = 0; i < valArgs.length; i++){
            valArgs[i] = new JSValue(this, arguments[i]);
        }
        Object result = functionHandler.invoke(valArgs);
        return JSUtility.convert2JSObject(this, result);
    }

    /**
     * Get global object of current JSContext
     * @return Global object JSValue
     */
    public JSValue getGlobalObject() {
        if (globalObject == null) {
            JSObject object = this.globalObject(this.contextRef);
            this.globalObject = new JSValue(this, object);
        }
        return this.globalObject;
    }

    /**
     * Create a native JSContext instance
     * @param runtimeRef
     * @return
     */
    private native long create(long runtimeRef);

    /**
     * Get global object of current JSContext
     * @param context JSContext reference
     * @return Global object of current JSContext
     */
    private native JSObject globalObject(long context);
    /**
     * Evaluate javascript in current JSContext
     * @param context JSContext reference
     * @param script Javascript string to be evaluated
     * @param sourceURL Javascript string file identifier
     */
    private native Object evaluate(long context, String script, String sourceURL);

    /**
     * Evaluate binary in current JSContext
     * @param context JSContext reference
     * @param array Javascript binary to be evaluated
     * @param sourceURL Javascript string file identifier
     */
    private native Object evaluateBinary(long context, byte[] array, String sourceURL);

    /**
     * Free all JSValues of current JSContext
     * @param context JSContext reference
     * @param values JSValues
     */
    private native void clearAllValues(long context, JSObject[] values);

    /**
     * Compile javascript in current JSContext
     * @param context JSContext reference
     * @param script Javascript string to be evaluated
     * @param sourceURL Javascript string file identifier
     */
    private native byte[] compile(long context, String script, String sourceURL);

    /**
     * Destroy current native JSContext
     * @param context JSContext reference
     */
    private native void destroy(long context);
}
