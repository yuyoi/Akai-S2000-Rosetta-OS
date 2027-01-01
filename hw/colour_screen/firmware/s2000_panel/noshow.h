// The headless build (HEADLESS, build.ps1 -Headless) has no colour screen: the S2000 keeps its own one. The names the rest uses, and nothing behind them.
#pragma once
#define HAVE_DRAGON 0
namespace show { static bool tapped = false; }
namespace showtask {
static bool want = false, boot = false, still = false, dance = false, ok = true, quick = true; static int fps10 = 0, drawUs = 0;
static void begin() {} static void stop() {}
}
