//
// plume
//
// Copyright (c) 2024 renderbag and contributors. All rights reserved.
// Licensed under the MIT license. See LICENSE file for details.
//
// iOS implementation of the Apple window wrapper declared in plume_apple.h.
// The macOS implementation (plume_apple.mm) uses AppKit/NSWindow and IOKit,
// none of which exists on iOS, so this file is used instead on iOS
// (see CMakeLists.txt). The window handle is a UIWindow*; the size comes
// from its bounds times the screen scale, and the refresh rate from the
// screen's maximumFramesPerSecond (60 Hz on iPhone 11 Pro).
//

#include "plume_apple.h"

#import <Foundation/Foundation.h>
#import <UIKit/UIKit.h>

namespace plume {
    RenderDeviceVendor getRenderDeviceVendor(uint64_t /*registryID*/) {
        // Every iOS GPU is an Apple GPU. plume_metal only calls this when the
        // device does not support the Apple1 GPU family, which never happens
        // on iOS, but the symbol has to exist to link.
        return RenderDeviceVendor::APPLE;
    }

    static CGFloat getScaleFactor(UIWindow *uiWindow) {
        return [[uiWindow screen] scale];
    }

    // MARK: - CocoaWindow (UIWindow-backed on iOS)

    CocoaWindow::CocoaWindow(void* window)
        : windowHandle(window), cachedRefreshRate(0) {
        cachedAttributes = {0, 0, 0, 0};

        if ([NSThread isMainThread]) {
            UIWindow *uiWindow = (__bridge UIWindow *)windowHandle;
            CGRect bounds = [uiWindow bounds];
            CGFloat scaleFactor = getScaleFactor(uiWindow);

            cachedAttributes.x = (int)round(bounds.origin.x);
            cachedAttributes.y = (int)round(bounds.origin.y);
            cachedAttributes.width = (int)round(bounds.size.width * scaleFactor);
            cachedAttributes.height = (int)round(bounds.size.height * scaleFactor);

            cachedRefreshRate.store((int)[[uiWindow screen] maximumFramesPerSecond]);
        } else {
            updateWindowAttributesInternal(true);
            updateRefreshRateInternal(true);
        }
    }

    CocoaWindow::~CocoaWindow() {}

    void CocoaWindow::updateWindowAttributesInternal(bool forceSync) {
        auto updateBlock = ^{
            UIWindow *uiWindow = (__bridge UIWindow *)windowHandle;
            CGRect bounds = [uiWindow bounds];
            CGFloat scaleFactor = getScaleFactor(uiWindow);

            std::lock_guard<std::mutex> lock(attributesMutex);
            cachedAttributes.x = (int)round(bounds.origin.x);
            cachedAttributes.y = (int)round(bounds.origin.y);
            cachedAttributes.width = (int)round(bounds.size.width * scaleFactor);
            cachedAttributes.height = (int)round(bounds.size.height * scaleFactor);
        };

        if (forceSync) {
            dispatch_sync(dispatch_get_main_queue(), updateBlock);
        } else {
            dispatch_async(dispatch_get_main_queue(), updateBlock);
        }
    }

    void CocoaWindow::updateRefreshRateInternal(bool forceSync) {
        auto updateBlock = ^{
            UIWindow *uiWindow = (__bridge UIWindow *)windowHandle;
            cachedRefreshRate.store((int)[[uiWindow screen] maximumFramesPerSecond]);
        };

        if (forceSync) {
            dispatch_sync(dispatch_get_main_queue(), updateBlock);
        } else {
            dispatch_async(dispatch_get_main_queue(), updateBlock);
        }
    }

    void CocoaWindow::getWindowAttributes(CocoaWindowAttributes* attributes) const {
        if ([NSThread isMainThread]) {
            UIWindow *uiWindow = (__bridge UIWindow *)windowHandle;
            CGRect bounds = [uiWindow bounds];
            CGFloat scaleFactor = getScaleFactor(uiWindow);

            {
                std::lock_guard<std::mutex> lock(attributesMutex);
                const_cast<CocoaWindow*>(this)->cachedAttributes.x = (int)round(bounds.origin.x);
                const_cast<CocoaWindow*>(this)->cachedAttributes.y = (int)round(bounds.origin.y);
                const_cast<CocoaWindow*>(this)->cachedAttributes.width = (int)round(bounds.size.width * scaleFactor);
                const_cast<CocoaWindow*>(this)->cachedAttributes.height = (int)round(bounds.size.height * scaleFactor);

                *attributes = cachedAttributes;
            }
        } else {
            {
                std::lock_guard<std::mutex> lock(attributesMutex);
                *attributes = cachedAttributes;
            }

            const_cast<CocoaWindow*>(this)->updateWindowAttributesInternal(false);
        }
    }

    int CocoaWindow::getRefreshRate() const {
        if ([NSThread isMainThread]) {
            UIWindow *uiWindow = (__bridge UIWindow *)windowHandle;
            int freshRate = (int)[[uiWindow screen] maximumFramesPerSecond];
            const_cast<CocoaWindow*>(this)->cachedRefreshRate.store(freshRate);
            return freshRate;
        } else {
            int rate = cachedRefreshRate.load();

            const_cast<CocoaWindow*>(this)->updateRefreshRateInternal(false);

            return rate;
        }
    }

    void CocoaWindow::toggleFullscreen() {
        // iOS apps are always fullscreen; there is nothing to toggle.
    }
}
