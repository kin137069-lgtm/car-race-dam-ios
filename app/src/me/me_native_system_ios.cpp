// car-race-dam-ios - iOS stub for the native (PM4/Vulkan) renderer interface.
//
// iOS has no Vulkan: the SDK's Vulkan stack is off (REXGLUE_USE_VULKAN=OFF), so
// the native renderer's Vulkan headers and its VulkanProvider do not exist, and
// its sources (me_native_system.cpp and the masseffect native files) cannot
// compile or link. The native renderer is off for this game anyway
// (masseffect_renderer_native stays false; the Renut/Metal renderer is the
// only one on iOS, and renut_app.h returns before ever creating the native
// system), so these are no-ops. Only Enabled() and CreateGraphicsSystem()
// are called from outside src/me/ (renut_app.h:205-206); the rest are stubbed
// so any generated hook that references them still links.
//
// NotifyRingProgress() / WaitRingProgress() are NOT stubbed here: they live
// in me_ring_wait.cpp, which is portable and stays in the iOS build.

#include "me/me_native_system.h"

namespace me::native {

bool Enabled() { return false; }

std::unique_ptr<rex::system::IGraphicsSystem> CreateGraphicsSystem() { return nullptr; }

void NoteShaderObject(const uint8_t*, uint32_t, bool) {}

bool HasEntry(uint32_t) { return false; }

void NoteDrawCall(const uint8_t*, uint32_t, uint32_t, uint32_t, uint32_t) {}

DrawDirect BeginDrawDirect(const uint8_t*, uint32_t, uint32_t&, uint32_t) { return DrawDirect{}; }

DrawDirect BeginWriterDirect(const uint8_t*, uint32_t, uint32_t&, uint32_t) { return DrawDirect{}; }

void EndDrawDirect(uint8_t*, const DrawDirect&, uint32_t&) {}

void NoteMainDevice(uint32_t) {}

void NoteSegmentSwitch(const uint8_t*, uint32_t, uint32_t, uint32_t) {}

bool KickBegin(const uint8_t*, uint32_t, uint32_t, uint32_t) { return false; }

void KickEnd() {}

void RingWords(const uint8_t*, uint32_t, uint32_t, uint32_t) {}

}  // namespace me::native
