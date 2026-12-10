#include <CoreFoundation/CFArray.h>
#include <CoreFoundation/CFBase.h>
#include <CoreGraphics/CoreGraphics.h>
#include <Carbon/Carbon.h>
#include <cstddef>
#include <stdio.h>
#include <unistd.h>

CGEventRef myEventCallback(CGEventTapProxy proxy, CGEventType type,
                           CGEventRef event, void *__nullable userInfo)
{
    int keyCode = CGEventGetIntegerValueField(event,kCGKeyboardEventKeycode);
    if (keyCode == 179)
    {
        printf("fn pressed  %d\n", keyCode);
        CFArrayRef inputArray = TISCreateInputSourceList(NULL,false);
        static CFIndex idx{};
        CFIndex size{ CFArrayGetCount(inputArray) };
        TISInputSourceRef lang = (TISInputSourceRef)CFArrayGetValueAtIndex(inputArray, idx%size);
        OSStatus status = TISSelectInputSource(lang);

        printf("status: %d\n", status);
        TISSelectInputSource(lang);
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

    CFRunLoopRun();

    CFMachPortInvalidate(cfPort);
    CFRelease(runLoopSource);
    CFRelease(cfPort);

    return 0;
}
