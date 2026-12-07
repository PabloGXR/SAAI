LOCAL_PATH := $(call my-dir)
include $(CLEAR_VARS)
LOCAL_MODULE     := SAAI64
LOCAL_SRC_FILES  := main.cpp
LOCAL_C_INCLUDES := $(LOCAL_PATH)/include
LOCAL_CFLAGS     := -O2 -fvisibility=hidden -Wno-write-strings -Wno-deprecated-declarations
LOCAL_LDLIBS     := -llog
include $(BUILD_SHARED_LIBRARY)
