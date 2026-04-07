#pragma once
#ifdef ENABLE_GUI

class Display;

// Settings sidebar panel, opened via gear icon or F12.
// Exposes display, subtraction, and filter settings.
class GuiSettings {
 public:
  GuiSettings();

  // Draw the settings panel. Only call when visible.
  void draw(Display& display);
};

#endif  // ENABLE_GUI
