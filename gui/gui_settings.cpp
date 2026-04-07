#include "gui_settings.h"

#ifdef ENABLE_GUI

#include "display.h"
#include "gui_theme.h"
#include "imgui.h"

GuiSettings::GuiSettings() {}

void GuiSettings::draw(Display& display) {
  const int win_w = display.get_window_width();
  const int win_h = display.get_window_height();
  const float panel_w = GuiTheme::kSettingsWidth;
  const float toolbar_h = GuiTheme::kToolbarHeight;

  ImGui::PushStyleColor(ImGuiCol_WindowBg, GuiTheme::kSurface);
  ImGui::PushStyleColor(ImGuiCol_Border, GuiTheme::kBorder);

  ImGui::SetNextWindowPos(ImVec2(static_cast<float>(win_w) - panel_w, 0.0f), ImGuiCond_Always);
  ImGui::SetNextWindowSize(ImVec2(panel_w, static_cast<float>(win_h) - toolbar_h), ImGuiCond_Always);

  const ImGuiWindowFlags flags = ImGuiWindowFlags_NoMove | ImGuiWindowFlags_NoResize | ImGuiWindowFlags_NoCollapse | ImGuiWindowFlags_NoSavedSettings;

  if (ImGui::Begin("Settings", nullptr, flags)) {
    // ── Display Section ──────────────────────────────────────────
    if (ImGui::CollapsingHeader("Display", ImGuiTreeNodeFlags_DefaultOpen)) {
      // Bit depth (read-only display)
      bool use_10 = display.get_use_10_bpc();
      ImGui::Text("Bit Depth: %s", use_10 ? "10-bit" : "8-bit");

      // Bilinear texture filtering
      bool bilinear = display.get_bilinear_texture_filtering();
      if (ImGui::Checkbox("Bilinear Filtering", &bilinear)) {
        display.set_bilinear_texture_filtering(bilinear);
      }

      // Zoom level (read-only display)
      float zoom = display.get_global_zoom_factor();
      ImGui::Text("Zoom: %.0f%%", zoom * 100.0f);

      // HUD toggle
      bool show_hud = display.get_show_hud();
      if (ImGui::Checkbox("Show HUD Overlay", &show_hud)) {
        display.set_show_hud(show_hud);
      }

      // Display mode (read-only, since mode_ is const)
      const char* mode_names[] = {"Split", "VStack", "HStack"};
      int mode_idx = static_cast<int>(display.get_mode());
      ImGui::Text("Mode: %s", mode_names[mode_idx]);
    }

    ImGui::Separator();

    // ── Subtraction Section ──────────────────────────────────────
    if (ImGui::CollapsingHeader("Subtraction", ImGuiTreeNodeFlags_DefaultOpen)) {
      bool sub = display.get_subtraction_mode();
      if (ImGui::Checkbox("Enable Subtraction", &sub)) {
        display.set_subtraction_mode(sub);
      }

      if (sub) {
        static const char* diff_mode_names[] = {"Abs (Legacy)", "Abs Linear", "Abs Sqrt", "Signed Diverging"};
        int diff_idx = static_cast<int>(display.get_diff_mode());
        ImGui::PushItemWidth(-1.0f);
        if (ImGui::Combo("##diffmode_s", &diff_idx, diff_mode_names, 4)) {
          display.set_diff_mode(static_cast<Display::DiffMode>(diff_idx));
        }
        ImGui::PopItemWidth();

        bool luma = display.get_diff_luma_only();
        if (ImGui::Checkbox("Luma Only", &luma)) {
          display.set_diff_luma_only(luma);
        }
      }
    }

    ImGui::Separator();

    // ── Playback Section ─────────────────────────────────────────
    if (ImGui::CollapsingHeader("Playback", ImGuiTreeNodeFlags_DefaultOpen)) {
      float speed_level = display.get_playback_speed_level();
      float speed_factor = display.get_playback_speed_factor();
      ImGui::Text("Speed: %.2fx (level %.0f)", speed_factor, speed_level);

      ImGui::Text("Duration: %.1f s", display.get_duration());
    }

    ImGui::Separator();

    // ── Info Section ─────────────────────────────────────────────
    if (ImGui::CollapsingHeader("Info")) {
      ImGui::Text("Resolution: %d x %d", display.get_drawable_width(), display.get_drawable_height());
      ImGui::Text("Window: %d x %d", display.get_window_width(), display.get_window_height());
    }
  }
  ImGui::End();

  ImGui::PopStyleColor(2);
}

#endif  // ENABLE_GUI
