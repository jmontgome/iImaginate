#include <X11/Xlib.h>
#include <X11/keysym.h>

#include "../global.h"
#include "../core/appState.h"
#include "platformKeyMap.h"
#include "../sysInput.h"

PlatformEvent sysInput_pollEvent(Platform *platform) {
	PlatformEvent platEvent;

	if (XPending(platform->display) > 0) {
		XEvent event;
		XNextEvent(platform->display, &event);
		if (event.type == Expose) {
			platEvent.type = PLATFORM_EVENT_REDRAW_NEEDED;
		}
		if (event.type == ConfigureNotify) {
			platEvent.type = PLATFORM_EVENT_REDRAW_NEEDED;
		}

		if (event.type == KeyPress ||
			event.type == KeyRelease) {
			if (event.type == KeyPress) {
				platEvent.type = PLATFORM_KEY_DOWN;
			}
			else {
				platEvent.type = PLATFORM_KEY_UP;
			}
			KeySym keysym = XLookupKeysym(&event.xkey, 0);
			platEvent.key = platformKey_FromX11(keysym);
		}

		return platEvent;
	}

	PlatformEvent none = { .type = PLATFORM_EVENT_NONE };
	return none;
}
