#ifndef __CC_INTERFACE_ORIENTATION_H__
#define __CC_INTERFACE_ORIENTATION_H__

#import <UIKit/UIKit.h>

// Current interface orientation, read from the window scene.
// -[UIApplication statusBarOrientation] is a no-op from iOS 27 (and logs a
// warning on every call), and UIWindowScene.interfaceOrientation is deprecated
// from iOS 26, so use effectiveGeometry (iOS 16+). Main thread only.
static inline UIInterfaceOrientation CCCurrentInterfaceOrientation(UIView *view)
{
    UIWindowScene *scene = view.window.windowScene;
    if (scene == nil)
    {
        for (UIScene *candidate in [UIApplication sharedApplication].connectedScenes)
        {
            if ([candidate isKindOfClass:[UIWindowScene class]])
            {
                scene = (UIWindowScene *)candidate;
                break;
            }
        }
    }
    return scene != nil ? scene.effectiveGeometry.interfaceOrientation : UIInterfaceOrientationUnknown;
}

#endif // __CC_INTERFACE_ORIENTATION_H__
