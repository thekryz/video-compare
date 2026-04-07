#include "gui_metrics.h"

#ifdef ENABLE_GUI

#include "display.h"
#include "ffmpeg.h"
#include "gui_theme.h"
#include "imgui.h"

GuiMetrics::GuiMetrics() {}

void GuiMetrics::draw(Display& display, const AVFrame* left_frame, const AVFrame* right_frame) {
  if (!visible_) {
    return;
  }

  const float panel_w = 260.0f;

  ImGui::PushStyleColor(ImGuiCol_WindowBg, GuiTheme::kSurface);
  ImGui::PushStyleColor(ImGuiCol_Border, GuiTheme::kBorder);

  ImGui::SetNextWindowPos(ImVec2(8.0f, 8.0f), ImGuiCond_FirstUseEver);
  ImGui::SetNextWindowSize(ImVec2(panel_w, 0.0f), ImGuiCond_FirstUseEver);

  const ImGuiWindowFlags flags = ImGuiWindowFlags_NoCollapse | ImGuiWindowFlags_NoSavedSettings | ImGuiWindowFlags_AlwaysAutoResize;

  if (ImGui::Begin("Metrics", &visible_, flags)) {
    if (left_frame) {
      if (ImGui::CollapsingHeader("Left Frame", ImGuiTreeNodeFlags_DefaultOpen)) {
        ImGui::Text("PTS: %lld", static_cast<long long>(left_frame->pts));
        ImGui::Text("Time: %.3f s", left_frame->pts * AV_TIME_TO_SEC);
        ImGui::Text("Type: %c", av_get_picture_type_char(left_frame->pict_type));
        ImGui::Text("Size: %d x %d", left_frame->width, left_frame->height);
        ImGui::Text("Format: %d", left_frame->format);
        if (left_frame->key_frame) {
          ImGui::PushStyleColor(ImGuiCol_Text, GuiTheme::kGold);
          ImGui::Text("KEYFRAME");
          ImGui::PopStyleColor();
        }
      }
    }

    if (right_frame) {
      if (ImGui::CollapsingHeader("Right Frame", ImGuiTreeNodeFlags_DefaultOpen)) {
        ImGui::Text("PTS: %lld", static_cast<long long>(right_frame->pts));
        ImGui::Text("Time: %.3f s", right_frame->pts * AV_TIME_TO_SEC);
        ImGui::Text("Type: %c", av_get_picture_type_char(right_frame->pict_type));
        ImGui::Text("Size: %d x %d", right_frame->width, right_frame->height);
        ImGui::Text("Format: %d", right_frame->format);
        if (right_frame->key_frame) {
          ImGui::PushStyleColor(ImGuiCol_Text, GuiTheme::kGold);
          ImGui::Text("KEYFRAME");
          ImGui::PopStyleColor();
        }
      }
    }

    ImGui::Separator();

    // Delta info
    if (left_frame && right_frame) {
      const double delta = (left_frame->pts - right_frame->pts) * AV_TIME_TO_SEC;
      ImGui::Text("PTS Delta: %.3f ms", delta * 1000.0);
    }
  }
  ImGui::End();

  ImGui::PopStyleColor(2);
}

#endif  // ENABLE_GUI
