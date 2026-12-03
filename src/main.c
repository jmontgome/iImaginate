#include "platform/gfx.h"
#include "platform/inputWrapper.h"
#include "platform/platform.h"
#include "platform/sysInput.h"
#include "core/appState.h"
#include "platform/time.h"
#include "core/timer.h"
#include "ui/ui.h"

#define FAILURE_EXIT_CODE 1
#define CLEAN_EXIT_CODE 0

AppState appState;

void main_setup(int argc, char *argv[]) {
	for (int i = 0; i < argc; i++) {
		if (strMatches(argv[i], "debug") == 1 ||
			strMatches(argv[i], "--debug") == 1) {
			appState.runMode = RUNTIME_DEBUG;
			printf("Runtime Debug Mode ON!\n");
		}
	}

	appState_changeUiStage(&appState, HOME);
}

void main_mainLoop(Platform *platform) {
	PlatformEvent event;

	u64 targetFrameMicros = 16667;
	while (1) {
		u64 frameDeadline = timer_setDeadline(targetFrameMicros);

		event = sysInput_pollEvent(platform);
		inputWrapper_processEvent(event, &appState);
		gfx_render(platform, &appState, event);

		if (appState.shutdownReady) break;

		s64 remainingMicrosThisFrame = timer_remainingMicros(frameDeadline);
		if (remainingMicrosThisFrame > 0) {
			time_sleepMs(remainingMicrosThisFrame / 1000);
		}
	}
}

void main_appCleanupAndShutdown(Platform *platform) {
	printf("Shutting Down...\n");
	ui_clearUiElements(&appState.uiElements);
	platform_destroy(platform);
}

int main(int argc, char *argv[]) {
#if DEBUG
	printf("Debug Build\n");
#endif
	appState_init(&appState);
	main_setup(argc, argv);

	Platform *platform = platform_create();
	if (platform == NULL) {
		printf("Failed to initialize Platform\n");
		return FAILURE_EXIT_CODE;
	}

	main_mainLoop(platform);
	
	main_appCleanupAndShutdown(platform);
	return CLEAN_EXIT_CODE;
}
