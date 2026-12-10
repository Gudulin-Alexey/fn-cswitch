#include <CoreFoundation/CFArray.h>
#include <CoreFoundation/CFBase.h>
#include <CoreGraphics/CoreGraphics.h>
#include <Carbon/Carbon.h>
#include <cstddef>
#include <stdio.h>
#include <unistd.h>

static CFArrayRef cachedInputSources = nullptr;

static void clearInputSourceCache()
{
    if (cachedInputSources) {
        CFRelease(cachedInputSources);
        cachedInputSources = nullptr;
    }
}

static CFArrayRef createLanguageInputSources()
{
    CFArrayRef enabledSources = TISCreateInputSourceList(nullptr, false);
    if (!enabledSources) {
        return nullptr;
    }

    CFMutableArrayRef languages = CFArrayCreateMutable(nullptr, 0, &kCFTypeArrayCallBacks);
    if (languages) {
        for (CFIndex i = 0; i < CFArrayGetCount(enabledSources); ++i) {
            auto source = (TISInputSourceRef)CFArrayGetValueAtIndex(enabledSources, i);
            const void *category = TISGetInputSourceProperty(source, kTISPropertyInputSourceCategory);
            if (!category || !CFEqual(category, kTISCategoryKeyboardInputSource) ||
                TISGetInputSourceProperty(source, kTISPropertyInputSourceIsSelectCapable) != kCFBooleanTrue) {
                continue;
            }

            auto codes = (CFArrayRef)TISGetInputSourceProperty(source, kTISPropertyInputSourceLanguages);
            if (codes && CFArrayGetCount(codes) > 0 &&
                CFStringGetLength((CFStringRef)CFArrayGetValueAtIndex(codes, 0)) > 0) {
                CFArrayAppendValue(languages, source);
            }
        }
    }
    CFRelease(enabledSources);
    return languages;
}

static void enabledInputSourcesChanged(CFNotificationCenterRef, void *, CFStringRef,
                                       const void *, CFDictionaryRef)
{
    clearInputSourceCache();
    cachedInputSources = createLanguageInputSources();
}

CGEventRef myEventCallback(CGEventTapProxy proxy, CGEventType type,
                           CGEventRef event, void *__nullable userInfo)
{
    int keyCode = CGEventGetIntegerValueField(event,kCGKeyboardEventKeycode);
    if (keyCode == 179)
    {
        if (!cachedInputSources) {
            cachedInputSources = createLanguageInputSources();
        }
        CFIndex size = cachedInputSources ? CFArrayGetCount(cachedInputSources) : 0;
        if (size == 0) {
            return nullptr;
        }

        static CFIndex idx{};
        TISInputSourceRef lang = (TISInputSourceRef)CFArrayGetValueAtIndex(cachedInputSources, idx%size);
        OSStatus status = TISSelectInputSource(lang);

        if (status != noErr) {
            fprintf(stderr, "Failed to select input source: %d\n", status);
        }
        ++idx;
        return nullptr;
    }
    return event;
}

int main()
{
    CFMachPortContext context = {0, NULL, NULL, NULL, NULL};    
    CFMachPortRef cfPort = CGEventTapCreate(kCGHIDEventTap,kCGHeadInsertEventTap, kCGEventTapOptionDefault,  CGEventMaskBit(kCGEventKeyDown),myEventCallback, NULL);

    if (!cfPort) {
        fprintf(stderr, "Failed to create CFMachPort\n");
        return 1;
    }

    // 3. Create a CFRunLoopSource from the CFMachPort
    CFRunLoopSourceRef runLoopSource = CFMachPortCreateRunLoopSource(
        kCFAllocatorDefault,
        cfPort,
        0 // Order index (0 is standard)
    );

    if (!runLoopSource) {
        fprintf(stderr, "Failed to create CFRunLoopSource\n");
        CFRelease(cfPort);
        return 1;
    }

    // 4. Add the source to the current run loop
    CFRunLoopAddSource(CFRunLoopGetCurrent(), runLoopSource, kCFRunLoopCommonModes);

    CFNotificationCenterRef notificationCenter = CFNotificationCenterGetDistributedCenter();
    CFNotificationCenterAddObserver(notificationCenter, &cachedInputSources, enabledInputSourcesChanged,
                                    kTISNotifyEnabledKeyboardInputSourcesChanged, nullptr,
                                    CFNotificationSuspensionBehaviorCoalesce);
    cachedInputSources = createLanguageInputSources();

    CFRunLoopRun();

    CFNotificationCenterRemoveObserver(notificationCenter, &cachedInputSources,
                                       kTISNotifyEnabledKeyboardInputSourcesChanged, nullptr);
    clearInputSourceCache();
    CFMachPortInvalidate(cfPort);
    CFRelease(runLoopSource);
    CFRelease(cfPort);

    return 0;
}
