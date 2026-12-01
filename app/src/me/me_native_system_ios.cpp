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

#include <rex/cvar.h>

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

// The native renderer's cvars, defined here so the rest of the app links:
// banjo_enhancements.cpp (ApplyMasterSwitches, LogEnhancements) and
// banjo_renut_tuning.cpp (LatchTuning, Before/OnDeviceCreated,
// Deko3DCompileCore) read these, but their REXCVAR_DEFINEs live in the
// excluded native-renderer sources. Definitions below are verbatim copies
// (same defaults, groups and descriptions) of the ones in those files, so
// the cvars keep their values; the renderer that used them is off on iOS.
// (Generated from the linker's undefined-symbol list of iOS build 20.)

// from app/src/me/masseffect/masseffect_native_draws.cpp
REXCVAR_DEFINE_INT32(banjo_background_compile_core, 2, "Banjo",
                     "Native renderer: the background compile threads (pipeline prewarm, banjo_gpu_bool_spec's "
                     "background compiles, the shader statistics copies, the shader preload) are pinned to this core, "
                     "so together they never take more than one core from the game (their priority cannot go below "
                     "the game threads' 0x3B on the console). -1 = not pinned (any core, as before)")
    .range(-1, 2)
    .lifecycle(rex::cvar::Lifecycle::kInitOnly);

// from app/src/me/me_native_system.cpp
REXCVAR_DEFINE_BOOL(banjo_d3d_host_submit, true, "Banjo",
                    "Native renderer (CPU enhancement): Direct3D's kick hands the segments it submits to the decoder "
                    "through a host queue (address, length, ring position): the decoder no longer parses the primary "
                    "ring (only what the kick did not write, as before). Self-checked against the ring's words")
    .lifecycle(rex::cvar::Lifecycle::kInitOnly);

// from app/src/me/me_native_system.cpp
REXCVAR_DEFINE_BOOL(banjo_d3d_records_barriers, true, "Banjo",
                    "Native renderer (CPU enhancement, with banjo_d3d_records; step 6b): the records carry the indirect "
                    "buffers and WAIT_REG_MEM too, and the decoder applies them from the records, so no PM4 is left in "
                    "Direct3D's segments")
    .lifecycle(rex::cvar::Lifecycle::kInitOnly);

// from app/src/me/me_native_system.cpp
REXCVAR_DEFINE_BOOL(banjo_d3d_records_native, true, "Banjo",
                    "Native renderer (CPU enhancement, with banjo_d3d_records): the native Direct3D draw path writes "
                    "its records' operations itself as it writes its packets (no decoding of them on the drawing "
                    "threads); what Direct3D's own helpers write in between is decoded. Self-checked against the packets")
    .lifecycle(rex::cvar::Lifecycle::kInitOnly);

// from app/src/me/me_native_system.cpp
REXCVAR_DEFINE_BOOL(banjo_d3d_records_static, true, "Banjo",
                    "Native renderer (CPU enhancement, with banjo_d3d_records): a buffer without records (Direct3D's "
                    "fixed buffers: per-tile set-up and clears, run before every recorded buffer) that runs twice with "
                    "the same words becomes a record of its own: later runs compare its words with the kept copy and "
                    "apply the operations instead of parsing it")
    .lifecycle(rex::cvar::Lifecycle::kInitOnly);

// from app/src/me/me_native_system.cpp
REXCVAR_DEFINE_BOOL(banjo_d3d_records, true, "Banjo",
                    "Native renderer (CPU enhancement): every Direct3D call that writes into a command buffer (the draw "
                    "functions, Swap, Resolve, Clear, the tile functions, fences: hooks of tools/d3d/d3d_record_hooks.py) "
                    "has all its packets made into host records the decoder applies; only indirect buffers and "
                    "WAIT_REG_MEM stay PM4 unless banjo_d3d_records_barriers carries them too. Self-checked at the call and by the "
                    "decoder. "
                    "Replaces banjo_direct_state's draw-state records when both are on")
    .lifecycle(rex::cvar::Lifecycle::kInitOnly);

// from app/src/me/masseffect/masseffect_deferred_recording.cpp
REXCVAR_DEFINE_BOOL(banjo_deferred_packets, true, "Banjo",
                    "masseffect_native_deferred_recording: the draw path's per-draw commands are queued as packed "
                    "records in one slot (many draws per slot) instead of one slot per Vulkan call. Same commands in "
                    "the same order; false = one slot per call, as before")
    .lifecycle(rex::cvar::Lifecycle::kInitOnly);

// from app/src/me/me_native_system.cpp
REXCVAR_DEFINE_BOOL(banjo_direct_state, false, "Banjo",
                    "Native renderer (CPU enhancement): Direct3D's per-draw state packets become a host record the "
                    "ring applies with the same register functions at the same place in the stream (one NOP packet "
                    "instead of ~14 to parse; tile replays reuse the record; self-checked). Off until measured on the "
                    "console")
    .lifecycle(rex::cvar::Lifecycle::kInitOnly);

// from app/src/me/masseffect/masseffect_native_draws.cpp
REXCVAR_DEFINE_BOOL(banjo_gpu_blend_skip, true, "Banjo",
                    "GPU (non-CPU enhancement, sa2-nx): transparent pixels whose blend would leave the RGBA8 target "
                    "unchanged are discarded before the blend (no depth/stencil write, op ADD, destination factor 1 "
                    "once the source is 0; a NaN output is never discarded)")
    .lifecycle(rex::cvar::Lifecycle::kInitOnly);

// from app/src/me/masseffect/masseffect_native_draws.cpp
REXCVAR_DEFINE_BOOL(banjo_gpu_bone_padding, true, "Banjo",
                    "GPU (non-CPU enhancement): every indexed vertex fetch buffer (bone palettes, the water's grid) is "
                    "uploaded with zeros after it, so an indexed fetch is a clamp and a load without a compare and a "
                    "select per word (48 selects a vertex in the 4-bone skinning shaders). A draw whose buffer is not "
                    "one of these uploads (a memory export, a copy found by the dedupe) keeps the old form. false = "
                    "SPEC2_BONES_SELECT. In-run A/B target 52")
    .lifecycle(rex::cvar::Lifecycle::kInitOnly);

// from app/src/me/masseffect/masseffect_native_draws.cpp
REXCVAR_DEFINE_BOOL(banjo_gpu_bool_spec_direct, true, "Banjo",
                    "GPU (non-CPU enhancement), banjo_gpu_bool_spec: the generic pipeline stands in only when it costs "
                    "no compile (already created, or in the cache). Otherwise the ring creates the specialised one at "
                    "once: a cache lookup when it is in the prewarm list, else one compile of the smaller variant "
                    "instead of two. The prewarm also skips the generic twins of specialised records. Exact: the "
                    "specialised and generic pipelines draw the same pixels; only which one is compiled changes")
    .lifecycle(rex::cvar::Lifecycle::kInitOnly);

// from app/src/me/masseffect/masseffect_native_draws.cpp
REXCVAR_DEFINE_BOOL(banjo_gpu_bool_spec, true, "Banjo",
                    "GPU (non-CPU enhancement): a pipeline is created with the values of the bool constants its shaders "
                    "test (specialization constants 1000 + N, BANJO_BOOL in shader_common.h), so the code behind a "
                    "bool that is off goes and the ones that are on lose their branch. Nuts & Bolts' material shaders "
                    "test 14 (twelve lights, two output paths): PS536 1,980 SPIR-V instructions unspecialised, 879 "
                    "with every bool off. The values are in the pipeline key (PipelineKey::bools). Exact: the value is "
                    "the one the shader reads at run time (verify compares). A new combination draws with the "
                    "generic pipeline while its own compiles (banjo_gpu_bool_spec_async). Needs a shader package from "
                    "2026-10-15 on. In-run A/B target 31")
    .lifecycle(rex::cvar::Lifecycle::kInitOnly);

// from app/src/me/masseffect/masseffect_native_draws.cpp
REXCVAR_DEFINE_BOOL(banjo_gpu_branchless_select, true, "Banjo",
                    "GPU (non-CPU enhancement): the translator's conditional values (predicate set / push / pop / "
                    "restore, kill tests, early alpha copies) are select() / and() instead of HLSL 2021's short-circuit "
                    "?: and &&, which DXC writes as a branch each and NAK keeps (it flattens nothing): 26 of the heavy "
                    "material shader's 73 branches. Same values: the operands have no side effects. false = the old "
                    "forms (SPEC_CONSTANT_SHORT_CIRCUIT, bit 3); a package before 2026-10-15 has only those. In-run "
                    "A/B target 30")
    .lifecycle(rex::cvar::Lifecycle::kInitOnly);

// from app/src/me/masseffect/masseffect_native_draws.cpp
REXCVAR_DEFINE_BOOL(banjo_gpu_clamp_cbuf, true, "Banjo",
                    "GPU (non-CPU enhancement): the Xenos RCP / RSQ / LOG clamps read -FLT_MAX / FLT_MAX from two words "
                    "of the shared block (a free constant-buffer operand of NAK's min / max on Maxwell) instead of two "
                    "32-bit immediates moved into registers before every use (12-27 moves in each heavy pixel shader). "
                    "The same values. false = SPEC2_CLAMP_IMMEDIATE. In-run A/B target 49")
    .lifecycle(rex::cvar::Lifecycle::kInitOnly);

// from app/src/me/me_native_system.cpp
REXCVAR_DEFINE_BOOL(banjo_gpu_dead_raster, true, "Banjo",
                    "Native renderer (non-CPU enhancement): a small point-list draw outside the tile passes whose "
                    "site has always been overwritten whole by the next draw that touches a render target runs with "
                    "its target writes off (its vertex shader's memory writes stay): Banjo's particle simulation "
                    "draws before the scene imported 832 EDRAM tiles a frame for nothing. Checked on every use")
    .lifecycle(rex::cvar::Lifecycle::kInitOnly);

// from app/src/me/masseffect/masseffect_native_targets.cpp
REXCVAR_DEFINE_BOOL(banjo_gpu_depth1x_zcull, false, "Banjo",
                    "Native renderer (non-CPU enhancement): 1x depth views are created without TRANSFER_DST, so the "
                    "driver can give them a ZCULL plane (hierarchical depth culling: it rejects only what the depth "
                    "test rejects). Their stencil imports take the 3D masked passes. No in-run A/B (image creation); "
                    "configs/banjo_depth1x_zcull.toml turns it on. Check the shadows on the console")
    .lifecycle(rex::cvar::Lifecycle::kInitOnly);

// from app/src/me/masseffect/masseffect_native_draws.cpp
REXCVAR_DEFINE_BOOL(banjo_gpu_early_alpha, true, "Banjo",
                    "GPU (non-CPU enhancement): an alpha-tested pixel shader that has an early alpha copy "
                    "(tools/early_alpha.py, SPEC_CONSTANT_EARLY_ALPHA) tests its alpha right after the last instruction "
                    "the alpha needs, and a 2x2 quad whose four pixels all fail there stops before the rest of the "
                    "shader instead of at its end. Exact: the copy is the same operations on the same values (checked "
                    "against the original by the tool), a pixel fails early only when the test fails for every alpha "
                    "within (|alpha| + |ref|) * 2^-12 of it, and no shaded pixel loses a derivative neighbour. In-run "
                    "A/B target 26")
    .lifecycle(rex::cvar::Lifecycle::kInitOnly);

// from app/src/me/masseffect/masseffect_native_targets.cpp
REXCVAR_DEFINE_BOOL(banjo_gpu_edram4_clear_color0, true, "Banjo",
                    "GPU (non-CPU enhancement, sa2-nx), EDRAM mode 4: a depth + color 0 clear drawn through a 4x alias "
                    "(Direct3D's Clear) is cleared in the 1x owners of both instead of drawn and transferred 4x -> 1x "
                    "(same bytes)")
    .lifecycle(rex::cvar::Lifecycle::kInitOnly);

// from app/src/me/masseffect/masseffect_native_targets.cpp
REXCVAR_DEFINE_BOOL(banjo_gpu_edram4_clear_merge, true, "Banjo",
                    "Native renderer (non-CPU enhancement): a redirected depth clear (masseffect_native_edram4_"
                    "redirected_clear) records one full barrier before and one after all of its clears, and one LOAD "
                    "pass per owner image clearing all of that owner's rectangles with one vkCmdClearAttachments "
                    "(rows of tiles that line up merged into one rectangle), instead of a barrier, a CLEAR pass and a "
                    "barrier per run of tiles (393 barriers and ~180 passes per frame in the level on the console). "
                    "Same pixels with the same values: the owners are distinct images or disjoint rectangles, and a "
                    "clear that needs work first (an owner to prepare or restore, a partial stencil to fetch) takes "
                    "the old path. In-run A/B target 28")
    .lifecycle(rex::cvar::Lifecycle::kInitOnly);

// from app/src/me/masseffect/masseffect_native_targets.cpp
REXCVAR_DEFINE_BOOL(banjo_gpu_edram4_copy_batch, true, "Banjo",
                    "Native renderer (non-CPU enhancement): consecutive tile copies between the same two views of one "
                    "synchronization are one vkCmdCopyImage with all their regions (48 separate copies, each between "
                    "its own pair of barriers, for the second shadow map's edge column every frame)")
    .lifecycle(rex::cvar::Lifecycle::kInitOnly);

// from app/src/me/masseffect/masseffect_native_targets.cpp
REXCVAR_DEFINE_BOOL(banjo_gpu_edram4_split_tiles, true, "Banjo",
                    "Native renderer (non-CPU enhancement), EDRAM mode 4: a draw that overwrites part of a tile another "
                    "view holds, and touches nothing else of it (the edge strip of Direct3D's Clear), takes the tile "
                    "without a transfer; the old owner keeps the rest, which is brought over only if something needs "
                    "it before the tile is overwritten whole. The two shadow maps' edge columns were 100 tiles a frame")
    .lifecycle(rex::cvar::Lifecycle::kInitOnly);

// from app/src/me/masseffect/masseffect_native_targets.cpp
REXCVAR_DEFINE_BOOL(banjo_gpu_edram_checks_cpu, true, "Banjo",
                    "Native renderer (non-CPU enhancement): the multisample EDRAM import shaders' image checks (sample "
                    "counts and sizes, four texture queries a pixel a pass) are made once on the CPU and the "
                    "pipelines are created without them (specialization constant kCheckImages). An import whose "
                    "check fails is refused, which is what the shaders' discard of every pixel amounted to. In-run "
                    "A/B target 54")
    .lifecycle(rex::cvar::Lifecycle::kInitOnly);

// from app/src/me/masseffect/masseffect_native_draws.cpp
REXCVAR_DEFINE_BOOL(banjo_gpu_identity_remap, true, "Banjo",
                    "GPU (non-CPU enhancement, sa2-nx): a pipeline whose vertex inputs all keep their component order "
                    "skips the per-input remap test in its vertex shader")
    .lifecycle(rex::cvar::Lifecycle::kInitOnly);

// from app/src/me/masseffect/masseffect_native_draws.cpp
REXCVAR_DEFINE_BOOL(banjo_gpu_index_base_held, true, "Banjo",
                    "GPU (non-CPU enhancement, sa2-nx): vertex shaders the translator proved never read the vertex "
                    "index run with r0 starting at 0 and the per-draw vertex index base is held at 0, so draws keep the "
                    "same shared constant block")
    .lifecycle(rex::cvar::Lifecycle::kInitOnly);

// from app/src/me/masseffect/masseffect_native_draws.cpp
REXCVAR_DEFINE_BOOL(banjo_gpu_literals_cbuf, true, "Banjo",
                    "GPU (non-CPU enhancement, package 26): a shader's literal constants that NAK cannot encode as "
                    "immediates (any of the low 12 mantissa bits set) are read from the constant registers Direct3D "
                    "loaded them into: a free constant-buffer operand instead of a move before each use (107-117 moves "
                    "in the in-place material shaders: their shadow taps' Poisson offsets). The renderer compares "
                    "those registers with the definitions at every draw and takes the old form "
                    "(SPEC2_LITERALS_IMMEDIATE) for a draw where one differs. In-run A/B target 56")
    .lifecycle(rex::cvar::Lifecycle::kInitOnly);

// from app/src/me/masseffect/masseffect_native_draws.cpp
REXCVAR_DEFINE_BOOL(banjo_gpu_no_texture_signs, true, "Banjo",
                    "GPU (non-CPU enhancement, sa2-nx): when no texture of a draw (pixel and vertex shader slots) has a "
                    "biased or gamma component, its shaders skip the per-fetch sign test (a 'signed' component, sign 1, "
                    "is fetched as sampled by the sign code too, so it counts as none from 2026-10-15)")
    .lifecycle(rex::cvar::Lifecycle::kInitOnly);

// from app/src/me/masseffect/masseffect_native_draws.cpp
REXCVAR_DEFINE_BOOL(banjo_gpu_nvk_draw_contract, true, "Banjo",
                    "GPU / driver (non-CPU enhancement, sa2-nx): NVK's per-draw contract is also looked up under the "
                    "name the linked Mesa tree exports (nvk_switch_dibujo), so its per-draw paths (draw emission in one "
                    "go, only dirty cbuf slots and dynamic state groups, prefetch hints; each self-checked in NVK and "
                    "switched off by its guard on a difference) are requested. false = only the name nvk_switch_draw, "
                    "as before (never found: nothing requested)")
    .lifecycle(rex::cvar::Lifecycle::kInitOnly);

// from app/src/me/masseffect/masseffect_native_draws.cpp
REXCVAR_DEFINE_BOOL(banjo_gpu_pass_narrow_end, true, "Banjo",
                    "GPU (non-CPU enhancement, sa2-nx): a render pass's end dependency names its consumers (shader, "
                    "transfer and attachment access) instead of MEMORY_READ | MEMORY_WRITE, so NVK does not invalidate "
                    "its constant, QMD and macro caches at every pass end")
    .lifecycle(rex::cvar::Lifecycle::kInitOnly);

// from app/src/me/masseffect/masseffect_native_draws.cpp
REXCVAR_DEFINE_BOOL(banjo_gpu_pred_select_ps, true, "Banjo",
                    "GPU (non-CPU enhancement): banjo_gpu_pred_select for pixel shaders, blocks of at most 12 "
                    "statements (a flattened block also runs for the warps a branch skipped whole, so only short "
                    "ones; no texture fetch, kill, output or derivative in them). The heavy material shaders keep "
                    "19-25 of their 37 branches (offline). Exact, as banjo_gpu_pred_select. false = the old form "
                    "(SPEC_CONSTANT_PRED_BRANCHES_PS, bit 4). In-run A/B target 38")
    .lifecycle(rex::cvar::Lifecycle::kInitOnly);

// from app/src/me/masseffect/masseffect_native_draws.cpp
REXCVAR_DEFINE_BOOL(banjo_gpu_pred_select, true, "Banjo",
                    "GPU (non-CPU enhancement): a vertex shader's predicated blocks (if (p0) { ... }) that hold only "
                    "register arithmetic, static constants and indexed vertex fetches run for every vertex, each "
                    "register they write saved first and put back with select() where the predicate does not hold "
                    "(shader_recompiler.cpp banjoFlattenPredicated). NVK flattens an if only up to 8 ALU operations "
                    "and no load, so each bone of the 4-bone skinning shaders was a branch whose loads waited for the "
                    "previous bone's block: four memory latencies in a row per vertex, in small draws. Exact: the "
                    "statements have no side effect and cannot fault (the fetches are clamped into their buffer). "
                    "false = the old form (SPEC_CONSTANT_PRED_BRANCHES, bit 2); a package before 2026-10-16 has only "
                    "that. In-run A/B target 37")
    .lifecycle(rex::cvar::Lifecycle::kInitOnly);

// from app/src/me/me_native_system.cpp
REXCVAR_DEFINE_BOOL(banjo_gpu_proof_depth_only, true, "Banjo",
                    "Native renderer (non-CPU enhancement): in the depth-only EDRAM mode a draw's alpha test and "
                    "alpha-to-coverage bits do not stop the overwrite proof (no pixel shader runs there; the "
                    "renderer draws it without a fragment stage). Banjo's loading screen clears depth that way with "
                    "the alpha test left on: the whole depth buffer changed representation twice a frame")
    .lifecycle(rex::cvar::Lifecycle::kInitOnly);

// from app/src/me/me_native_system.cpp
REXCVAR_DEFINE_BOOL(banjo_gpu_proof_tess_leftover, true, "Banjo",
                    "Native renderer (non-CPU enhancement): the overwrite proof of a Direct3D Clear treats "
                    "VGT_OUTPUT_PATH_CNTL as the reference renderer does, in force only in the explicit major mode. "
                    "The game leaves it on the tessellator after its water, and every clear after that was drawn as "
                    "an ordinary draw (EDRAM contents carried into it and out of it again)")
    .lifecycle(rex::cvar::Lifecycle::kInitOnly);

// from app/src/me/me_native_system.cpp
REXCVAR_DEFINE_BOOL(banjo_gpu_proof_triangle, true, "Banjo",
                    "Native renderer (non-CPU enhancement): one auto-indexed triangle that covers its whole viewport "
                    "or scissor (the game's post-processing and composite passes) is proven to overwrite what it "
                    "writes in full, like a rectangle: the tiles under it are not brought in from their previous "
                    "owner first")
    .lifecycle(rex::cvar::Lifecycle::kInitOnly);

// from app/src/me/masseffect/masseffect_native_draws.cpp
REXCVAR_DEFINE_BOOL(banjo_gpu_push_once, true, "Banjo",
                    "GPU (non-CPU enhancement, sa2-nx): the push constants (three addresses the set-4 shaders never "
                    "read) are recorded once per pass / command buffer instead of on every draw whose constant "
                    "offsets moved")
    .lifecycle(rex::cvar::Lifecycle::kInitOnly);

// from app/src/me/me_native_system.cpp
REXCVAR_DEFINE_BOOL(banjo_gpu_rect_split, true, "Banjo",
                    "Native renderer (non-CPU enhancement): an auto-indexed rectangle list of 2 to 8 rectangles (what "
                    "D3D's Clear draws for the part of its area outside whole EDRAM tiles) is drawn as one draw per "
                    "rectangle, so the tiles pulled into the drawn view are those under each rectangle and not all "
                    "of the box around them")
    .lifecycle(rex::cvar::Lifecycle::kInitOnly);

// from app/src/me/masseffect/masseffect_native_targets.cpp
REXCVAR_DEFINE_BOOL(banjo_gpu_resolve_clear_merge, true, "Banjo",
                    "Native renderer (non-CPU enhancement): a resolve's colour clear records all of its rectangles in "
                    "one LOAD pass with one vkCmdClearAttachments (banjo_gpu_edram4_clear_merge's form), and so does its "
                    "depth clear when the image has no ZCULL plane (TRANSFER_DST). Depth images with a plane keep one "
                    "loadOp = CLEAR pass per rectangle: NVK resets ZCULL only for those, and reloading a stale plane "
                    "can kill the GPU context (UnleashedRecomp's GPU loss). The same rectangles and values. In-run A/B "
                    "target 36")
    .lifecycle(rex::cvar::Lifecycle::kInitOnly);

// from app/src/me/masseffect/masseffect_native_targets.cpp
REXCVAR_DEFINE_BOOL(banjo_gpu_resolve_draw, true, "Banjo",
                    "GPU (non-CPU enhancement, sa2-nx): same-format RGBA8 color resolves are drawn on the 3D engine "
                    "(one fragment pass that copies the texels) instead of vkCmdCopyImage on NVK's copy engine (no "
                    "engine switch and wait for idle per resolve)")
    .lifecycle(rex::cvar::Lifecycle::kInitOnly);

// from app/src/me/masseffect/masseffect_native_draws.cpp
REXCVAR_DEFINE_BOOL(banjo_gpu_robustness_off, true, "Banjo",
                    "GPU (non-CPU enhancement): the game's pipelines are created with buffer and image robustness "
                    "disabled (VK_EXT_pipeline_robustness; vertex input as the device has it), so NVK drops its two "
                    "descriptor index clamps from every texture handle (nvk_nir_lower_descriptors.c, "
                    "clamp_desc_array_bounds). The renderer's indices are in range by construction. A pipeline key "
                    "bit (spec2 bit 8, no shader reads it) keeps the two forms apart. In-run A/B target 53")
    .lifecycle(rex::cvar::Lifecycle::kInitOnly);

// from app/src/me/masseffect/masseffect_native_draws.cpp
REXCVAR_DEFINE_BOOL(banjo_gpu_sign_mask_skip, true, "Banjo",
                    "GPU (non-CPU enhancement): a texture slot's word loses its packed sign 1 (\"signed\", which the "
                    "shaders fetch as sampled, like 0), so a slot without an effective sign has a top byte of 0 and "
                    "the shaders skip their `& 0x00FFFFFF` there. false = SPEC2_SIGN_MASK_ALWAYS and the words as "
                    "before. In-run A/B target 50")
    .lifecycle(rex::cvar::Lifecycle::kInitOnly);

// from app/src/me/masseffect/masseffect_native_targets.cpp
REXCVAR_DEFINE_BOOL(banjo_gpu_skip_dead_draws, true, "Banjo",
                    "Native renderer (non-CPU enhancement), EDRAM mode 4: a draw that writes no colour (depth-only mode, "
                    "or no target its pixel shader writes with a colour mask), no depth (depth write off), no stencil "
                    "(off, or both faces with write mask 0 or every op KEEP) and no memory (no memexport) is skipped "
                    "before its EDRAM preparation. Verify mode draws them and checks that the renderer's own write "
                    "analysis publishes nothing for them. In-run A/B target 22")
    .lifecycle(rex::cvar::Lifecycle::kInitOnly);

// from app/src/me/masseffect/masseffect_native_draws.cpp
REXCVAR_DEFINE_BOOL(banjo_gpu_spec_per_stage, true, "Banjo",
                    "GPU (non-CPU enhancement): each stage of a pipeline is given only the specialization constants "
                    "its SPIR-V reads (constant 0 reduced to the bits it tests, 60/61 and the bools only if declared), "
                    "so the driver's per-stage cache finds a shader it already compiled instead of compiling it "
                    "again for each pairing. A module whose use of constant 0 is not a plain bit test is given "
                    "everything, as before. Exact: every constant a module reads has the same value")
    .lifecycle(rex::cvar::Lifecycle::kInitOnly);

// from app/src/me/masseffect/masseffect_native_targets.cpp
REXCVAR_DEFINE_BOOL(banjo_gpu_stencil_fetch_3d, true, "Banjo",
                    "Native renderer (non-CPU enhancement): a late stencil fetch (masseffect_native_edram4_stencil_lazy) "
                    "takes the 3D engine's masked passes (a stencil clear of the tile rows, then one pass per bit ever "
                    "set in the source; none at all when no bit was ever set) instead of the copy engine. Same stencil "
                    "bytes: the masked passes are the original import path. In-run A/B target 32")
    .lifecycle(rex::cvar::Lifecycle::kInitOnly);

// from app/src/me/masseffect/masseffect_native_draws.cpp
REXCVAR_DEFINE_BOOL(banjo_gpu_structured_cf, true, "Banjo",
                    "GPU (non-CPU enhancement, sa2-nx): shaders whose forward-only control flow the translator proved "
                    "equivalent as nested if/else run that form instead of an `if (skipTo <= pc)` test per CF "
                    "instruction")
    .lifecycle(rex::cvar::Lifecycle::kInitOnly);

// from app/src/me/masseffect/masseffect_native_draws.cpp
REXCVAR_DEFINE_BOOL(banjo_gpu_tess_grid, true, "Banjo",
                    "GPU (non-CPU enhancement): tessellated triangle patches (Nuts & Bolts' water: 33 patches at 16 "
                    "segments, 25,344 vertex invocations a draw, VS n414 1.8-2.9 ms a frame on the console) are drawn "
                    "indexed, one vertex invocation per grid point ((N + 1)(N + 2) / 2 a patch instead of 3 N^2; each "
                    "point is shared by up to six triangles). The index list, built once per patch count, level and "
                    "winding, gives each corner of the old triangle list the grid point it decodes to, in the same "
                    "order (same triangles, same corners, same first vertex). Exact: the domain of a point is "
                    "computed from the same (a, b) with the same operations (banjoTessDomain, bit 30 of the level "
                    "word). Needs a shader package from 2026-10-16 on. In-run A/B target 39")
    .lifecycle(rex::cvar::Lifecycle::kInitOnly);

// from app/src/me/masseffect/masseffect_native_draws.cpp
REXCVAR_DEFINE_BOOL(banjo_gpu_texcoords_unswapped, true, "Banjo",
                    "GPU (non-CPU enhancement, sa2-nx): vertex shaders skip the swapped-texcoord test of every "
                    "texcoord input (the native renderer never swaps them: g_SwappedTexcoords is always 0)")
    .lifecycle(rex::cvar::Lifecycle::kInitOnly);

// from app/src/me/me_native_system.cpp
REXCVAR_DEFINE_BOOL(banjo_gpu_tiles_once, true, "Banjo",
                    "Native renderer (non-CPU enhancement): the scene's two predicated tile passes are drawn once. "
                    "The first pass draws every draw for both tiles (into the first tile's rows and the rows below "
                    "them in the same host images), copies both at each resolve, and the second pass's draws and "
                    "copies are dropped after being checked against what the first pass made for them. See "
                    "TilesOnce in me_native_system.cpp for the conditions and the one visible difference (effects "
                    "that sample the scene across the tile boundary)")
    .lifecycle(rex::cvar::Lifecycle::kInitOnly);

// from app/src/me/masseffect/masseffect_native_draws.cpp
REXCVAR_DEFINE_BOOL(banjo_gpu_vfetch_block, true, "Banjo",
                    "GPU (non-CPU enhancement): a vertex shader with fetches indexed by a computed register (the bone "
                    "palettes of skinned meshes) tests each element's range once and loads its words side by side "
                    "with no branch per word: each word loaded at its index clamped into the buffer and replaced by 0 "
                    "when the index is outside it, one uniform test for an empty buffer. Before, a range test and a "
                    "branch around every 32-bit load (48 per vertex in the 4-bone skinning shaders, ~1,400 NAK "
                    "instructions and 16,500 static cycles). Exact: the same word, or 0, for every word. false = the "
                    "old form (SPEC_CONSTANT_VFETCH_WORDWISE, bit 7, set on those vertex shaders only); a package "
                    "before 2026-10-15 has only the old form. In-run A/B target 29")
    .lifecycle(rex::cvar::Lifecycle::kInitOnly);

// from app/src/me/me_native_system.cpp
REXCVAR_DEFINE_BOOL(banjo_gpu_zcull_greater, false, "Banjo/Enhancements",
                    "Switch (non-CPU enhancement, console trial): ask the driver for ZCULL in the GREATER direction "
                    "(NVK_ZCULL=greater), the one Banjo's reversed-depth scene can use. Culling is conservative, so "
                    "the picture should be the same; false = the driver's default direction (less)")
    .lifecycle(rex::cvar::Lifecycle::kInitOnly);

// from app/src/me/me_native_system.cpp
REXCVAR_DEFINE_BOOL(banjo_mesa_disk_cache_off, true, "Banjo/Enhancements",
                    "Switch (non-CPU enhancement): turn off Mesa's own on-disk shader cache (sdmc:/.mesa). The "
                    "renderer's pipeline cache file (cache/masseffect_native_pipelines.bin) already keeps the compiled "
                    "pipelines, and Mesa's SD-card writes held a lock the ring thread waited on during compiles")
    .lifecycle(rex::cvar::Lifecycle::kInitOnly);

// from app/src/me/masseffect/masseffect_native_draws.cpp
REXCVAR_DEFINE_BOOL(banjo_native_mip_range, true, "Banjo",
                    "Renderer (correctness, non-CPU group): a sampler's range of mip levels follows the console's rule "
                    "(the reference renderer's GetSubresourcesFromFetchConstant): both ends limited by the texture's "
                    "size, level 0 only without a mip address, and from level 1 when the base address is null (the "
                    "texture loader already leaves that level unread). Not met in the scenes tested so far; false = "
                    "as before")
    .lifecycle(rex::cvar::Lifecycle::kInitOnly);

// from app/src/me/masseffect/masseffect_native_draws.cpp
REXCVAR_DEFINE_BOOL(banjo_native_stacked_baseless, true, "Banjo",
                    "Renderer (correctness, non-CPU group): a stacked texture (several 2D layers, sampled as 3D) "
                    "whose fetch constant starts at a mip level above 0 is built from that level, read from the mip "
                    "chain, as the console samples it. The game streams textures in from the small levels and points "
                    "base and mip address at the same memory until the largest level has arrived; reading that "
                    "memory as the largest level put the 64x64 level in a corner of each 128x128 layer and nothing in "
                    "the rest: Banjo's fur mask, hence fur only in rectangular patches. false = as before")
    .lifecycle(rex::cvar::Lifecycle::kInitOnly);

// from app/src/me/masseffect/masseffect_native_draws.cpp
REXCVAR_DEFINE_BOOL(banjo_native_tfetch_filters, true, "Banjo",
                    "Renderer (correctness, non-CPU group): a sampler takes the filters the shader's texture fetch "
                    "instruction asks for (mag / min / mip / anisotropy, each unless the instruction says 'from the "
                    "fetch constant'), as the console does. false = only the fetch constant's filters, as before: "
                    "textures a shader magnifies with its own bilinear filter then come out in hard-edged texels")
    .lifecycle(rex::cvar::Lifecycle::kInitOnly);

// from app/src/me/me_native_system.cpp
REXCVAR_DEFINE_BOOL(banjo_no_draw_pairing, true, "Banjo",
                    "Native renderer (CPU enhancement): skip the Draw* record pairing, which never pairs a draw in "
                    "Banjo (the ring identifies the shaders by itself): no record per draw on the game thread, no "
                    "search per draw on the ring. Same shaders")
    .lifecycle(rex::cvar::Lifecycle::kInitOnly);

// from app/src/me/me_native_system.cpp
REXCVAR_DEFINE_BOOL(banjo_note_shader_fast, true, "Banjo",
                    "Native renderer (CPU enhancement, sa2-nx): the draw threads' shader-object bookkeeping remembers "
                    "finished objects in one shared table (no thread-local lookup, 8x the slots, fewer mutex takes). "
                    "Same outcome")
    .lifecycle(rex::cvar::Lifecycle::kInitOnly);

// from app/src/me/masseffect/masseffect_native_draws.cpp
REXCVAR_DEFINE_INT32(banjo_prewarm_threads, 1, "Banjo",
                     "Native renderer: threads that prewarm the pipeline list (masseffect_native_pipelines_prewarm), "
                     "all at the lowest priority. 1 = as before")
    .range(1, 3)
    .lifecycle(rex::cvar::Lifecycle::kInitOnly);

// from app/src/me/me_native_system.cpp
REXCVAR_DEFINE_BOOL(banjo_records_zero_ahead, true, "Banjo",
                    "Native renderer (CPU enhancement, with banjo_d3d_records; from sa2-nx's sa2_api_ring_zero_ahead): "
                    "the ring of records' free space just past its head is made into cache lines of zeros (DC ZVA on "
                    "the Switch: no DRAM read before the records' stores, which the 8 MB ring, four times the L2, "
                    "otherwise costs on every line; a memset on the PC, so the PC tests cover which words are zeroed)")
    .lifecycle(rex::cvar::Lifecycle::kInitOnly);

// from app/src/me/masseffect/masseffect_native_draws.cpp
REXCVAR_DEFINE_BOOL(banjo_repack_cached, true, "Banjo",
                    "Native renderer (CPU enhancement): k_10_11_11 / k_11_11_10 vertex attributes are converted in a "
                    "cached scratch copy and written to the upload buffer once, instead of converted in place in the "
                    "upload buffer (no CPU cache on the Switch: every word was read back from it). Same bytes")
    .lifecycle(rex::cvar::Lifecycle::kInitOnly);

// from app/src/me/masseffect/masseffect_native_draws.cpp
REXCVAR_DEFINE_BOOL(banjo_ring_bound_plan_memo, true, "Banjo",
                    "Ring thread (CPU enhancement, sa2-nx): the draw's EDRAM bound-range plan (PlanEdramBoundRanges, a "
                    "pure function of its request) is reused when the request equals the previous draw's")
    .lifecycle(rex::cvar::Lifecycle::kInitOnly);

// from app/src/me/masseffect/masseffect_native_draws.cpp
REXCVAR_DEFINE_BOOL(banjo_ring_constants_adaptive, true, "Banjo",
                    "Native renderer (CPU enhancement): banjo_ring_constants_dedupe stops comparing (and keeping its "
                    "shadow copy) for a shader stage whose last 1024 compares found fewer than 16 equal blocks, for "
                    "that stage's next 16384 uploads, then looks again. Same output: it only stops trying")
    .lifecycle(rex::cvar::Lifecycle::kInitOnly);

// from app/src/me/masseffect/masseffect_native_draws.cpp
REXCVAR_DEFINE_BOOL(banjo_ring_constants_dedupe, true, "Banjo",
                    "Native renderer (CPU enhancement): shader constants whose bytes equal the block uploaded last "
                    "reuse it (no upload, no new constant-buffer offset, fewer set-4 rebinds). Same bytes")
    .lifecycle(rex::cvar::Lifecycle::kInitOnly);

// from app/src/me/me_native_system.cpp
REXCVAR_DEFINE_BOOL(banjo_ring_decoder, true, "Banjo",
                    "Native renderer (CPU enhancement): a decoder thread decodes the game's PM4 (packets, register writes, "
                    "shader identification, the tile passes' bookkeeping) and hands the ring thread, now the executor, "
                    "the draws in stream order with the register pages written since the item before; fences, memory "
                    "writes, interrupts and the read pointer stay the executor's, in stream order. Every 1024th draw "
                    "(every 16th with banjo_cpu_verify) the executor's register file is compared with the decoder's. "
                    "In-run A/B target 43 (the off half: the decoder waits for each item, as one thread did)")
    .lifecycle(rex::cvar::Lifecycle::kInitOnly);

// from app/src/me/masseffect/masseffect_native_targets.cpp
REXCVAR_DEFINE_BOOL(banjo_ring_edram_memo, true, "Banjo",
                    "Native renderer (CPU enhancement): a draw with the same render-target state as the previous draw "
                    "reuses its EDRAM preparation (only when the full path would do no work: same images, tiles owned "
                    "in the same epoch, nothing pending; self-checked against the full path)")
    .lifecycle(rex::cvar::Lifecycle::kInitOnly);

// from app/src/me/me_native_system.cpp
REXCVAR_DEFINE_BOOL(banjo_ring_estimator_reason, true, "Banjo",
                    "Ring thread (CPU enhancement, sa2-nx): the draw-extent estimator keeps its reject reason as a "
                    "pointer to the literal instead of a std::string")
    .lifecycle(rex::cvar::Lifecycle::kInitOnly);

// from app/src/me/me_native_system.cpp
REXCVAR_DEFINE_BOOL(banjo_ring_identity_once, true, "Banjo",
                    "Native renderer (CPU enhancement): a draw asks once whether its vertex shader entry matches the "
                    "loaded program (four lookups before). Same answers")
    .lifecycle(rex::cvar::Lifecycle::kInitOnly);

// from app/src/me/masseffect/masseffect_native_draws.cpp
REXCVAR_DEFINE_BOOL(banjo_ring_index_epoch, true, "Banjo",
                    "Native renderer (CPU enhancement): the index cache matches index ranges of any size by address "
                    "within a synchronization epoch, as it already did above 16 KB (no XXH3 of every draw's indices; "
                    "self-checked)")
    .lifecycle(rex::cvar::Lifecycle::kInitOnly);

// from app/src/me/masseffect/masseffect_native_draws.cpp
REXCVAR_DEFINE_BOOL(banjo_ring_index_persistent, true, "Banjo",
                    "Native renderer (CPU enhancement): a 16-bit index range keeps its converted copy across frames in "
                    "the persistent arena of banjo_ring_vertex_persistent, under the same proof as a vertex block (the "
                    "same synchronization interval, or its bytes fingerprinted again), instead of being converted and "
                    "copied into the upload buffer on every frame. The first 4096 arena uses (all of them with "
                    "banjo_cpu_verify) are converted again and compared. In-run A/B target 25")
    .lifecycle(rex::cvar::Lifecycle::kInitOnly);

// from app/src/me/masseffect/masseffect_native_draws.cpp
REXCVAR_DEFINE_BOOL(banjo_ring_memexport_bounds, true, "Banjo",
                    "Native renderer (CPU enhancement): vertex streams that overlap no memexport mirror skip the walk "
                    "over every mirror (a sorted index of the mirrors answers it). Same redirections")
    .lifecycle(rex::cvar::Lifecycle::kInitOnly);

// from app/src/me/masseffect/masseffect_native_draws.cpp
REXCVAR_DEFINE_BOOL(banjo_ring_pmull_fingerprint, true, "Banjo",
                    "Native renderer (CPU enhancement, ARM only): where masseffect_native_fingerprint_mode = 2 hashes with "
                    "the CRC32 pair, a 64-bit CRC folded with PMULL carry-less multiplies takes its place "
                    "(banjo_pmull_fingerprint.h): half the instructions per byte on the A57, the same guarantees "
                    "(every change under 64 bits seen, otherwise 2^-64). Checked against its bit-by-bit reference on "
                    "the first 256 calls and 1 in 65536 after (1 in 64 with banjo_cpu_verify); a difference switches it "
                    "off for the session. No in-run A/B (fingerprints are compared across draws): A/B by toml")
    .lifecycle(rex::cvar::Lifecycle::kInitOnly);

// from app/src/me/me_native_system.cpp
REXCVAR_DEFINE_BOOL(banjo_ring_registers_in_place, true, "Banjo",
                    "Native renderer (CPU enhancement): a proven rectangle list changes the two registers the proof "
                    "needs in the ring's register file and puts them back, instead of copying the whole register file "
                    "for every rectangle list. Same proof")
    .lifecycle(rex::cvar::Lifecycle::kInitOnly);

// from app/src/me/masseffect/masseffect_native_draws.cpp
REXCVAR_DEFINE_BOOL(banjo_ring_sampler_fast, true, "Banjo",
                    "Native renderer (CPU enhancement): a hit of the per-register sampler cache compares the fetch "
                    "constant in line and writes 1/size from the entry instead of dividing on every draw. Same words")
    .lifecycle(rex::cvar::Lifecycle::kInitOnly);

// from app/src/me/me_native_system.cpp
REXCVAR_DEFINE_BOOL(banjo_ring_shader_load_memo, true, "Banjo",
                    "Native renderer (CPU enhancement): a shader program loaded again from the same address with the "
                    "same words takes its identification from a memo by address (one compare) instead of being copied "
                    "three times and hashed. The first 4096 uses, all in verify mode, are checked against the content "
                    "memo")
    .lifecycle(rex::cvar::Lifecycle::kInitOnly);

// from app/src/me/masseffect/masseffect_native_targets.cpp
REXCVAR_DEFINE_BOOL(banjo_ring_target_memo, true, "Banjo",
                    "Native renderer (CPU enhancement, sa2-nx): render-target and depth-target lookups answered from "
                    "a 4-slot memo of their inputs (the maps never drop an entry: same inputs, same image)")
    .lifecycle(rex::cvar::Lifecycle::kInitOnly);

// from app/src/me/masseffect/masseffect_native_draws.cpp
REXCVAR_DEFINE_BOOL(banjo_ring_vertex_containment, true, "Banjo",
                    "Native renderer (CPU enhancement, sasrt-nx): a draw's vertex window inside a larger copy of the "
                    "same vertex buffer already in this upload buffer reuses it instead of copying again (large ranges, "
                    "the dedupe's rules; the first 4096 reuses, all in verify mode, checked against guest memory)")
    .lifecycle(rex::cvar::Lifecycle::kInitOnly);

// from app/src/me/masseffect/masseffect_native_draws.cpp
REXCVAR_DEFINE_BOOL(banjo_ring_vertex_epoch, true, "Banjo",
                    "Native renderer (CPU enhancement): within a synchronization interval a vertex window of any size "
                    "is matched to its earlier copy by address (the rule the windows above 16 KB, their containment "
                    "and the index cache already use), without a sampled fingerprint on every draw; containment for "
                    "every size too. Not for ranges in the command buffer pages. The first 4096 small reuses, all in "
                    "verify mode, compared with guest memory")
    .lifecycle(rex::cvar::Lifecycle::kInitOnly);

// from app/src/me/masseffect/masseffect_native_draws.cpp
REXCVAR_DEFINE_BOOL(banjo_ring_vertex_lock_rule, false, "Banjo",
                    "Native renderer (CPU enhancement): a persistent vertex block (banjo_ring_vertex_persistent) whose "
                    "memory pages no Direct3D vertex or index buffer Lock has touched since its last fingerprint keeps "
                    "that fingerprint without reading its bytes again. 1 in 64 such uses still reads and compares (every "
                    "one with banjo_cpu_verify); a difference switches the rule off for the session. In-run A/B "
                    "target 23")
    .lifecycle(rex::cvar::Lifecycle::kInitOnly);

// from app/src/me/masseffect/masseffect_native_draws.cpp
REXCVAR_DEFINE_BOOL(banjo_ring_vertex_persistent, true, "Banjo",
                    "Native renderer (CPU enhancement): a vertex window whose bytes were the same in three frames keeps "
                    "its converted copy in a persistent buffer; each later use fingerprints all its guest bytes once per "
                    "synchronization interval instead of copying them (the first 4096 uses, all in verify mode, compared "
                    "byte by byte)")
    .lifecycle(rex::cvar::Lifecycle::kInitOnly);

// from app/src/me/masseffect/masseffect_native_draws.cpp
REXCVAR_DEFINE_BOOL(banjo_ring_vs_hash_given, true, "Banjo",
                    "Native renderer (CPU enhancement, step 7 of docs/d3d-full-replacement.md): the vertex input cache's "
                    "key takes the XXH3 of the vertex program the ring computed when the program was loaded instead of "
                    "hashing the whole program again on every draw. The first 4096 keys (all with banjo_cpu_verify) "
                    "hash it again and compare. In-run A/B target 44")
    .lifecycle(rex::cvar::Lifecycle::kInitOnly);

// from app/src/me/me_native_system.cpp
REXCVAR_DEFINE_BOOL(banjo_ring_wait_vblank, true, "Banjo",
                    "Native renderer (CPU enhancement): a long WAIT_REG_MEM sleeps until the next vblank interrupt or "
                    "submission (or 250 us) instead of polling every 50 us. Same results, fewer wake-ups")
    .lifecycle(rex::cvar::Lifecycle::kInitOnly);

// from app/src/me/masseffect/masseffect_native_draws.cpp
REXCVAR_DEFINE_BOOL(banjo_vertices_base_zero_r0, true, "Banjo",
                    "Ring thread: draws whose vertex shader reads r0 also take the base-zero vertex binding (one "
                    "upload-buffer binding per command buffer instead of one per draw), the vertex index base "
                    "compensated so r0 is unchanged")
    .lifecycle(rex::cvar::Lifecycle::kInitOnly);

// from app/src/me/masseffect/masseffect_native_draws.cpp
REXCVAR_DEFINE_BOOL(masseffect_native_diag_reuse, true, "MASSEFFECT",
                    "Native renderer (measurement only): counts how many new textures have the "
                    "same content and shape as another live one in the cache (the game reloads packs at another address) "
                    "and how many of those other ones have gone unused for more than 120 frames. Changes nothing. false = no "
                    "counting")
    .lifecycle(rex::cvar::Lifecycle::kInitOnly);

// from app/src/me/masseffect/masseffect_native_draws.cpp
REXCVAR_DEFINE_BOOL(masseffect_native_fast_copy, false, "Mass Effect",
                    "Vertex copy into the upload buffer: 64 bytes per iteration with the guest source prefetched ahead "
                    "(the guest data is cold: written frames ago by another core). Same bytes; checked against the plain "
                    "loop for the first masseffect_native_fast_copy_verify copies")
    .lifecycle(rex::cvar::Lifecycle::kInitOnly);

// from app/src/me/me_native_system.cpp
REXCVAR_DEFINE_BOOL(masseffect_native_fast_pair, false, "Mass Effect",
                    "Ring: draw/record pairing without the cold cache lines and locks: record start addresses in a "
                    "compact array (the best record of a packet is found in two 32-byte rows), object -> library entry "
                    "through a lock-free table, no draw-queue mutex per unpaired draw, prefetch while draining")
    .lifecycle(rex::cvar::Lifecycle::kInitOnly);

// from app/src/me/me_native_system.cpp
REXCVAR_DEFINE_BOOL(masseffect_native_pm4_fast, false, "Mass Effect",
                    "Ring: runs of constant/fetch register writes (type 0, SET_CONSTANT2/SET_SHADER_CONSTANTS, "
                    "LOAD_ALU_CONSTANT) are byte-swapped, compared and stored four words at a time with NEON "
                    "straight from the guest words; same register contents and generation bumps")
    .lifecycle(rex::cvar::Lifecycle::kInitOnly);

// from app/src/me/me_native_system.cpp
REXCVAR_DEFINE_INT32(masseffect_native_verify_n, 2048, "Mass Effect",
                     "Self-check of the switches above: the old and the new path are both evaluated for the first N "
                     "uses and compared; any difference logs DIFFERENCE and turns that switch off. 0 = no check")
    .range(0, 2147483647)  // banjo-nx: banjo_cpu_verify checks every use
    .lifecycle(rex::cvar::Lifecycle::kInitOnly);

// The remaining native-renderer cvars (iOS build 22): the linker's second
// batch of undefined FLAGS_*_storage_() symbols showed the first 84 were
// not all of them, so every REXCVAR_DEFINE from the excluded sources is
// defined here. Same reasoning as above: verbatim copies, renderer off.

// from app/src/me/me_native_system.cpp
REXCVAR_DEFINE_INT32(banjo_ab_target, 1, "Banjo",
                     "banjo_direct_state_ab_s: which enhancement the A/B switches (1 = banjo_direct_state, 2 = "
                     "banjo_ring_edram_memo, 3 = banjo_ring_constants_dedupe, 4 = banjo_gpu_proof_tess_leftover, 5 = "
                     "banjo_gpu_edram4_color_consumer, 6 = banjo_gpu_edram4_alias_by_shape, 7 = "
                     "banjo_gpu_proof_triangle, 8 = banjo_gpu_edram4_copy_batch, 9 = banjo_gpu_tiles_once, 10 = all of "
                     "4 to 9, 11 = banjo_ring_vertex_persistent, 12 = banjo_ring_shader_load_memo, 13 = "
                     "banjo_ring_vertex_epoch, 14 = banjo_gpu_dead_raster, 15 = banjo_gpu_rect_split, 16 = "
                     "masseffect_native_deferred_recording, which has to be on, 17 = banjo_gpu_proof_depth_only, 18 = "
                     "banjo_gpu_edram4_split_tiles, 19 = the native Direct3D draw path, banjo_d3d_native_draw_*, 20 = the "
                     "ring's use of the Clear markers of banjo_d3d_api_clear, 21 = the Resolve markers of banjo_d3d_api_resolve, "
                     "22 = banjo_gpu_skip_dead_draws, 23 = banjo_ring_vertex_lock_rule, 24 = banjo_ring_texture_invalidate_range, 25 = banjo_ring_index_persistent, "
                     "26 = banjo_gpu_early_alpha, 27 = banjo_gpu_texture_signs_per_slot, 28 = banjo_gpu_edram4_clear_merge, 29 = banjo_gpu_vfetch_block, 30 = banjo_gpu_branchless_select, 31 = banjo_gpu_bool_spec, "
                     "32 = banjo_gpu_stencil_fetch_3d, 33 = banjo_gpu_edram4_lean_barriers, 36 = banjo_gpu_resolve_clear_merge, "
                     "37 = banjo_gpu_pred_select, 38 = banjo_gpu_pred_select_ps, 39 = banjo_gpu_tess_grid, 40 = 29 and 37 "
                     "to 39 together, 41 = banjo_ring_core's pin, 42 = (removed: the ring prover), 43 = banjo_ring_decoder, 44 = "
                     "banjo_ring_vs_hash_given, 45 = banjo_d3d_records, 46 = banjo_d3d_records_native, 47 = "
                     "banjo_d3d_host_submit, 48 = (removed: banjo_ring_prover_fine), 49 = banjo_gpu_clamp_cbuf, 50 = "
                     "banjo_gpu_sign_mask_skip, 51 = banjo_gpu_vs_outputs_unwritten, 52 = banjo_gpu_bone_padding, 53 = "
                     "banjo_gpu_robustness_off, 54 = banjo_gpu_edram_checks_cpu, 55 = 49-54 together, "
                     "56 = banjo_gpu_literals_cbuf, "
                     "57 = banjo_gpu_stencil_clear_partial, "
                     "70 = package 26's round together (56-69))")
    .range(1, 70)
    .lifecycle(rex::cvar::Lifecycle::kInitOnly);
// from app/src/me/masseffect/masseffect_deferred_recording.cpp
REXCVAR_DEFINE_INT32(banjo_deferred_core, 2, "Banjo",
                     "masseffect_native_deferred_recording: the worker thread is pinned to this core (-1 = left "
                     "where it was created)")
    .range(-1, 2)
    .lifecycle(rex::cvar::Lifecycle::kInitOnly);
// from app/src/me/me_native_system.cpp
REXCVAR_DEFINE_INT32(banjo_diag_clear_padding, 0, "Banjo",
                     "Diagnostic for banjo_d3d_api_clear: 1 = the pitch padding and the rest of the last tile row that "
                     "a widened Clear takes are filled with magenta or a depth of 0.37 in the view's image right after "
                     "the clear: anything that read them would show (the picture has to be the same as with the key "
                     "off; compare the halves of banjo_ab_target = 20). 0 = off")
    .range(0, 1);
// from app/src/me/masseffect/masseffect_native_draws.cpp
REXCVAR_DEFINE_INT32(banjo_diag_gpu_groups, 0, "Banjo",
                     "Native renderer (measurement only): the GPU time report splits every pass by the state of its "
                     "draws: 1 = alpha test / blend / depth write / depth test / no color write, 2 = also by pixel "
                     "shader. Adds one timestamp per change of group")
    .lifecycle(rex::cvar::Lifecycle::kInitOnly);
// from app/src/me/masseffect/masseffect_native_targets.cpp
REXCVAR_DEFINE_BOOL(banjo_diag_import9_steps, false, "Banjo",
                    "Diagnostic (package 26): every 9-pass EDRAM depth import gets a GPU interval per step in the "
                    "'GPU time by pass' report: VS 70 = the depth step, 71-78 = stencil bits 0-7, 79 = the pass end, "
                    "80 = from the pass end to the next mark; PS = the import's tile count. Two timestamps more per "
                    "step; off = as before")
    .lifecycle(rex::cvar::Lifecycle::kInitOnly);
// from app/src/me/masseffect/masseffect_native_draws.cpp
REXCVAR_DEFINE_BOOL(banjo_diag_no_mips, false, "Banjo",
                    "Diagnostic: every sampler stays on its base level (to tell a wrong mip level from a wrong texture)")
    .lifecycle(rex::cvar::Lifecycle::kInitOnly);
// from app/src/me/me_native_system.cpp
REXCVAR_DEFINE_INT32(banjo_diag_ps_alpha, -1, "Banjo",
                     "Diagnostic (heavy scene shaders, 2026-10-15): for the draws of this pixel shader number, the alpha "
                     "test (RB_COLORCONTROL function and enable, RB_ALPHA_REF) and the pixel constants c12 and c50, "
                     "counted by kind every 10 s. -1 = off")
    .range(-1, 65535);
// from app/src/me/me_native_system.cpp
REXCVAR_DEFINE_BOOL(banjo_diag_records_check_all, false, "Banjo",
                    "Diagnostic (PC tests of banjo_d3d_records): every record is checked against its packets at the "
                    "call and again by the decoder, without banjo_cpu_verify (which runs every native draw on a device "
                    "copy, so the native draw path's own records are not made there)")
    .lifecycle(rex::cvar::Lifecycle::kInitOnly);
// from app/src/me/me_native_system.cpp
REXCVAR_DEFINE_INT32(banjo_diag_ring_slow_us, 0, "Nuts&Bolts/Graphics",
                     "Diagnostic: the ring thread spins this many microseconds before every draw, so a PC run has the "
                     "console's balance (the ring behind, the game a frame ahead and waiting). 0 = off")
    .range(0, 1000);
// from app/src/me/masseffect/masseffect_native_draws.cpp
REXCVAR_DEFINE_STRING(banjo_diag_shader_asm, "", "Banjo",
                      "Measurement: for these pixel shaders (a list such as '538,449,201'; 'v173' names a vertex "
                      "shader drawn without a pixel shader) the banjo_diag_shader_stats copy also captures the "
                      "driver's internal representations (NVK: NIR and NAK assembly) into shader_asm/ next to the "
                      "executable. Needs vulkan_pipeline_executable_info = true; works with banjo_diag_shader_stats "
                      "empty too. Empty = off")
    .lifecycle(rex::cvar::Lifecycle::kInitOnly);
// from app/src/me/masseffect/masseffect_native_draws.cpp
REXCVAR_DEFINE_STRING(banjo_diag_shader_stats, "", "Banjo",
                      "Measurement: log the driver's statistics (registers, max warps per SM, instructions, static "
                      "cycles, spills, code size) of each shader's first pipeline: 'all', or a list of pixel shader "
                      "numbers such as '536,447,555'. Needs vulkan_pipeline_executable_info = true. Each costs one "
                      "extra pipeline compile on the ring; empty = off")
    .lifecycle(rex::cvar::Lifecycle::kInitOnly);
// from app/src/me/masseffect/masseffect_native_targets.cpp
REXCVAR_DEFINE_INT32(banjo_diag_split_tiles, 0, "Banjo",
                     "Diagnostic for banjo_gpu_edram4_split_tiles: 1 = every split tile is healed right after the draw "
                     "that made it (the heal path runs every time; the picture has to be the same as with the key "
                     "off). 2 = the rest of every new split tile is filled, in its owner's image, with magenta or a "
                     "depth of 0.37: anything that read it without healing first would show (the picture has to be "
                     "the same too). 0 = off")
    .range(0, 2);
// from app/src/me/masseffect/masseffect_native_draws.cpp
REXCVAR_DEFINE_BOOL(banjo_diag_vertex_overlap, false, "Banjo",
                    "Diagnostic: banjo_ring_vertex_persistent reports how many of the bytes it fingerprints whole are "
                    "bytes of another window it already fingerprinted in the same synchronization interval (what a "
                    "proof shared between overlapping windows would save)");
// from app/src/me/masseffect/masseffect_native_draws.cpp
REXCVAR_DEFINE_BOOL(banjo_diag_vertex_persistent_check, false, "Banjo",
                    "Diagnostic: banjo_ring_vertex_persistent fingerprints the guest's bytes again on every use it takes "
                    "as proven without reading them (same synchronization interval, or submitted before the last "
                    "read) and compares with the fingerprint its block was made from. Cheap enough for the game to keep "
                    "its speed, which the uses proven by submission need (banjo_cpu_verify, which compares bytes, slows "
                    "the ring until the game no longer runs ahead)")
    .lifecycle(rex::cvar::Lifecycle::kInitOnly);
// from app/src/me/masseffect/masseffect_native_draws.cpp
REXCVAR_DEFINE_BOOL(banjo_diag_vertex_union, false, "Banjo",
                    "Diagnostic (sasrt-nx): the vertex bytes the draws use, how many no earlier draw of the same upload "
                    "buffer covered, and how many lie inside one earlier copy of the same buffer (every 10 s)")
    .lifecycle(rex::cvar::Lifecycle::kInitOnly);
// from app/src/me/masseffect/masseffect_deferred_recording.cpp
REXCVAR_DEFINE_BOOL(banjo_diag_vk_calls, false, "Banjo",
                    "Measurement: count every Vulkan command the renderer records (per Swap, in the 10 s report), "
                    "with its barriers (image, buffer and memory barriers, layout changes, barriers whose access "
                    "masks include MEMORY_READ / MEMORY_WRITE: on NVK a full cache flush, ALL_COMMANDS stages) and "
                    "render passes by their depth and colour load and store operations. Changes no command")
    .lifecycle(rex::cvar::Lifecycle::kInitOnly);
// from app/src/me/me_native_system.cpp
REXCVAR_DEFINE_INT32(banjo_direct_state_ab_s, 0, "Banjo",
                     "Measurement: the enhancement banjo_ab_target names turns itself off and on every N seconds (at a "
                     "Swap) and the ring timer reports the two halves separately ('ring thread A/B'), so one run gives "
                     "both under the same load and scenes. 0 = no A/B (play)")
    .range(0, 3600)
    .lifecycle(rex::cvar::Lifecycle::kInitOnly);
// from app/src/me/me_native_system.cpp
REXCVAR_DEFINE_INT32(banjo_direct_state_keep_swaps, 3, "Banjo",
                     "banjo_direct_state: Swaps a record stays in the ring after the ring indexed it (then the side "
                     "store keeps its head while its marker is in the command buffer). 0 = test the side store")
    .range(0, 16)
    .lifecycle(rex::cvar::Lifecycle::kInitOnly);
// from app/src/me/masseffect/masseffect_native_draws.cpp
REXCVAR_DEFINE_BOOL(banjo_gpu_bool_spec_async, true, "Banjo",
                    "banjo_gpu_bool_spec: a pipeline with specialised bools that does not exist yet is created by a "
                    "background thread (at the prewarm's priority) while its draws use the generic pipeline (the same "
                    "pixels); false = the ring creates it at once, like any new pipeline (a stop of up to ~1 s on the "
                    "console for a material shader)")
    .lifecycle(rex::cvar::Lifecycle::kInitOnly);
// from app/src/me/masseffect/masseffect_native_targets.cpp
REXCVAR_DEFINE_BOOL(banjo_gpu_edram4_alias_by_shape, true, "Banjo",
                    "Native renderer (non-CPU enhancement): a redirected depth clear drawn through a 4x view finds the "
                    "1x view of the same memory by its shape (same base, format and tile pitch) when none has been "
                    "learned from a transfer. Nuts & Bolts' first shadow map: its clear view is the raster-grid kind, "
                    "which the learning never matched, so the clear was drawn and 768 tiles converted every frame")
    .lifecycle(rex::cvar::Lifecycle::kInitOnly);
// from app/src/me/masseffect/masseffect_native_targets.cpp
REXCVAR_DEFINE_BOOL(banjo_gpu_edram4_color_consumer, true, "Banjo",
                    "Native renderer (non-CPU enhancement): the colour half of a redirected depth + colour Clear goes "
                    "straight into the view that pulled its tiles the last two times (as the depth half already "
                    "does), which then owns them: the scene's first draw moves no colour tile (768 a frame from the "
                    "1x views into the scene's view before)")
    .lifecycle(rex::cvar::Lifecycle::kInitOnly);
// from app/src/me/masseffect/masseffect_native_targets.cpp
REXCVAR_DEFINE_BOOL(banjo_gpu_edram4_lean_barriers, true, "Banjo",
                    "Native renderer (non-CPU enhancement): no full barrier before and after the EDRAM clear passes "
                    "(redirected and resolve clears, the tiles-once clear, colour-0 halves, stencil clears). Their "
                    "render pass orders them already: its begin waits for all earlier commands and makes earlier "
                    "attachment and copy writes visible, its end makes the clear visible to shaders, copies and later "
                    "passes; a pending batch of compute transfers gets its own barrier first (compute writes are not in "
                    "the pass's scope). The same clears, values and order of access. In-run A/B target 33")
    .lifecycle(rex::cvar::Lifecycle::kInitOnly);
// from app/src/me/masseffect/masseffect_native_targets.cpp
REXCVAR_DEFINE_BOOL(banjo_gpu_stencil_clear_partial, true, "Banjo",
                    "Native renderer (non-CPU enhancement, package 26): a draw proven to replace the stencil of a "
                    "rectangle without reading it (Direct3D's Clear: test ALWAYS, REPLACE or ZERO, write mask 0xFF, "
                    "the rectangle covered whole) no longer fetches the deferred stencil of every tile of its view "
                    "first. Tiles inside the rectangle need none (the draw replaces all of it), tiles it does not "
                    "touch keep their deferred stencil (fetched by the first draw that reads them, as for any draw), "
                    "and only the tiles it covers in part are fetched, one clipped pass per strip of them. The once a "
                    "frame 96-tile fetch before the 96x96 Clear in the levels and the 512-tile one before the 512x512 "
                    "Clear of the screen after the title. In-run A/B target 57")
    .lifecycle(rex::cvar::Lifecycle::kInitOnly);
// from app/src/me/masseffect/masseffect_native_draws.cpp
REXCVAR_DEFINE_BOOL(banjo_gpu_texture_signs_per_slot, true, "Banjo",
                    "GPU (non-CPU enhancement): a draw with signed, biased or gamma textures keeps the per-fetch sign "
                    "and gamma code only in the fetches of the fetch constants whose texture has them; the pipeline's "
                    "specialization constant 61 folds every other fetch to the path it takes anyway (packed signs 0: "
                    "the texel as sampled). Exact: a fetch constant whose texture words all have packed signs 0 gives "
                    "0 at run time too. The heavy material shaders have ~30 fetches and one or two such textures. "
                    "Needs a shader package from 2026-10-15 on (older ones ignore constant 61). In-run A/B target 27")
    .lifecycle(rex::cvar::Lifecycle::kInitOnly);
// from app/src/me/masseffect/masseffect_native_draws.cpp
REXCVAR_DEFINE_BOOL(banjo_gpu_vs_outputs_unwritten, true, "Banjo",
                    "GPU (non-CPU enhancement): a vertex output the pipeline's pixel shader does not read (constant "
                    "60) is not written at all, instead of written as 0, so the driver drops its store and its "
                    "attribute (the 4-bone skinning shaders stored 16 zero attributes a vertex). false = "
                    "SPEC2_OUTPUTS_WRITE_ZERO. In-run A/B target 51")
    .lifecycle(rex::cvar::Lifecycle::kInitOnly);
// from app/src/me/masseffect/masseffect_native_draws.cpp
REXCVAR_DEFINE_BOOL(banjo_native_alpha_to_mask_test, true, "Nuts&Bolts/Graphics",
                    "Native renderer: draw alpha-to-coverage (RB_COLORCONTROL alpha to mask) as an alpha test at 0.5");
// from app/src/me/masseffect/masseffect_native_targets.cpp
REXCVAR_DEFINE_BOOL(banjo_native_edram4_skip_unsupported, true, "Nuts&Bolts/Graphics",
                    "Native renderer: when the previous content of EDRAM tiles cannot be converted for a draw's target "
                    "(e.g. 2x MSAA <-> 1x), draw anyway over the target's own content instead of dropping the draw");
// from app/src/me/masseffect/masseffect_native_draws.cpp
REXCVAR_DEFINE_BOOL(banjo_native_memexport, true, "Nuts&Bolts/Graphics",
                    "Native renderer: emulate memory export (vertex shaders that write vertex data for later draws: "
                    "water, animated meshes). Written to the upload buffer and copied to guest memory when the GPU is "
                    "done with that submission, so the draws that read it see it a few frames later");
// from app/src/me/masseffect/masseffect_native_draws.cpp
REXCVAR_DEFINE_BOOL(banjo_native_memexport_log, false, "Nuts&Bolts/Graphics",
                    "Diagnostic: log the memory export streams of memexport vertex shaders and the draws whose vertex "
                    "buffers lie in what they wrote (memexport is not emulated by the native renderer)");
// from app/src/me/masseffect/masseffect_native_targets.cpp
REXCVAR_DEFINE_BOOL(banjo_native_park_resolved, true, "Nuts&Bolts/Graphics",
                    "Native renderer: keep resolved textures whose address is reused with another size/format and "
                    "reuse them, instead of destroying them behind a full GPU wait")
    .lifecycle(rex::cvar::Lifecycle::kInitOnly);
// from app/src/me/masseffect/masseffect_native_targets.cpp
REXCVAR_DEFINE_BOOL(banjo_native_partial_resolve_inside, true, "Banjo",
                    "Renderer (correctness, non-CPU group, sa2-nx): a resolve is a later rectangle of an existing "
                    "resolved texture only when it declares that texture's height (or the rows left below its advanced "
                    "base) and its rectangle lies inside it; a "
                    "whole texture allocated a few pages above a freed one gets its own texture instead of being "
                    "written into the old one")
    .lifecycle(rex::cvar::Lifecycle::kInitOnly);
// from app/src/me/masseffect/masseffect_native_targets.cpp
REXCVAR_DEFINE_INT32(banjo_native_resolved_budget_mb, 128, "Banjo",
                     "banjo_native_resolved_retire_idle: above this many MB of resolved textures, those the game "
                     "keeps reading long after drawing them (cached shadow atlases, textures drawn once) are released "
                     "too once idle for banjo_native_resolved_idle_frames; below it they stay. One scene of Nuts & "
                     "Bolts holds about 33 MB. 0 = no budget (they go only when an allocation fails)");
// from app/src/me/masseffect/masseffect_native_targets.cpp
REXCVAR_DEFINE_INT32(banjo_native_resolved_idle_frames, 3600, "Banjo",
                     "Presented frames without a resolve or a read after which banjo_native_resolved_retire_idle "
                     "releases a resolved texture (3600 is two minutes at 30 fps; at least 120)");
// from app/src/me/masseffect/masseffect_native_targets.cpp
REXCVAR_DEFINE_BOOL(banjo_native_resolved_retire_idle, true, "Banjo",
                    "Renderer (non-CPU group, sa2-nx): a resolved texture nothing resolved to or read for "
                    "banjo_native_resolved_idle_frames presented frames is released (the game freed its render "
                    "target's texture long ago). Without it every address ever resolved to keeps its image for the "
                    "whole session and GPU memory fills up in long sessions")
    .lifecycle(rex::cvar::Lifecycle::kInitOnly);
// from app/src/me/masseffect/masseffect_native_draws.cpp
REXCVAR_DEFINE_BOOL(banjo_native_skip_indexed, false, "Nuts&Bolts/Graphics",
                    "Diagnostic: skip the draws whose vertex shader reads vertex buffers by a computed index (skinning)");
// from app/src/me/masseffect/masseffect_native_draws.cpp
REXCVAR_DEFINE_STRING(banjo_native_skip_vs, "", "Nuts&Bolts/Graphics",
                      "Diagnostic: comma-separated library numbers of vertex shaders whose draws are skipped");
// from app/src/me/masseffect/masseffect_native_draws.cpp
REXCVAR_DEFINE_BOOL(banjo_native_tess_flip, false, "Nuts&Bolts/Graphics",
                    "Native renderer: reverse the winding of the triangles of tessellated patches (banjoTessDomain)");
// from app/src/me/masseffect/masseffect_native_draws.cpp
REXCVAR_DEFINE_INT32(banjo_native_textures_reserve_mb, 192, "Nuts&Bolts/Graphics",
                     "Native renderer (stability): MB of the GPU memory budget kept free. Below it cold textures "
                     "are evicted as at the texture cache's limit; below half of it a batch of them. 0 = off")
    .range(0, 1024)
    .lifecycle(rex::cvar::Lifecycle::kInitOnly);
// from app/src/me/masseffect/masseffect_native_draws.cpp
REXCVAR_DEFINE_INT32(banjo_pipeline_cache_max_mb, 128, "Banjo",
                     "Native renderer: the pipeline cache part of cache/masseffect_native_pipelines.bin is loaded only "
                     "if it was built with the shader package in use and is at most this many MB; otherwise the "
                     "session starts with an empty cache (the prewarm list is kept and compiles it again), so entries of "
                     "old packages do not pile up")
    .range(16, 1024)
    .lifecycle(rex::cvar::Lifecycle::kInitOnly);
// from app/src/me/masseffect/masseffect_native_draws.cpp
REXCVAR_DEFINE_INT32(banjo_prewarm_threads_rebuild, 1, "Banjo",
                     "Native renderer: prewarm threads when the session starts without the file's pipeline cache "
                     "(none yet, another shader package, or over banjo_pipeline_cache_max_mb), i.e. when the list is "
                     "compiled for real; banjo_prewarm_threads otherwise (the larger of the two is used)")
    .range(1, 3)
    .lifecycle(rex::cvar::Lifecycle::kInitOnly);
// from app/src/me/me_native_system.cpp
REXCVAR_DEFINE_INT32(banjo_renderdoc_capture_s, 0, "Nuts&Bolts/Graphics",
                     "Diagnostic: this many seconds after the renderer starts, ask RenderDoc (when its layer is loaded) "
                     "to capture one frame into capturas/rdc next to the exe (0 = off)");
// from app/src/me/me_native_system.cpp
REXCVAR_DEFINE_INT32(banjo_ring_core, 1, "Banjo",
                     "Native renderer: the ring thread is pinned to this core (its affinity mask reduced to it). -1 = "
                     "the process's whole mask, as before. In-run A/B target 41 switches between the pin and the "
                     "whole mask")
    .range(-1, 2)
    .lifecycle(rex::cvar::Lifecycle::kInitOnly);
// from app/src/me/me_native_system.cpp
REXCVAR_DEFINE_INT32(banjo_ring_decoder_core, 2, "Banjo",
                     "banjo_ring_decoder: the core the decoder thread is pinned to (-1: the process's whole mask). The "
                     "executor stays on banjo_ring_core's")
    .range(-1, 2)
    .lifecycle(rex::cvar::Lifecycle::kInitOnly);
// from app/src/me/me_native_system.cpp
REXCVAR_DEFINE_BOOL(banjo_ring_sync_fences, true, "Banjo",
                    "Native renderer (correctness of the same-frame reuse): fence writes, memory writes and interrupts in "
                    "the stream end the reuse of vertex and index copies made before them")
    .lifecycle(rex::cvar::Lifecycle::kInitOnly);
// from app/src/me/masseffect/masseffect_native_draws.cpp
REXCVAR_DEFINE_BOOL(banjo_ring_texture_invalidate_range, true, "Banjo",
                    "Native renderer (CPU enhancement): a resolve that changes the texture an address is sampled from "
                    "clears only the sampler cache entries whose texture memory (base level and mips, sized at 16 bytes "
                    "a texel on 32x32 tiles: never smaller than the real one) can overlap the resolved range, instead of "
                    "the whole cache. Verify mode prepares every entry the whole-cache rule would have cleared and "
                    "compares; a difference switches the rule off. In-run A/B target 24")
    .lifecycle(rex::cvar::Lifecycle::kInitOnly);
// from app/src/me/masseffect/masseffect_native_draws.cpp
REXCVAR_DEFINE_INT32(banjo_ring_vertex_persistent_mb, 64, "Banjo",
                     "banjo_ring_vertex_persistent: size of the persistent vertex buffer in MB. When it fills, every "
                     "block is given up and it starts over")
    .range(8, 512)
    .lifecycle(rex::cvar::Lifecycle::kInitOnly);
// from app/src/me/masseffect/masseffect_native_draws.cpp
REXCVAR_DEFINE_BOOL(banjo_ring_vertex_persistent_submitted, true, "Banjo",
                    "banjo_ring_vertex_persistent: a block whose bytes were read stays proven, past synchronization "
                    "points, for the draws the game had already submitted at that moment (their vertices were final and "
                    "stay untouched until the GPU has run them). false = bytes read again after every synchronization "
                    "point")
    .lifecycle(rex::cvar::Lifecycle::kInitOnly);
// from app/src/me/masseffect/masseffect_native_draws.cpp
REXCVAR_DEFINE_BOOL(banjo_ring_vertex_proven_first, true, "Banjo",
                    "Native renderer (CPU enhancement): a vertex window already proven in the persistent arena for "
                    "this synchronization interval is bound from it before the upload buffer's reuse tables are "
                    "searched (two lookups that cannot find it). Same binding")
    .lifecycle(rex::cvar::Lifecycle::kInitOnly);
// from app/src/me/me_native_system.cpp
REXCVAR_DEFINE_STRING(banjo_shader_misses, "", "Nuts&Bolts/Graphics",
                      "Folder where the native renderer writes each shader it cannot identify (raw microcode, once), "
                      "to add them to banjo_shaders.mesp later; empty = off (MASSEFFECT_SHADER_DISCOVERY overrides)");
// from app/src/me/me_native_system.cpp
REXCVAR_DEFINE_BOOL(banjo_trace_frame_all, false, "Nuts&Bolts/Graphics",
                    "banjo_trace_frame_s lists every draw of the traced frame (with its depth control, colour mask and "
                    "what the overwrite proof made of it), not only the ones into 1280-wide targets or sampling a "
                    "resolve destination.");
// from app/src/me/me_native_system.cpp
REXCVAR_DEFINE_BOOL(banjo_trace_frame_pm4, false, "Nuts&Bolts/Graphics",
                    "banjo_trace_frame_s also lists the structure of the traced frame's command stream: every indirect "
                    "buffer run (address, length, a hash of its words, what it holds) and the ring's own writes of "
                    "the registers a tile pass sets (window offset, scissors, targets, bin select).");
// from app/src/me/me_native_system.cpp
REXCVAR_DEFINE_INT32(banjo_trace_frame_s, 0, "Nuts&Bolts/Graphics",
                     "Diagnostic: this many seconds after the renderer starts, log one whole frame: every resolve, "
                     "every render-target change and every draw that samples a resolve destination (0 = off)");
// from app/src/me/me_native_system.cpp
REXCVAR_DEFINE_BOOL(banjo_vblank_from_display, false, "GPU",
                    "The guest's vblanks follow the display's refreshes (its vsync event), the 60 Hz timer only while "
                    "none comes for 1.5 periods: on the timer the guest's vblank drifted against the display, and 30 fps "
                    "frames came out uneven (fnxf_xiii). Needs a title that follows the display (banjo_display_sync). "
                    "false: the timer, as before")
    .lifecycle(rex::cvar::Lifecycle::kInitOnly);
// from app/src/me/masseffect/masseffect_native_draws.cpp
REXCVAR_DEFINE_INT32(masseffect_anisotropic_native, 0, "MASSEFFECT",
                     "Native renderer: anisotropic filtering of world textures "
                     "(linear samplers with mips). 0 = like the Xbox 360 (trilinear, blurry at grazing angles and in the "
                     "distance); 2, 4, 8 or 16 = sharper, at a GPU cost")
    .range(0, 16)
    .lifecycle(rex::cvar::Lifecycle::kInitOnly);
// from app/src/me/me_native_system.cpp
REXCVAR_DEFINE_STRING(masseffect_coalesced_sha1, "", "Mass Effect",
                      "Local testing: SHA-1 (40 hex digits) of a modified Coalesced.ini (tools/coalesced.py, e.g. "
                      "no-startup-movies) accepted instead of the disc's; the same as MASSEFFECT_COALESCED_SHA1")
    .lifecycle(rex::cvar::Lifecycle::kInitOnly);
// from app/src/me/masseffect/masseffect_native_draws.cpp
REXCVAR_DEFINE_BOOL(masseffect_cold_startup, false, "Mass Effect",
                    "Cold-start test: no Mesa shader disk cache (MESA_SHADER_CACHE_DISABLE) and the pipeline cache / "
                    "prewarm list from cache/cold.bin (deleted by the test cycle) instead of the normal file")
    .lifecycle(rex::cvar::Lifecycle::kInitOnly);
// from app/src/me/masseffect/masseffect_deferred_recording.cpp
REXCVAR_DEFINE_INT32(masseffect_deferred_native_batch, 16, "Mass Effect",
                     "masseffect_deferred_native_fast: commands queued before the worker is told (the queue is also "
                     "published before the ring thread waits, drains or idles)")
    .range(1, 256)
    .lifecycle(rex::cvar::Lifecycle::kInitOnly);
// from app/src/me/masseffect/masseffect_deferred_recording.cpp
REXCVAR_DEFINE_BOOL(masseffect_deferred_native_fast, false, "Mass Effect",
                    "Queue: the producer publishes commands in batches (masseffect_deferred_native_batch) instead "
                    "of one seq_cst store + wake check per command, keeps its own copy of the worker's read index "
                    "and the worker stores it every 16 commands (less cache line ping-pong between the cores). "
                    "Same commands, same order; false = as before")
    .lifecycle(rex::cvar::Lifecycle::kInitOnly);
// from app/src/me/masseffect/masseffect_deferred_recording.cpp
REXCVAR_DEFINE_BOOL(masseffect_deferred_native_update, false, "Mass Effect",
                    "vkUpdateDescriptorSets is queued too (its write arrays deep-copied into the arena) instead of "
                    "draining the worker (~70 drains per frame, each a spin-yield of the ring thread). The update runs "
                    "on the worker at the same position of the command stream; every submit, destroy and reset still "
                    "drains first")
    .lifecycle(rex::cvar::Lifecycle::kInitOnly);
// from app/src/me/masseffect/masseffect_native_targets.cpp
REXCVAR_DEFINE_INT32(masseffect_diag_dump_marks_s, 0, "Mass Effect",
                     "Diagnostic: N > 0 seconds after start, log the GPU mark sequence (category, first draw's "
                     "shaders, ms) of 6 consecutive work slots");
// from app/src/me/masseffect/masseffect_native_targets.cpp
REXCVAR_DEFINE_INT32(masseffect_diag_trace_from_s, 95, "Mass Effect",
                     "Diagnostic: seconds after the renderer starts before masseffect_diag_trace_tile is traced");
// from app/src/me/masseffect/masseffect_native_draws.cpp
REXCVAR_DEFINE_STRING(masseffect_diag_trace_tile, "", "Mass Effect",
                      "Diagnostic: physical EDRAM tile (0-2047) whose ownership/sync events are logged "
                      "(sets MASSEFFECT_EDRAM_TRACE_TILE before the renderer starts)")
    .lifecycle(rex::cvar::Lifecycle::kInitOnly);
// from app/src/me/masseffect/masseffect_native_targets.cpp
REXCVAR_DEFINE_BOOL(masseffect_gpu_marks_categories, true, "Mass Effect",
                    "Write a GPU timestamp at every category change (per-category GPU report). false: only the "
                    "first and last timestamp per submission (no per-category breakdown, fewer GPU flushes)")
    .lifecycle(rex::cvar::Lifecycle::kInitOnly);
// from app/src/me/masseffect/masseffect_native_draws.cpp
REXCVAR_DEFINE_BOOL(masseffect_native_adaptive_texture, true, "Mass Effect",
                    "A texture whose guest memory was seen to change after it had looked stable (streaming into a "
                    "reused address, animated lookup tables) never goes back to a long recheck interval: its maximum "
                    "becomes 4 frames after the first late change and 2 after the third. Fixes textures that jump "
                    "every ~32 frames; costs a few extra hashes only for those textures. false = every texture "
                    "backs off to masseffect_native_texture_interval_max again");
// from app/src/me/masseffect/masseffect_native_draws.cpp
REXCVAR_DEFINE_BOOL(masseffect_native_cache_textures_between_frames, true, "MASSEFFECT",
                    "Native renderer: sampler caches stay valid across frames as long as it is not time to "
                    "recheck the texture contents. false: they expire every frame, as before")
    .lifecycle(rex::cvar::Lifecycle::kInitOnly);
// from app/src/me/masseffect/masseffect_native_draws.cpp
REXCVAR_DEFINE_BOOL(masseffect_native_canonical_key, false, "MASSEFFECT",
                    "Native renderer: the pipeline is looked up with the key in canonical form (only "
                    "what Vulkan reads): fewer pipelines and fewer vkCmdBindPipeline. Self-checked. false = the "
                    "usual key");
// from app/src/me/masseffect/masseffect_native_draws.cpp
REXCVAR_DEFINE_BOOL(masseffect_native_compare_fast, false, "Mass Effect",
                    "Per-draw state caches (sampler/fetch constants, pass key, shared block, push constants, viewport, "
                    "pipeline keys) compare their 8-130 byte keys with an inline NEON/word loop instead of a libc memcmp "
                    "call (~15 per draw); the EDRAM trace-tile query returns at once when no tile is traced. Same answers")
    .lifecycle(rex::cvar::Lifecycle::kInitOnly);
// from app/src/me/masseffect/masseffect_native_draws.cpp
REXCVAR_DEFINE_BOOL(masseffect_native_constants_ubo, true, "MASSEFFECT",
                    "Native renderer: shaders read their constants from dynamic UBOs (constant bank on "
                    "Maxwell) instead of through a 64-bit pointer. Same bytes: the image does not change. Needs the "
                    "shader library built with SPEC_CONSTANT_CONSTANTS_UBO; false goes back to the pointer");
// from app/src/me/masseffect/masseffect_native_targets.cpp
REXCVAR_DEFINE_BOOL(masseffect_native_conversion_frag, false, "Mass Effect",
                    "EDRAM mode 4: conversions between 32-bit color views of one EDRAM region (RGBA8 / UNORM10 / 7e3: "
                    "the HDR scene color round trips of the post-processing chain) as a fragment pass over the run's "
                    "tile rectangle instead of a compute dispatch (no storage-image traffic, no 3D<->compute engine "
                    "switch). Same words bit for bit. false = compute shaders")
    .lifecycle(rex::cvar::Lifecycle::kInitOnly);
// from app/src/me/masseffect/masseffect_native_draws.cpp
REXCVAR_DEFINE_BOOL(masseffect_native_count_changes_pipeline, false, "MASSEFFECT",
                    "Native renderer: counts what changes on each vkCmdBindPipeline (measurement "
                    "only, changes no draw). C6 pipeline-change lines every 20 s. false = not counted");
// from app/src/me/masseffect/masseffect_native_draws.cpp
REXCVAR_DEFINE_BOOL(masseffect_native_cvars_per_frame, true, "MASSEFFECT",
                    "Native renderer: masseffect_native_ps_alpha_only and masseffect_native_no_ps_no_color "
                    "are read once per frame and not on every color-less draw. false = as before");
// from app/src/me/masseffect/masseffect_native_draws.cpp
REXCVAR_DEFINE_INT32(masseffect_native_dedupe_max_fingerprint, 0, "Mass Effect",
                     "Same-frame vertex dedupe: ranges larger than this many bytes are matched by address, size and "
                     "byte order only, without the content fingerprint (static meshes; the transient UI/movie buffers "
                     "that need the check are small). 0 = fingerprint every range")
    .range(0, 1 << 24)
    .lifecycle(rex::cvar::Lifecycle::kInitOnly);
// from app/src/me/masseffect/masseffect_native_draws.cpp
REXCVAR_DEFINE_BOOL(masseffect_native_dedupe_sample, true, "Mass Effect",
                    "Vertex dedupe content check hashes sampled blocks (every 8th, SampleFingerprint) instead of the "
                    "whole range. false = full XXH3 of every range, as before");
// from app/src/me/masseffect/masseffect_native_draws.cpp
REXCVAR_DEFINE_BOOL(masseffect_native_dedupe_vertices, true, "MASSEFFECT",
                    "Native renderer: if two draws in the same frame request the same vertex "
                    "range, it is uploaded only once. The C6 report lists hits and MB saved");
// from app/src/me/masseffect/masseffect_deferred_recording.cpp
REXCVAR_DEFINE_BOOL(masseffect_native_deferred_recording, false, "Mass Effect",
                    "Ring thread queues every vkCmd* call and a worker thread records them into the same command "
                    "buffers in the same order (moves NVK recording off the ring thread; same commands, same image)")
    .lifecycle(rex::cvar::Lifecycle::kInitOnly);
// from app/src/me/masseffect/masseffect_deferred_recording.cpp
REXCVAR_DEFINE_INT32(masseffect_native_deferred_recording_naps, 64, "Mass Effect",
                     "Worker: 5 us naps on an empty queue before it blocks on the condition variable "
                     "(each nap preempts a game thread on its core)")
    .range(0, 1000)
    .lifecycle(rex::cvar::Lifecycle::kInitOnly);
// from app/src/me/masseffect/masseffect_deferred_recording.cpp
REXCVAR_DEFINE_INT32(masseffect_native_deferred_recording_parts, 3, "Mass Effect",
                     "Diagnostic bisection of masseffect_native_deferred_recording: 1 = proxy function table, "
                     "2 = wrappers for the functions fetched by name")
    .lifecycle(rex::cvar::Lifecycle::kInitOnly);
// from app/src/me/masseffect/masseffect_native_targets.cpp
REXCVAR_DEFINE_BOOL(masseffect_native_depth_samples_x, true, "MASSEFFECT",
                    "Experimental MODE4: preserve horizontal samples in depth-only 4x MSAA draws. "
                    "Y samples remain collapsed; expanded-depth direct resolves and FragCoord shaders "
                    "are explicitly rejected. Not full MSAA conformance.");
// from app/src/me/masseffect/masseffect_native_draws.cpp
REXCVAR_DEFINE_BOOL(masseffect_native_diag_memory_upload, true, "MASSEFFECT",
                    "Native renderer: when creating the upload buffer, measures once how many MB/s can be written from the "
                    "CPU into each visible memory type (8 MB) and how much publishing them costs")
    .lifecycle(rex::cvar::Lifecycle::kInitOnly);
// from app/src/me/masseffect/masseffect_native_draws.cpp
REXCVAR_DEFINE_INT32(masseffect_native_diag_msaa2_phase, 2, "Mass Effect",
                    "Diagnostic collapsed-2x raster phase: 0 unchanged, 1 SDK native-2x sample0, "
                    "2 measured ME viewport jitter cancellation. Clipped XY-transformed draws only, "
                    "remaps supported material FragCoord XY inversely. NOT complete MSAA or a default correction.").range(0, 2);
// from app/src/me/masseffect/masseffect_native_draws.cpp
REXCVAR_DEFINE_BOOL(masseffect_native_diag_vertices_repeated, false, "MASSEFFECT",
                    "Native renderer: counts the vertex bytes that repeat "
                    "address, size and contents within the same frame or against an earlier one");
// from app/src/me/masseffect/masseffect_native_draws.cpp
REXCVAR_DEFINE_BOOL(masseffect_native_dynamic_state, false, "MASSEFFECT",
                    "Native renderer: cull face, front face, topology, Z, stencil, bias and restart "
                    "with vkCmdSet* (Vulkan 1.3 EDS1/EDS2) instead of in the pipeline: fewer vkCmdBindPipeline. "
                    "Self-checked. false = everything in the pipeline, as before");
// from app/src/me/masseffect/masseffect_native_draws.cpp
REXCVAR_DEFINE_BOOL(masseffect_native_dynamic_state3, false, "MASSEFFECT",
                    "Native renderer: blend, equation and color mask with vkCmdSet* "
                    "(VK_EXT_extended_dynamic_state3) instead of in the pipeline. Self-checked. false = in the "
                    "pipeline, as before");
// from app/src/me/masseffect/masseffect_native_targets.cpp
REXCVAR_DEFINE_BOOL(masseffect_native_edram4_area_rect, true, "Mass Effect",
                    "EDRAM mode 4: a draw with a proven rectangle synchronizes and publishes only the tiles of "
                    "that rectangle, not of its whole scissor. false = whole scissor, as before");
// from app/src/me/masseffect/masseffect_native_targets.cpp
REXCVAR_DEFINE_BOOL(masseffect_native_edram4_batch, true, "Mass Effect",
                    "EDRAM mode 4: the transfers one sync needs (one per tile-row run) share one barrier pair "
                    "(compute) and one render pass (depth imports) instead of one each; false = one by one");
// from app/src/me/masseffect/masseffect_native_targets.cpp
REXCVAR_DEFINE_BOOL(masseffect_native_edram4_bits_stencil, true, "Mass Effect",
                    "EDRAM mode 4: depth imports skip the stencil-bit passes of bits that can never be set in the "
                    "source image (tracked from draws, clears and imports). false = all 8 passes");
// from app/src/me/masseffect/masseffect_native_targets.cpp
REXCVAR_DEFINE_BOOL(masseffect_native_edram4_cache_sync, true, "Mass Effect",
                    "EDRAM mode 4: do not transfer a physical tile again to a view that already received its "
                    "current version (read-only rebinds). false = transfer on every bind, as before");
// from app/src/me/me_native_system.cpp
REXCVAR_DEFINE_BOOL(masseffect_native_edram4_center_ogl, true, "Mass Effect",
                    "EDRAM mode 4 proofs: honor OpenGL pixel centers (PA_SU_VTX_CNTL.pix_center) instead of always "
                    "assuming D3D centers (which lost the first column/row of full-screen passes)");
// from app/src/me/masseffect/masseffect_native_targets.cpp
REXCVAR_DEFINE_BOOL(masseffect_native_edram4_clear_alias, true, "Mass Effect",
                    "EDRAM mode 4: a redirected depth clear over tiles the 4x view owns itself goes to that view's "
                    "known 1x alias (same base and tile pitch), which becomes the owner. false = draw, as before");
// from app/src/me/masseffect/masseffect_native_targets.cpp
REXCVAR_DEFINE_BOOL(masseffect_native_edram4_clear_color, true, "Mass Effect",
                    "EDRAM mode 4: a redirected depth+stencil clear whose tiles a color view owns clears that view "
                    "with the same EDRAM word decoded as its format (as the depth->color export would), instead of "
                    "drawing it and exporting all tiles back");
// from app/src/me/masseffect/masseffect_native_targets.cpp
REXCVAR_DEFINE_BOOL(masseffect_native_edram4_clear_consumer, true, "Mass Effect",
                    "EDRAM mode 4: a redirected clear goes straight into the view that pulled the same clear's tiles "
                    "last time (and becomes their owner), so that view's next bind transfers nothing");
// from app/src/me/masseffect/masseffect_native_targets.cpp
REXCVAR_DEFINE_BOOL(masseffect_native_edram4_clear_stencil, true, "Mass Effect",
                    "EDRAM mode 4: a proven full-mask constant stencil clear rectangle (depth untouched) drawn "
                    "through another view (the 4x alias D3D Clear uses) is applied to the stencil of each tile's "
                    "current depth owner instead; avoids the full depth round trip owner -> alias -> owner");
// from app/src/me/masseffect/masseffect_native_targets.cpp
REXCVAR_DEFINE_BOOL(masseffect_native_edram4_clear_zero, true, "Mass Effect",
                    "EDRAM mode 4: a redirected depth clear to 0 is applied to a depth owner of the other depth "
                    "encoding (D24S8 / D24FS8) too: the EDRAM word is the same");
// from app/src/me/me_native_system.cpp
REXCVAR_DEFINE_BOOL(masseffect_native_edram4_clip_inside, true, "Mass Effect",
                    "EDRAM mode 4 proofs: a rectangle drawn with clipping on (no user planes) and every vertex inside "
                    "the clip volume, with an XY viewport transform, is proven like an unclipped screen-space one");
// from app/src/me/me_native_system.cpp
REXCVAR_DEFINE_BOOL(masseffect_native_edram4_exact_edges, true, "Mass Effect",
                    "EDRAM mode 4: a proven rectangle whose edges lie exactly on pixel boundaries (D3D pixel "
                    "centers, no window offset, w = 1) bounds the draw by itself, without the 1-pixel pad; the pad "
                    "made syncs transfer whole tile rows/columns the draw never touches");
// from app/src/me/masseffect/masseffect_native_targets.cpp
REXCVAR_DEFINE_BOOL(masseffect_native_edram4_fast, true, "Mass Effect",
                    "EDRAM mode 4: O(1) sync/publish when a view already owns every tile of the draw area (ownership "
                    "epoch). false = always scan the tiles, as before");
// from app/src/me/masseffect/masseffect_native_targets.cpp
REXCVAR_DEFINE_BOOL(masseffect_native_edram4_import_area_tiles, true, "Mass Effect",
                    "EDRAM mode 4: the depth import pass's render area is the transferred tiles' rectangle "
                    "instead of the whole destination. false = whole destination, as before");
// from app/src/me/me_native_system.cpp
REXCVAR_DEFINE_BOOL(masseffect_native_edram4_overwrite, true, "Mass Effect",
                    "EDRAM mode 4: skip the ownership transfer of tiles that a proven full-screen rectangle "
                    "overwrites completely (depth ALWAYS without stencil, or opaque full-mask color)");
// from app/src/me/masseffect/masseffect_native_targets.cpp
REXCVAR_DEFINE_BOOL(masseffect_native_edram4_partial_clear, true, "Mass Effect",
                    "EDRAM mode 4: redirected clears also take partial edge tiles (exact pixel bounds only): the "
                    "covered part is cleared in the tile's owner instead of drawing the clear after a transfer");
// from app/src/me/me_native_system.cpp
REXCVAR_DEFINE_BOOL(masseffect_native_edram4_ps_no_kill, true, "Mass Effect",
                    "EDRAM mode 4 proofs: a pixel shader with no KILL anywhere (fetches and branches allowed) cannot "
                    "discard, not only straight-line ALU shaders");
// from app/src/me/me_native_system.cpp
REXCVAR_DEFINE_BOOL(masseffect_native_edram4_quad_triangles, true, "Mass Effect",
                    "EDRAM mode 4 proofs: a full-screen quad drawn as two triangles (6-vertex list / 4-vertex strip) "
                    "that are exactly an axis-aligned rectangle split on a diagonal is proven like a rectangle");
// from app/src/me/masseffect/masseffect_native_targets.cpp
REXCVAR_DEFINE_BOOL(masseffect_native_edram4_redirected_clear, true, "Mass Effect",
                    "EDRAM mode 4: a proven constant-depth rectangle (depth ALWAYS, no stencil, no color) over "
                    "tiles owned by another depth view is applied as a depth clear in that owner's view, "
                    "without transferring the tiles to the drawn view and back. false = draw, as before");
// from app/src/me/me_native_system.cpp
REXCVAR_DEFINE_BOOL(masseffect_native_edram4_several_rect, true, "Mass Effect",
                    "Native renderer: auto-index rect lists of 2..8 rectangles (D3D Clear of several regions) are "
                    "proven per rectangle, so mode 4 skips the transfers they overwrite. false = only single rects")
    .lifecycle(rex::cvar::Lifecycle::kInitOnly);
// from app/src/me/masseffect/masseffect_native_targets.cpp
REXCVAR_DEFINE_BOOL(masseffect_native_edram4_stencil_copy, true, "Mass Effect",
                    "EDRAM mode 4: depth imports into 1x views write the stencil with compute + "
                    "vkCmdCopyBufferToImage(STENCIL) instead of 8 masked draw passes (1x depth views get "
                    "TRANSFER_DST, which costs them their ZCULL plane). false = 8 passes, as before");
// from app/src/me/masseffect/masseffect_native_targets.cpp
REXCVAR_DEFINE_INT32(masseffect_native_edram4_stencil_copy_min_tiles, 32, "Mass Effect",
                     "EDRAM mode 4: smallest import (tiles) whose stencil goes through the copy engine; smaller "
                     "ones use masked stencil draws in the import pass (no engine switches). 0 = always copy")
    .range(0, 2048);
// from app/src/me/me_native_system.cpp
REXCVAR_DEFINE_BOOL(masseffect_native_edram4_stencil_inert, true, "Mass Effect",
                    "EDRAM mode 4: a draw whose stencil test is ALWAYS and writes nothing counts as stencil-off "
                    "(full depth overwrite proof; lazy stencil kept where it is)");
// from app/src/me/masseffect/masseffect_native_targets.cpp
REXCVAR_DEFINE_BOOL(masseffect_native_edram4_stencil_lazy, true, "Mass Effect",
                    "EDRAM mode 4: depth imports into a view that never used stencil skip the 8 stencil passes and "
                    "remember where the stencil stayed; importing back there keeps it. false = always 9 passes");
// from app/src/me/masseffect/masseffect_native_targets.cpp
REXCVAR_DEFINE_BOOL(masseffect_native_edram4_stencil_light, true, "Mass Effect",
                    "EDRAM mode 4: the 8 stencil-bit passes of a depth import use a stencil-only fragment shader "
                    "(no depth fetch, no gl_FragDepth). false = the full import shader, as before");
// from app/src/me/me_native_system.cpp
REXCVAR_DEFINE_BOOL(masseffect_native_edram4_vs_alu, true, "Mass Effect",
                    "EDRAM mode 4 proofs: the rectangle estimator admits vertex shaders that compute the position "
                    "with ALU math and (non-relative) constants, run on the live constant bank");
// from app/src/me/masseffect/masseffect_native_targets.cpp
REXCVAR_DEFINE_INT32(masseffect_native_edram_alias_mode, 4, "Mass Effect",
                     "EDRAM diagnostic: 0 no transfers, 1 exact base, 2 physical tiles, 3 scissor tiles, "
                     "4 experimental shared depth/color ownership (not a complete bit-exact emulation)")
    .range(0, 4);
// from app/src/me/masseffect/masseffect_native_draws.cpp
REXCVAR_DEFINE_INT32(masseffect_native_fast_copy_verify, 256, "Mass Effect",
                     "Self-check of masseffect_native_fast_copy: copies compared with the plain loop (0 = none)")
    .range(0, 2147483647)  // banjo-nx: banjo_cpu_verify checks every copy
    .lifecycle(rex::cvar::Lifecycle::kInitOnly);
// from app/src/me/me_native_system.cpp
REXCVAR_DEFINE_BOOL(masseffect_native_fast_registers, true, "Mass Effect",
                    "Ring: runs of register writes into the constant/fetch range skip the per-word special-register "
                    "checks and bump their generation once per run (exact)");
// from app/src/me/masseffect/masseffect_native_draws.cpp
REXCVAR_DEFINE_INT32(masseffect_native_filter_aniso, 0, "Mass Effect",
                     "Samplers the game requests with anisotropy: 0 = point mips, no anisotropy (old); 1 = linear "
                     "mips (trilinear, like the SDK); 2 = linear mips + the requested anisotropy")
    .range(0, 2)
    .lifecycle(rex::cvar::Lifecycle::kInitOnly);
// from app/src/me/masseffect/masseffect_native_draws.cpp
REXCVAR_DEFINE_INT32(masseffect_native_fingerprint_mode, 0, "Mass Effect",
                     "Content fingerprint of the sampled vertex/index/texture blocks (SampleFingerprint, index cache): "
                     "0 = XXH3 seeded per block (every seeded call over 240 bytes first regenerates XXH3's 192-byte "
                     "secret), 1 = unseeded XXH3 per block chained with a bijective mix (same 64-bit strength, no secret "
                     "setup), 2 = two-polynomial hardware CRC32 pair (masseffect_crc_fingerprint.h; same 2^-64 argument, needs "
                     "+crc, otherwise mode 1)")
    .range(0, 2)
    .lifecycle(rex::cvar::Lifecycle::kInitOnly);
// from app/src/me/masseffect/masseffect_native_draws.cpp
REXCVAR_DEFINE_INT32(masseffect_native_fingerprints_kb_frame, 6144, "MASSEFFECT",
                     "Native renderer: KB of STABLE textures the ring may recheck at most "
                     "in one frame; those that do not fit wait 1-2 frames (at most 8 times "
                     "in a row). Spreads out rechecks that used to land in the same frame. "
                     "0 = no limit, as before");
// from app/src/me/masseffect/masseffect_native_draws.cpp
REXCVAR_DEFINE_INT32(masseffect_native_fingerprints_sampling, 8, "MASSEFFECT",
                     "Native renderer: STABLE textures are rechecked with the fingerprint of "
                     "a sample (first and last 4 KB block plus 1 in 8, base and mips) instead of all their "
                     "bytes; if the sample changes, the full path is taken. 1 in N rechecks of "
                     "each texture is still a full one, and the first 3000 compute both fingerprints: a single "
                     "disagreement switches the sampling off. 0 = always the full fingerprint, as before")
    .range(0, 64);
// from app/src/me/masseffect/masseffect_native_draws.cpp
REXCVAR_DEFINE_BOOL(masseffect_native_fix_tonemap_7e3, false, "Mass Effect",
                    "Legacy diagnostic override of UE3 tone-map c0.x. Off: retain the game's constant; "
                    "HDR resolve now applies RB_COPY_DEST_INFO exponent bias at the actual conversion");
// from app/src/me/me_native_system.cpp
REXCVAR_DEFINE_BOOL(masseffect_native_flat_identity, false, "Mass Effect",
                    "Ring: shader identity checks (VS fetch-patch match, PS microcode match) memoized in small "
                    "direct-mapped tables keyed by (library entry, load generation) instead of an unordered_map and a "
                    "word-by-word compare per use; exact (pure function of the loaded microcode and the entry)")
    .lifecycle(rex::cvar::Lifecycle::kInitOnly);
// from app/src/me/masseffect/masseffect_native_draws.cpp
REXCVAR_DEFINE_INT32(masseffect_native_float24_ps_mode, 0, "Mass Effect",
                    "Experimental MODE4 half-range D24FS8 fragment depth quantization: "
                    "0 original D32 precision, 1 truncate, 2 round-even. Includes explicit depth "
                    "and synthetic depth-only fragment stages. Not GPU conformance.").range(0, 2);
// from app/src/me/masseffect/masseffect_native_draws.cpp
REXCVAR_DEFINE_BOOL(masseffect_native_framebuffers_forget_views, true, "MASSEFFECT",
                    "Native renderer: when a C2 image is destroyed, the "
                    "framebuffers that use its view are destroyed too, so a reused handle cannot return a stale one. false = "
                    "previous behavior");
// from app/src/me/masseffect/masseffect_native_draws.cpp
REXCVAR_DEFINE_BOOL(masseffect_native_framing_cache, true, "MASSEFFECT",
                    "Native renderer: the viewport, ndc and scissor of a draw are reused "
                    "as long as the framing registers (their generation) and the pass do not change. Self-checked. "
                    "false = computed on every draw, as before");
// from app/src/me/masseffect/masseffect_native_draws.cpp
REXCVAR_DEFINE_BOOL(masseffect_native_gpu_labels, false, "Mass Effect",
                    "Diagnostic GPU draw labels: shader fingerprints, target and draw number");
// from app/src/me/me_native_system.cpp
REXCVAR_DEFINE_BOOL(masseffect_native_identity_memo, true, "Mass Effect",
                    "Shader identification memo by microcode content (type, XXH3, size): a program loaded again "
                    "after others skips the library matching; the draw-time identity guard is unchanged");
// from app/src/me/masseffect/masseffect_native_draws.cpp
REXCVAR_DEFINE_BOOL(masseffect_native_indices_cache, false, "Mass Effect",
                    "Same-frame index buffer cache (16-bit fast path): a draw that repeats the guest index range "
                    "(address, count, byte order) of an earlier draw in this upload buffer reuses its uploaded copy "
                    "and its min/max instead of converting and copying again (the x5 per-light re-draws). Ranges of "
                    "up to 16 KB are also fingerprinted (transient UI buffers)")
    .lifecycle(rex::cvar::Lifecycle::kInitOnly);
// from app/src/me/masseffect/masseffect_native_draws.cpp
REXCVAR_DEFINE_BOOL(masseffect_native_indices_neon, true, "MASSEFFECT",
                    "Native renderer: 16-bit indices are copied and measured (minimum and "
                    "maximum) with NEON, 16 per iteration. Same result (self-checked). false = the plain loop")
    .lifecycle(rex::cvar::Lifecycle::kInitOnly);
// from app/src/me/masseffect/masseffect_native_draws.cpp
REXCVAR_DEFINE_BOOL(masseffect_native_inv_tex_size, true, "MASSEFFECT",
                    "Native renderer: shaders take 1/texture size from the "
                    "constants instead of asking the texture on every offset sample. It is "
                    "the same computation with the same number: the image does not change. Needs a "
                    "shader library regenerated with the new helper");
// from app/src/me/masseffect/masseffect_native_targets.cpp
REXCVAR_DEFINE_BOOL(masseffect_native_invalidate_textures_each_copy, false, "MASSEFFECT",
                    "Native renderer: drop the texture caches on every copy (the old behavior). "
                    "Otherwise they are dropped only when a resolved texture is created, rebuilt, prepared or "
                    "changes its channel order");
// from app/src/me/masseffect/masseffect_native_draws.cpp
REXCVAR_DEFINE_BOOL(masseffect_native_key_fast_pass, true, "MASSEFFECT",
                    "Native renderer: if a draw's targets are the same bytes as those "
                    "of the open pass, their XXH3 is not recomputed. Self-checked. false = XXH3 on every draw");
// from app/src/me/masseffect/masseffect_native_targets.cpp
REXCVAR_DEFINE_BOOL(masseffect_native_lazy_front, false, "MASSEFFECT",
                    "Native renderer: the Swap paints the front buffer from its render target (or a "
                    "retained image) instead of copying it to the texture first: 0.59 Mpixels less per frame. Same "
                    "image; with FXAA it is copied as usual. It checks itself. false = always copy, as before");
// from app/src/me/masseffect/masseffect_native_targets.cpp
REXCVAR_DEFINE_BOOL(masseffect_native_logical_resolved_size, true, "Mass Effect",
                   "Experimental MODE4: sample resolved textures at the proven logical fetch extent, "
                   "not their padded row pitch. false = existing direct resolved image");
// from app/src/me/masseffect/masseffect_native_draws.cpp
REXCVAR_DEFINE_BOOL(masseffect_native_mipmaps, true, "MASSEFFECT",
                    "Native renderer: uploads the mip levels that the game provides (as on the Xbox 360). false: base "
                    "level only, as before")
    .lifecycle(rex::cvar::Lifecycle::kInitOnly);
// from app/src/me/masseffect/masseffect_native_draws.cpp
REXCVAR_DEFINE_BOOL(masseffect_native_no_ps_no_color, true, "MASSEFFECT",
                    "Native renderer: for draws that write no color, "
                    "builds the pipeline without a fragment stage if the pixel shader cannot discard pixels "
                    "or write depth. The image does not change and the GPU does no shading (shadow map)");
// from app/src/me/masseffect/masseffect_native_draws.cpp
REXCVAR_DEFINE_BOOL(masseffect_native_normalized_remap, true, "Mass Effect",
                    "Vertex input remap codes: slots that do not change their component are written as 'unchanged' "
                    "(7), so the vertex shader's identity fast path skips the per-vertex select chain (exact)");
// from app/src/me/masseffect/masseffect_native_draws.cpp
REXCVAR_DEFINE_BOOL(masseffect_native_nvk_cbufs, true, "MASSEFFECT",
                    "Native renderer: NVK only looks at the cbuf slots that can get dirty "
                    "and skips the cbuf flush when nothing is dirty (self-checked in NVK). false = as usual");
// from app/src/me/masseffect/masseffect_native_draws.cpp
REXCVAR_DEFINE_BOOL(masseffect_native_nvk_dynamic, true, "MASSEFFECT",
                    "Native renderer: NVK only emits the dynamic state groups with "
                    "dirty bits (self-checked in NVK). false = as usual");
// from app/src/me/masseffect/masseffect_native_draws.cpp
REXCVAR_DEFINE_BOOL(masseffect_native_nvk_emission, true, "MASSEFFECT",
                    "Native renderer: NVK writes each draw command in one go, with the "
                    "same bytes (self-checked in NVK). false = as usual");
// from app/src/me/masseffect/masseffect_native_draws.cpp
REXCVAR_DEFINE_INT32(masseffect_native_nvk_measure, 64, "MASSEFFECT",
                     "Native renderer: measures by parts inside NVK on 1 in N calls "
                     "(power of 2; 'C6 NVK parts' report every 10 s). 0 = no measuring")
    .range(0, 4096);
// from app/src/me/masseffect/masseffect_native_draws.cpp
REXCVAR_DEFINE_BOOL(masseffect_native_nvk_measure_failures, false, "MASSEFFECT",
                    "Native renderer: reads ahead what the pipeline bind and the shader "
                    "flush will use and times it separately (how much is cache misses). Does extra work: for "
                    "measuring only");
// from app/src/me/masseffect/masseffect_native_draws.cpp
REXCVAR_DEFINE_BOOL(masseffect_native_nvk_preload, true, "MASSEFFECT",
                    "Native renderer: cache hints (PRFM) for the pipeline and shaders before "
                    "they are used, and the pipeline handed to NVK after PipelineFor. Changes nothing visible. false = no hints");
// from app/src/me/masseffect/masseffect_native_targets.cpp
REXCVAR_DEFINE_BOOL(masseffect_native_output_no_wait, true, "MASSEFFECT",
                    "Native renderer: paint each Swap's output through 3 rotating slots instead of one, so "
                    "the ring does not wait for the GPU to finish the previous output (on the console the ring "
                    "waited 17 ms there per Swap, almost a vsync). Does not change the image; false goes back "
                    "to the old behavior");
// from app/src/me/masseffect/masseffect_native_draws.cpp
REXCVAR_DEFINE_BOOL(masseffect_native_pass_area_util, true, "MASSEFFECT",
                    "Native renderer: open each pass over the rectangle the game really uses "
                    "instead of over the whole image. The target height is deduced from the pitch, "
                    "so the scene opens 1280x1280 to draw 1280x720 and the cube 320x720 to draw "
                    "320x256. The image is identical: Vulkan only loads and stores the renderArea");
// from app/src/me/masseffect/masseffect_native_draws.cpp
REXCVAR_DEFINE_BOOL(masseffect_native_pass_narrow_dependency, true, "Mass Effect",
                    "Native renderer: the draw render pass's start dependency orders only attachment and transfer "
                    "writes (no MEMORY_WRITE: on NVK that flushes L1 and shader caches at every pass begin)")
    .lifecycle(rex::cvar::Lifecycle::kInitOnly);
// from app/src/me/masseffect/masseffect_native_draws.cpp
REXCVAR_DEFINE_BOOL(masseffect_native_pass_shadows_no_load, true, "MASSEFFECT",
                    "Native renderer: opens the shadow map pass without loading its "
                    "previous contents (loadOp = DONT_CARE). Measured in build 112: nothing to gain, the "
                    "depth loadOp is not paid for on this GPU (the pass with 0 triangles costs "
                    "0.037 ms)");
// from app/src/me/masseffect/masseffect_native_draws.cpp
REXCVAR_DEFINE_BOOL(masseffect_native_pcf_cheap, true, "MASSEFFECT",
                    "Native renderer: a single shadow map sample instead of the "
                    "3x3 half-texel pattern. Smoke (p_000101) takes eleven per pixel on full-screen "
                    "rectangles and is 21 % of the scene. The shadow edge gets slightly less smooth "
                    "(true by default again; the bands on walls were acne and are "
                    "removed by the depth bias). Needs the regenerated shader library");
// from app/src/me/masseffect/masseffect_native_draws.cpp
REXCVAR_DEFINE_BOOL(masseffect_native_pipeline_between_passes, true, "MASSEFFECT",
                    "Native renderer: the bound pipeline is kept when a pass of the "
                    "same command buffer begins (Vulkan keeps it). false = rebound on every pass, as "
                    "before");
// from app/src/me/masseffect/masseffect_native_draws.cpp
REXCVAR_DEFINE_BOOL(masseffect_native_pipelines_direct, true, "MASSEFFECT",
                    "Native renderer: direct-mapped cache of 256 pipelines in front of the "
                    "PipelineFor map. Same result as the map (self-checked). false = map only, as before");
// from app/src/me/masseffect/masseffect_native_draws.cpp
REXCVAR_DEFINE_BOOL(masseffect_native_pipelines_prewarm, true, "MASSEFFECT",
                    "Native renderer: at start-up, a lowest-priority thread re-creates "
                    "in the Vulkan cache the pipelines the ring created in earlier sessions "
                    "(its list is in cache/masseffect_native_pipelines.bin), with the same function as the ring, and destroys them: when the "
                    "ring requests them they are already compiled (no 70-160 ms hitches per pipeline on the first "
                    "run after a change). Changes no pipeline and no draw. false = no prewarming (the "
                    "list is still saved)")
    .lifecycle(rex::cvar::Lifecycle::kInitOnly);
// from app/src/me/masseffect/masseffect_native_draws.cpp
REXCVAR_DEFINE_BOOL(masseffect_native_postponed_sky, true, "MASSEFFECT",
                    "Native renderer: defer the sky draw until after the opaque draws "
                    "of the same pass, instead of drawing it first over an empty Z-buffer. It is a single "
                    "opaque draw that tests depth and does not write it, so the image is identical: "
                    "what is overwritten today is discarded by the depth test instead");
// from app/src/me/masseffect/masseffect_native_targets.cpp
REXCVAR_DEFINE_BOOL(masseffect_native_precise_marks, true, "MASSEFFECT",
                    "Native renderer (measurement): GPU timestamps between categories use BOTTOM_OF_PIPE "
                    "(released when the previous work finishes) instead of TOP_OF_PIPE (released when the command "
                    "is read): exact per-category breakdown. Does not change the image");
// from app/src/me/masseffect/masseffect_native_draws.cpp
REXCVAR_DEFINE_BOOL(masseffect_native_ps_alpha_only, true, "MASSEFFECT",
                    "Native renderer: in passes without a color target, compiles the "
                    "pixel shader without the color writes. The image does not change (Vulkan discards them) and the "
                    "driver removes as dead what only fed the color: the alpha test remains");
// from app/src/me/masseffect/masseffect_native_targets.cpp
REXCVAR_DEFINE_BOOL(masseffect_native_ramp_gamma, true, "MASSEFFECT",
                    "Native renderer: apply the gamma ramp the game loads at the output, like the Xbox 360 "
                    "display (without it, midtones and shadows come out darker). false: the image as is")
    .lifecycle(rex::cvar::Lifecycle::kInitOnly);
// from app/src/me/me_native_system.cpp
REXCVAR_DEFINE_BOOL(masseffect_native_raw_microcode, false, "Mass Effect",
                    "Ring: IM_LOAD of the same address and size as the last load of that stage compares the guest "
                    "words against a raw copy of the last load (one memcmp) instead of byte-swapping them first; "
                    "exact (the swap is a bijection)")
    .lifecycle(rex::cvar::Lifecycle::kInitOnly);
// from app/src/me/masseffect/masseffect_native_targets.cpp
REXCVAR_DEFINE_INT32(masseffect_native_reads_each, 1, "MASSEFFECT",
                     "Native renderer: for each target, one of every N small copies is read from and "
                     "written to guest memory (1 = all); the game uses them for its exposure");
// from app/src/me/me_native_system.cpp
REXCVAR_DEFINE_BOOL(masseffect_native_registers_table, true, "Mass Effect",
                    "Draw records (game thread -> ring) in a fixed bucket table instead of a std::map: no "
                    "allocation per draw under the shared lock")
    .lifecycle(rex::cvar::Lifecycle::kInitOnly);
// from app/src/me/me_native_system.cpp
REXCVAR_DEFINE_BOOL(masseffect_native_repeated_identity, true, "Mass Effect",
                    "Native renderer: a shader IM_LOAD identical (same address and microcode) to the stage's current "
                    "program keeps its identification instead of hashing and matching again. false = always")
    .lifecycle(rex::cvar::Lifecycle::kInitOnly);
// from app/src/me/masseffect/masseffect_native_targets.cpp
REXCVAR_DEFINE_INT32(masseffect_native_resolved_read_texels, 4096, "MASSEFFECT",
                     "Native renderer: resolved textures of up to this many texels are also copied "
                     "to guest memory, which the game reads for its exposure (0 = "
                     "none; 4096 = 64x64, the ones exposure uses; 57600 = 320x180)");
// from app/src/me/masseffect/masseffect_native_targets.cpp
REXCVAR_DEFINE_BOOL(masseffect_native_resolver_no_copy, false, "MASSEFFECT",
                    "Native renderer (off for correctness): when a whole render target is resolved to a "
                    "texture of the same size and format, swap the images instead of copying the pixels. "
                    "On MoltenVK the resolved image's old bindless descriptor stays in the argument buffer "
                    "after the swap and ends up referring to the active attachment, which creates read/write "
                    "feedback, horizontal stripes and content from earlier frames. Enable it only with "
                    "per-work-slot descriptor snapshots or on a backend that is proven not to touch "
                    "unselected bindless resources");
// from app/src/me/masseffect/masseffect_native_targets.cpp
REXCVAR_DEFINE_BOOL(masseffect_native_resolver_valid_content, true, "MASSEFFECT",
                    "Native renderer: before resolving a depth target whose content left in an image "
                    "swap, bring it back. Fixes the flickering menu shadows (the scene was sampling "
                    "the previous frame's map). false = previous behavior");
// from app/src/me/masseffect/masseffect_native_targets.cpp
REXCVAR_DEFINE_BOOL(masseffect_native_restore_area_util, true, "MASSEFFECT",
                    "Native renderer: when bringing back the content of a swapped target, copy only the "
                    "rows the game really resolves instead of the whole image. Targets are created with "
                    "height = max(720, pitch) (the scene is 1280x1280 to draw 1280x720), and what lies "
                    "below the useful area is never drawn nor read");
// from app/src/me/masseffect/masseffect_native_targets.cpp
REXCVAR_DEFINE_BOOL(masseffect_native_reuse_alloc_resolved, true, "Mass Effect",
                   "Reuse fence-safe resolved image allocations in experimental EDRAM mode 4; "
                   "discard all old contents before reuse. false = original fenced recreation");
// from app/src/me/masseffect/masseffect_native_draws.cpp
REXCVAR_DEFINE_BOOL(masseffect_native_send_after_shadows, false, "MASSEFFECT",
                    "Native renderer: submit work to the GPU as soon as the shadow pass "
                    "closes, instead of all together at the end of the frame. The GPU stops idling "
                    "while the CPU finishes recording");
// from app/src/me/masseffect/masseffect_native_draws.cpp
REXCVAR_DEFINE_BOOL(masseffect_native_set4_differences, true, "MASSEFFECT",
                    "Native renderer: descriptor set 4 (UBO constants) by differences in "
                    "NVK: only the descriptors that change are sent and rebound. Same result (self-checked "
                    "in NVK). Needs the Mesa build with patch_nvk_set4; false = as usual");
// from app/src/me/masseffect/masseffect_native_draws.cpp
REXCVAR_DEFINE_INT32(masseffect_native_shadows_pending_bias, 20, "MASSEFFECT",
                     "Native renderer: slope-scaled depth bias in the shadow map, "
                     "in tenths (20 = 2.0). Removes acne (diagonal dot grid on walls and garage "
                     "doors). Too high detaches shadows from objects. 0 = as before. Can be changed at runtime")
    .range(0, 100);
// from app/src/me/masseffect/masseffect_native_targets.cpp
REXCVAR_DEFINE_INT32(masseffect_native_shadows_scale, 100, "MASSEFFECT",
                     "Native renderer: draws the game's two 1600x1600 shadow maps at this percentage "
                     "and scales them up when they are resolved. 100 = like the Xbox 360 "
                     "(1600, which is 2000 of its 2048 EDRAM tiles); 64 = like the PC version of this "
                     "game (1024). The value is read when the first map is created and does not change at run time")
    .range(50, 100);
// from app/src/me/masseffect/masseffect_native_targets.cpp
REXCVAR_DEFINE_BOOL(masseffect_native_skip_cleared_repeated, true, "MASSEFFECT",
                    "Native renderer: skip a clear when the target is already cleared "
                    "with that same value and nothing has been drawn since. Does not change a single pixel; "
                    "'clears skipped' in the report says how many are saved");
// from app/src/me/masseffect/masseffect_native_draws.cpp
REXCVAR_DEFINE_BOOL(masseffect_native_skip_invisibles, true, "MASSEFFECT",
                    "Native renderer: skip draws that cannot change a single pixel "
                    "(blend that copies the destination, or alpha test with the NEVER function). The image is "
                    "identical by definition");
// from app/src/me/masseffect/masseffect_native_draws.cpp
REXCVAR_DEFINE_BOOL(masseffect_native_skip_prepass, true, "Mass Effect",
                    "Skip the scene depth prepass (EDRAM mode 5 draws at the screen width, not clears): its depth, "
                    "rendered in the 2x view, disagrees with the material pass and caused black shards (B1)");
// from app/src/me/masseffect/masseffect_native_targets.cpp
REXCVAR_DEFINE_INT32(masseffect_native_slots_work, 3, "MASSEFFECT",
                     "Native renderer: work slots (1 to 4; 1 for diagnosis). With more, the CPU runs more frames "
                     "ahead of the GPU and stalls less; each costs 64 MB. 2 = the old two-slot behavior")
    .range(1, 4)
    .lifecycle(rex::cvar::Lifecycle::kInitOnly);
// from app/src/me/masseffect/masseffect_native_draws.cpp
REXCVAR_DEFINE_BOOL(masseffect_native_sort_updates_texture, true, "Mass Effect",
                    "Submit earlier draws before replacing an already uploaded texture's texels");
// from app/src/me/masseffect/masseffect_native_draws.cpp
REXCVAR_DEFINE_INT32(masseffect_native_stats_per_draw_s, 0, "MASSEFFECT",
                     "Native renderer: with N > 0, measures one frame every N "
                     "seconds with one query per draw and distributes fragments per pixel shader");
// from app/src/me/masseffect/masseffect_native_targets.cpp
REXCVAR_DEFINE_BOOL(masseffect_native_stats_pipeline, false, "MASSEFFECT",
                    "Native renderer: counts shaded fragments, vertex invocations and clipped "
                    "primitives per pass type (target report). The image does not change, "
                    "but the queries cost GPU time: for measuring only");
// from app/src/me/masseffect/masseffect_native_targets.cpp
REXCVAR_DEFINE_BOOL(masseffect_native_swap_no_clear, true, "MASSEFFECT",
                    "Native renderer: swap the image also when the resolve command does not clear the "
                    "target. Removes the 1600x1600 copy of the second shadow map (2.4 ms real). If the game "
                    "draws on top without clearing, the content is restored: worst case, the same as "
                    "without the swap. Watch 'restores' in the log: it should stay at 0");
// from app/src/me/masseffect/masseffect_native_draws.cpp
REXCVAR_DEFINE_INT32(masseffect_native_texture_interval_max, 32, "Mass Effect",
                     "Longest interval, in frames, between guest-memory rechecks of a stable texture (default 32, "
                     "plus 0-7 jitter). A game that streams new texel data into an already-sampled address (texture "
                     "pool reuse) shows the old content for up to this many frames, which looks like texture "
                     "popping; lower it (8, 4) to trade ring CPU time for less popping. Must be a power of two.")
    .range(2, 32);
// from app/src/me/masseffect/masseffect_native_draws.cpp
REXCVAR_DEFINE_BOOL(masseffect_native_textures_binding_thread, true, "MASSEFFECT",
                    "Native renderer: the vkBindImageMemory of new textures (address reservation and mapping on Horizon, ~0.6 ms each) "
                    "runs on a separate thread while the ring keeps recording; "
                    "whatever is still missing is awaited before submitting. Same result (self-checked). false = on the ring")
    .lifecycle(rex::cvar::Lifecycle::kInitOnly);
// from app/src/me/masseffect/masseffect_native_draws.cpp
REXCVAR_DEFINE_INT32(masseffect_native_textures_binding_thread_priority, 0x2D, "MASSEFFECT",
                     "Native renderer: priority of the texture-binding thread. 0x2D, the ring's: "
                     "above the guest (0x3B) so a finished ioctl does not wait for a core, and outside the "
                     "audio (0x2B) and presentation (0x2C) slots. It sleeps in the ioctl almost all the time")
    .range(0x2C, 0x3B)
    .lifecycle(rex::cvar::Lifecycle::kInitOnly);
// from app/src/me/masseffect/masseffect_native_draws.cpp:440 (constexpr there;
// the constant is the default of the cvar below, and the excluded file that
// defined it is not in the iOS build)
constexpr int32_t kTexturesMbMaxByDefault = 512;
// from app/src/me/masseffect/masseffect_native_draws.cpp
REXCVAR_DEFINE_INT32(masseffect_native_textures_mb_max, kTexturesMbMaxByDefault, "MASSEFFECT",
                     "Native renderer: MB of textures above which those unused for the longest time are released "
                     "(at least 120 frames), down to 75 %. If the game asks for them again, they are uploaded "
                     "again. 0 = no limit, as before")
    .range(0, 4096)
    .lifecycle(rex::cvar::Lifecycle::kInitOnly);
// from app/src/me/masseffect/masseffect_native_textures_pool.cpp
REXCVAR_DEFINE_BOOL(masseffect_native_textures_pool, true, "MASSEFFECT",
                    "Native renderer: textures take pieces of large memory blocks instead of making a "
                    "dedicated allocation each. On Horizon every dedicated allocation costs ~1.9 ms of CPU "
                    "(one nvMapCreate, TWO address reservations and TWO mappings), and the image does not "
                    "change. Turning it off goes back to one allocation per texture")
    .lifecycle(rex::cvar::Lifecycle::kInitOnly);
// from app/src/me/masseffect/masseffect_native_textures_pool.cpp
REXCVAR_DEFINE_INT32(masseffect_native_textures_pool_slab_mb, 32, "MASSEFFECT",
                     "Native renderer: size in MB of each large block of the texture pool. Larger = fewer "
                     "system allocations, but each new block costs a memset of that size")
    .range(4, 256)
    .lifecycle(rex::cvar::Lifecycle::kInitOnly);
// from app/src/me/masseffect/masseffect_native_draws.cpp
REXCVAR_DEFINE_BOOL(masseffect_native_tile_fast, true, "MASSEFFECT",
                    "Native renderer: texture untiling in 16-byte steps, with the row "
                    "computation done once. The first 2000 levels are checked against the regular path "
                    "and, if one differs, the fast path switches itself off. false = regular block-by-block path");
// from app/src/me/masseffect/masseffect_native_draws.cpp
REXCVAR_DEFINE_DOUBLE(masseffect_native_tonemap_7e3_scale, 0.03125, "Mass Effect",
                      "Scale applied to c0.x of the UE3 tone map when the 7e3 correction is active. "
                      "The default is 1/32; allows A/B sweeps without recompiling");
// from app/src/me/masseffect/masseffect_native_draws.cpp
REXCVAR_DEFINE_INT32(masseffect_native_upload_memory, 0, "MASSEFFECT",
                     "Native renderer: upload buffer memory. 0 = the one the SDK picks (on the Switch, without "
                     "CPU cache), 1 = with CPU cache (published with vkFlushMappedMemoryRanges before "
                     "submitting), 2 = without CPU cache")
    .lifecycle(rex::cvar::Lifecycle::kInitOnly);
// from app/src/me/masseffect/masseffect_native_draws.cpp
REXCVAR_DEFINE_BOOL(masseffect_native_uploads_help, true, "MASSEFFECT",
                    "Native renderer: when the ring thread has to wait for vertex copies, "
                    "it copies by itself those the copy thread has not started yet and waits for the one in "
                    "progress with priority inheritance. Same data (self-checked). false = waits as before")
    .lifecycle(rex::cvar::Lifecycle::kInitOnly);
// from app/src/me/masseffect/masseffect_native_draws.cpp
REXCVAR_DEFINE_BOOL(masseffect_native_uploads_thread, false, "MASSEFFECT",
                    "Native renderer: copies vertices on a separate thread. On Mass Effect it is experimental: "
                    "dynamic buffers can be rewritten before the thread reads them; false keeps "
                    "a coherent snapshot on the ring thread")
    .lifecycle(rex::cvar::Lifecycle::kInitOnly);
// from app/src/me/masseffect/masseffect_native_draws.cpp
REXCVAR_DEFINE_INT32(masseffect_native_uploads_thread_core, -2, "MASSEFFECT",
                     "Native renderer: preferred core of the vertex-copy thread. -2 = one "
                     "different from the ring's; -1 = no preference (as up to build 190); 0-2 = that core")
    .range(-2, 2)
    .lifecycle(rex::cvar::Lifecycle::kInitOnly);
// from app/src/me/masseffect/masseffect_native_draws.cpp
REXCVAR_DEFINE_INT32(masseffect_native_uploads_thread_priority, 0x2E, "MASSEFFECT",
                     "Native renderer: priority of the vertex-copy thread. 0x2E: below "
                     "the ring (0x2D) and above the guest (0x3A-0x3B), so it copies while the "
                     "ring records. 0x3B = as up to build 186")
    .range(0x2C, 0x3B)
    .lifecycle(rex::cvar::Lifecycle::kInitOnly);
// from app/src/me/masseffect/masseffect_native_draws.cpp
REXCVAR_DEFINE_BOOL(masseffect_native_util_height_memo, true, "MASSEFFECT",
                    "Native renderer: the usable height of the target is stored in the map entry "
                    "of the last pitch, without looking it up on every draw. Self-checked. false = as before");
// from app/src/me/masseffect/masseffect_native_draws.cpp
REXCVAR_DEFINE_BOOL(masseffect_native_vertices_base_zero, true, "MASSEFFECT",
                    "Native renderer: for draws with a single vertex bind, the upload "
                    "buffer stays bound at 0 and the draw is shifted with vertexOffset/firstVertex, without a "
                    "vkCmdBindVertexBuffers per draw. The GPU reads the same bytes. false = as before");
// from app/src/me/me_native_system.cpp
REXCVAR_DEFINE_INT32(masseffect_native_vs_identity_tolerance, 0, "Mass Effect",
                     "Experimental: a vertex shader the ring loaded may differ from its library candidate (same size, "
                     "fetches still checked) in up to N ALU/CF words and still be drawn with that candidate. 0 = "
                     "exact identity (the draw is dropped when no candidate matches, as before). Try 4-16 when the "
                     "log shows 'unresolved draw shader pairs' (e.g. VS CD057930742AFE84, 120 words, one draw per "
                     "frame in the pause menu); see the '[native] VS word diff' lines")
    .range(0, 64)
    .lifecycle(rex::cvar::Lifecycle::kInitOnly);
// from app/src/me/masseffect/masseffect_native_draws.cpp
REXCVAR_DEFINE_BOOL(masseffect_native_vs_pruned_outputs, true, "Mass Effect",
                    "Vertex shaders (package v30+) write only the outputs the pipeline's pixel shader reads "
                    "(specialization constant 60). false = all 22 outputs, as before. banjo-nx: Banjo's shader "
                    "packages have it from 2026-10-15 (before, the constant was passed and ignored); in the non-CPU "
                    "group (banjo_noncpu_enhancements = false turns it off). Exact: the pixel shader never reads the "
                    "outputs it removes. A pipeline without a pixel shader keeps only the position");
// from app/src/me/masseffect/masseffect_native_draws.cpp
REXCVAR_DEFINE_BOOL(masseffect_native_z_early, true, "MASSEFFECT",
                    "Native renderer: for draws that test depth but do NOT "
                    "write it (smoke, particles, glass, decals), declares EarlyFragmentTests in the "
                    "pixel shader so the GPU tests depth BEFORE shading instead of after. "
                    "Without this, any shader with an alpha test or kill shades all its fragments "
                    "even when they end up hidden. The image is identical: there is no Z write to move ahead");
// from app/src/me/masseffect/masseffect_native_targets.cpp
REXCVAR_DEFINE_BOOL(masseffect_native_zcull, true, "MASSEFFECT",
                    "Hierarchical depth culling (ZCULL): removes TRANSFER_DST from the game's "
                    "depth buffers so the driver gives them a ZCULL plane");
// from app/src/me/masseffect/masseffect_native_draws.cpp
REXCVAR_DEFINE_BOOL(masseffect_nvk_cache_per_stage, false, "Mass Effect",
                    "NVK: per-stage shader cache keys (runtime disable_lto), so a VS or PS already compiled for "
                    "another pipeline is not compiled again; needs the patched driver");
// from app/src/me/me_native_system.cpp
REXCVAR_DEFINE_BOOL(masseffect_renderer_native, false,  /* banjo-nx: off until it draws Banjo correctly */ "Mass Effect",
                    "Switch: use the native renderer (true) or ReXGlue's Xenos emulation (false, needs "
                    "gpu_plugin = \"xenos\")")
    .lifecycle(rex::cvar::Lifecycle::kInitOnly);
// from app/src/me/me_native_system.cpp
REXCVAR_DEFINE_BOOL(masseffect_shaders_index, true, "Mass Effect",
                    "If masseffect_shaders.mesp.idx matches the package, load only that index (entry table and "
                    "original containers) and read each shader's SPIR-V from the package on first use; otherwise, or "
                    "with false, load the whole package as before")
    .lifecycle(rex::cvar::Lifecycle::kInitOnly);
// from app/src/me/masseffect/masseffect_native_draws.cpp
REXCVAR_DEFINE_BOOL(masseffect_shaders_preload, true, "Mass Effect",
                    "With the shader index (masseffect_shaders.mesp.idx, SPIR-V read on first use), a background "
                    "thread reads at start-up the SPIR-V of every shader in the pipeline prewarm list "
                    "(cache/masseffect_native_pipelines.bin), so the ring does not read the SD card when it first uses them")
    .lifecycle(rex::cvar::Lifecycle::kInitOnly);
// from app/src/me/masseffect/masseffect_native_draws.cpp
REXCVAR_DEFINE_BOOL(masseffect_shadows_no_vegetation, false, "MASSEFFECT",
                    "Do not draw alpha-tested geometry into the shadow map: trees, bushes and "
                    "wire fences. They are 55 % of the pass draws and 12 % of its triangles, "
                    "so this saves little GPU time (-1.2 ms) and quite a lot of CPU time (-3.1 ms). Trees stop "
                    "casting shadows");
// from app/src/me/masseffect/masseffect_native_draws.cpp
REXCVAR_DEFINE_BOOL(masseffect_shared_native_cache, true, "MASSEFFECT",
                    "Native renderer: the per-draw shared constants (488 bytes) "
                    "in a small buffer WITH CPU cache, separate from the upload buffer. Measured in build 155: writing them without "
                    "cache cost 2.0 us per draw and with cache 0.4. Only with UBO constants")
    .lifecycle(rex::cvar::Lifecycle::kInitOnly);
// from app/src/me/me_native_system.cpp
REXCVAR_DEFINE_BOOL(masseffect_vblank_sleep_exact, true, "Mass Effect",
                    "Native renderer: the vblank thread sleeps until the exact next vblank instead of 1 ms steps")
    .lifecycle(rex::cvar::Lifecycle::kInitOnly);
