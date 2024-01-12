package com.quickjs;

public class JSException extends RuntimeException {
    private String exception;
    private String stack;
    public JSException(String exception, String stack) {
        super(exception);
        this.exception = exception;
        this.stack = stack;
    }

    @Override
    public String toString() {
        return "JSRuntimeException{" +
                "exception='" + exception + '\'' +
                ", stack='" + stack + '\'' +
                '}';
    }
}
