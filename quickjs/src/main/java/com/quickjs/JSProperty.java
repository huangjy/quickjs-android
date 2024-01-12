package com.quickjs;

import java.lang.reflect.Field;

public class JSProperty {
    private String name;
    private Field field;

    public JSProperty(Field field){
        this.field = field;
        JSExport annotation = field.getAnnotation(JSExport.class);
        String name = annotation.value();
        if(name.length() == 0){
            name = field.getName();
        }
        this.name = name;
    }

    public String getName() {
        return this.name;
    }

    public Field getField() {
        return this.field;
    }
}
