#pragma once
#ifdef ENABLE_GUI

class Display;

// Semi-transparent bottom toolbar with auto-hide.
// Renders play/pause, seek slider, time display, mode/speed/shift controls.
class GuiControls {
 public:
  GuiControls();

  // Draw the toolbar overlay. Called each frame between begin_frame()/end_frame().
  // left_pts / right_pts: current frame positions in seconds.
  // duration: total video duration in seconds.
  // dt: time since last frame in seconds (for auto-hide timer).
  void draw(Display& display, float left_pts, float right_pts, float duration, float dt);

  // Reset the auto-hide timer (call on mouse motion).
  void on_mouse_activity();

  // Returns true if the toolbar is currently visible (alpha > 0).
  bool is_visible() const;

  // Returns true if the settings panel should be shown.
  bool is_settings_open() const { return settings_open_; }

  // Returns true if the metrics panel should be shown.
  bool is_metrics_open() const { return metrics_open_; }

  // Toggle settings panel visibility (for F12 shortcut).
  void toggle_settings() { settings_open_ = !settings_open_; }

 private:
  float idle_timer_{0.0f};
  float alpha_{1.0f};
  bool settings_open_{false};
  bool metrics_open_{false};
  float last_seek_fraction_{0.0f};
};

#endif  // ENABLE_GUI
