#pragma once
#ifdef ENABLE_GUI

struct AVFrame;
class Display;

// Optional metrics overlay panel showing frame info and pixel values.
class GuiMetrics {
 public:
  GuiMetrics();

  // Draw the metrics panel if visible.
  // left_frame / right_frame: current decoded frames (for PTS, pict_type).
  void draw(Display& display, const AVFrame* left_frame, const AVFrame* right_frame);

  void set_visible(bool visible) { visible_ = visible; }
  bool is_visible() const { return visible_; }

 private:
  bool visible_{false};
};

#endif  // ENABLE_GUI
