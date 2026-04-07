#include "gui_controls.h"

#ifdef ENABLE_GUI

#include <algorithm>
#include <cmath>
#include <cstdio>
#include "display.h"
#include "gui_theme.h"
#include "imgui.h"

// Speed presets: level → factor = pow(2^(1/6), level)
// We expose a fixed set of common speeds in the dropdown.
static const struct {
  const char* label;
  float level;
} kSpeedPresets[] = {
    {"0.25x", -12.0f},
    {"0.5x", -6.0f},
    {"1x", 0.0f},
    {"2x", 6.0f},
    {"4x", 12.0f},
};
static constexpr int kNumSpeedPresets = sizeof(kSpeedPresets) / sizeof(kSpeedPresets[0]);

// Format seconds as MM:SS.mmm
static void format_time(char* buf, size_t buf_size, float seconds) {
  if (seconds < 0.0f || !std::isfinite(seconds)) {
    seconds = 0.0f;
  }
  const float rounded_millis = std::round(seconds * 1000.0f);
  const int total_ms = static_cast<int>(rounded_millis);
  const int ms = total_ms % 1000;
  const int total_s = total_ms / 1000;
  const int s = total_s % 60;
  const int m = (total_s / 60) % 60;
  const int h = total_s / 3600;
  if (h > 0) {
    std::snprintf(buf, buf_size, "%02d:%02d:%02d.%03d", h, m, s, ms);
  } else {
    std::snprintf(buf, buf_size, "%02d:%02d.%03d", m, s, ms);
  }
}

// Find the closest speed preset index for a given level.
static int closest_speed_preset(float level) {
  int best = 2;  // default to 1x
  float best_dist = 9999.0f;
  for (int i = 0; i < kNumSpeedPresets; i++) {
    float dist = std::fabs(kSpeedPresets[i].level - level);
    if (dist < best_dist) {
      best_dist = dist;
      best = i;
    }
  }
  return best;
}

GuiControls::GuiControls() {}

void GuiControls::on_mouse_activity() {
  idle_timer_ = 0.0f;
}

bool GuiControls::is_visible() const {
  return alpha_ > 0.01f;
}

void GuiControls::draw(Display& display, float left_pts, float right_pts, float duration, float dt) {
  // Auto-hide logic
  const bool mouse_over_gui = ImGui::GetIO().WantCaptureMouse;
  if (mouse_over_gui || settings_open_) {
    idle_timer_ = 0.0f;
  } else {
    idle_timer_ += dt;
  }

  // Fade alpha
  if (idle_timer_ < GuiTheme::kAutoHideDelayS) {
    alpha_ = std::min(1.0f, alpha_ + dt / GuiTheme::kFadeDurationS);
  } else {
    alpha_ = std::max(0.0f, alpha_ - dt / GuiTheme::kFadeDurationS);
  }

  if (alpha_ < 0.01f) {
    return;
  }

  const int win_w = display.get_window_width();
  const int win_h = display.get_window_height();
  if (win_w <= 0 || win_h <= 0) {
    return;
  }

  const float toolbar_h = GuiTheme::kToolbarHeight;

  ImGui::PushStyleVar(ImGuiStyleVar_Alpha, alpha_);
  ImGui::PushStyleVar(ImGuiStyleVar_WindowPadding, ImVec2(12.0f, 6.0f));
  ImGui::PushStyleVar(ImGuiStyleVar_ItemSpacing, ImVec2(8.0f, 4.0f));
  ImGui::PushStyleColor(ImGuiCol_WindowBg, GuiTheme::kSurface);
  ImGui::PushStyleColor(ImGuiCol_Border, GuiTheme::kBorder);

  ImGui::SetNextWindowPos(ImVec2(0.0f, static_cast<float>(win_h) - toolbar_h), ImGuiCond_Always);
  ImGui::SetNextWindowSize(ImVec2(static_cast<float>(win_w), toolbar_h), ImGuiCond_Always);

  const ImGuiWindowFlags flags = ImGuiWindowFlags_NoTitleBar | ImGuiWindowFlags_NoResize | ImGuiWindowFlags_NoMove | ImGuiWindowFlags_NoScrollbar | ImGuiWindowFlags_NoCollapse |
                                 ImGuiWindowFlags_NoBringToFrontOnFocus | ImGuiWindowFlags_NoSavedSettings;

  if (ImGui::Begin("##toolbar", nullptr, flags)) {
    // ── Row 1: Transport + Seek Slider + Time ────────────────────────

    // Transport buttons
    const bool is_playing = display.get_play();

    // Frame step backward
    if (ImGui::Button("<<")) {
      display.set_seek_relative(-10.0f);
    }
    ImGui::SameLine();
    if (ImGui::Button("<")) {
      display.set_frame_navigation_delta(-1);
    }
    ImGui::SameLine();

    // Play/Pause - gold accent button
    ImGui::PushStyleColor(ImGuiCol_Button, is_playing ? GuiTheme::kTealPrimary : GuiTheme::kGold);
    ImGui::PushStyleColor(ImGuiCol_ButtonHovered, is_playing ? GuiTheme::kTealLight : GuiTheme::kGoldDim);
    ImGui::PushStyleColor(ImGuiCol_ButtonActive, GuiTheme::kGold);
    ImGui::PushStyleColor(ImGuiCol_Text, is_playing ? GuiTheme::kText : ImVec4(0, 0, 0, 1));
    if (ImGui::Button(is_playing ? "PAUSE" : " PLAY ", ImVec2(64.0f, 0.0f))) {
      display.set_play(!is_playing);
    }
    ImGui::PopStyleColor(4);
    ImGui::SameLine();

    // Frame step forward
    if (ImGui::Button(">")) {
      display.set_frame_navigation_delta(1);
    }
    ImGui::SameLine();
    if (ImGui::Button(">>")) {
      display.set_seek_relative(10.0f);
    }
    ImGui::SameLine();

    // Time display
    char time_buf[64];
    char dur_buf[64];
    format_time(time_buf, sizeof(time_buf), left_pts);
    format_time(dur_buf, sizeof(dur_buf), static_cast<float>(duration));

    ImGui::PushStyleColor(ImGuiCol_Text, GuiTheme::kTealLight);
    ImGui::Text("%s / %s", time_buf, dur_buf);
    ImGui::PopStyleColor();

    // ── Row 2: Seek slider (full width) ──────────────────────────────

    float seek_fraction = (duration > 0.0) ? static_cast<float>(left_pts / duration) : 0.0f;
    seek_fraction = std::clamp(seek_fraction, 0.0f, 1.0f);
    last_seek_fraction_ = seek_fraction;

    ImGui::PushItemWidth(-1.0f);
    ImGui::PushStyleColor(ImGuiCol_SliderGrab, GuiTheme::kTealLight);
    ImGui::PushStyleColor(ImGuiCol_SliderGrabActive, GuiTheme::kGold);
    if (ImGui::SliderFloat("##seek", &seek_fraction, 0.0f, 1.0f, "")) {
      display.set_seek_relative(seek_fraction);
      display.set_seek_from_start(true);
    }
    ImGui::PopStyleColor(2);
    ImGui::PopItemWidth();

    // ── Row 3: Mode / Speed / Shift / Gear ───────────────────────────

    // Subtraction toggle
    bool sub_mode = display.get_subtraction_mode();
    if (ImGui::Checkbox("DIFF", &sub_mode)) {
      display.set_subtraction_mode(sub_mode);
    }
    ImGui::SameLine();

    // Diff mode dropdown (only when subtraction is active)
    if (sub_mode) {
      static const char* diff_mode_names[] = {"Abs (Legacy)", "Abs Linear", "Abs Sqrt", "Signed"};
      int diff_idx = static_cast<int>(display.get_diff_mode());
      ImGui::PushItemWidth(100.0f);
      if (ImGui::Combo("##diffmode", &diff_idx, diff_mode_names, 4)) {
        display.set_diff_mode(static_cast<Display::DiffMode>(diff_idx));
      }
      ImGui::PopItemWidth();
      ImGui::SameLine();

      bool luma = display.get_diff_luma_only();
      if (ImGui::Checkbox("Luma", &luma)) {
        display.set_diff_luma_only(luma);
      }
      ImGui::SameLine();
    }

    ImGui::SameLine(0.0f, 20.0f);

    // Speed dropdown
    ImGui::PushStyleColor(ImGuiCol_Text, GuiTheme::kTextDim);
    ImGui::Text("SPEED");
    ImGui::PopStyleColor();
    ImGui::SameLine();

    int speed_idx = closest_speed_preset(display.get_playback_speed_level());
    ImGui::PushItemWidth(70.0f);
    if (ImGui::Combo("##speed", &speed_idx, [](void*, int idx, const char** out_text) -> bool {
          *out_text = kSpeedPresets[idx].label;
          return true;
        },
                      nullptr, kNumSpeedPresets)) {
      display.gui_update_playback_speed(kSpeedPresets[speed_idx].level);
    }
    ImGui::PopItemWidth();
    ImGui::SameLine(0.0f, 20.0f);

    // Time-shift controls
    ImGui::PushStyleColor(ImGuiCol_Text, GuiTheme::kTextDim);
    ImGui::Text("SHIFT");
    ImGui::PopStyleColor();
    ImGui::SameLine();

    if (ImGui::SmallButton("-##shift")) {
      display.set_shift_right_frames(-1);
    }
    ImGui::SameLine();
    if (ImGui::SmallButton("+##shift")) {
      display.set_shift_right_frames(1);
    }

    // Push to the right: Settings gear + Metrics toggle
    ImGui::SameLine(0.0f, 20.0f);

    // HUD toggle
    bool show_hud = display.get_show_hud();
    if (ImGui::Checkbox("HUD", &show_hud)) {
      display.set_show_hud(show_hud);
    }
    ImGui::SameLine(0.0f, 12.0f);

    // Metrics toggle
    if (ImGui::Button(metrics_open_ ? "[M]" : " M ")) {
      metrics_open_ = !metrics_open_;
    }
    ImGui::SameLine();

    // Settings gear
    ImGui::PushStyleColor(ImGuiCol_Button, settings_open_ ? GuiTheme::kTealPrimary : GuiTheme::kSurfaceHov);
    if (ImGui::Button("*##settings")) {
      settings_open_ = !settings_open_;
    }
    ImGui::PopStyleColor();
  }
  ImGui::End();

  ImGui::PopStyleColor(2);
  ImGui::PopStyleVar(3);
}

#endif  // ENABLE_GUI
