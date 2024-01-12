package com.quickjs;

import java.util.Collections;
import java.util.HashMap;
import java.util.Map;

public class JSRuntime {
    private long runtimeRef;
    private Map<Long, JSContext> ctxRefs = Collections.synchronizedMap(new HashMap<>());

    /**
     * Create JSRuntime instance
     */
    public JSRuntime() {
        this.runtimeRef = create();
    }

    /**
     * Create JSRuntime instance
     * @param runtimeRef
     */
    public JSRuntime(long runtimeRef){
        this.runtimeRef = runtimeRef;
    }

    /**
     * Get JSRuntime refererence
     * @return
     */
    public long getRuntimeRef() {
        return runtimeRef;
    }

    /**
     * Run garbage collection
     */
    public void syncGarbageCollection() {
        if(this.runtimeRef <= 0) return;
        this.runGC(this.runtimeRef);
    }

    /**
     * Release JSRuntime instance
     */
    public void release() {
//        if(this.runtimeRef <= 0) return;
        this.destroy(this.runtimeRef);
        this.runtimeRef = 0;
    }

    public void storeContext(JSContext context) {
        if(context == null){
            return;
        }
        Long ref = context.getContextRef();
        ctxRefs.put(ref, context);
    }

    public void removeContext(JSContext context) {
        if(context == null){
            return;
        }
        Long ref = context.getContextRef();
        ctxRefs.remove(ref);
    }

    /**
     * Create a native JSRuntime reference
     * @return
     */
    private native long create();

    /**
     * Run garbage collection
     * @param runtimeRef  Runtime reference
     */
    private native void runGC(long runtimeRef);

    /**
     * Destroy runtime
     * @param runtimeRef Runtime reference
     */
    private native void destroy(long runtimeRef);
}
