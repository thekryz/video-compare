#pragma once
#ifdef ENABLE_GUI

#include "imgui.h"

// Shared colour constants for the video-compare GUI overlay.
// Extracted from the custom dark theme in gui_manager.cpp and the
// HTML reference design (teal/gold on deep-dark background).
namespace GuiTheme {

// ── Palette ─────────────────────────────────────────────────────
constexpr ImVec4 kBg          = {0.008f, 0.039f, 0.051f, 0.94f};  // #010a0c
constexpr ImVec4 kSurface     = {0.008f, 0.102f, 0.129f, 0.94f};  // #021a21
constexpr ImVec4 kSurfaceHov  = {0.012f, 0.165f, 0.212f, 1.00f};  // #032a36
constexpr ImVec4 kGold        = {1.000f, 0.843f, 0.000f, 1.00f};  // #FFD700
constexpr ImVec4 kGoldDim     = {1.000f, 0.843f, 0.000f, 0.70f};
constexpr ImVec4 kTealPrimary = {0.000f, 0.420f, 0.459f, 1.00f};  // #006B75
constexpr ImVec4 kTealLight   = {0.000f, 0.576f, 0.639f, 1.00f};  // #0093A3
constexpr ImVec4 kText        = {0.878f, 0.949f, 0.961f, 1.00f};  // #e0f2f5
constexpr ImVec4 kTextDim     = {0.500f, 0.600f, 0.620f, 1.00f};
constexpr ImVec4 kBorder      = {0.016f, 0.263f, 0.329f, 1.00f};  // #044354

// ── Layout constants ────────────────────────────────────────────
constexpr float kToolbarHeight   = 80.0f;   // total height of bottom toolbar
constexpr float kSettingsWidth   = 280.0f;  // settings sidebar width
constexpr float kAutoHideDelayS  = 3.0f;    // seconds before toolbar fades
constexpr float kFadeDurationS   = 0.3f;    // fade-out duration in seconds

}  // namespace GuiTheme

#endif  // ENABLE_GUI
