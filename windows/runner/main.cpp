#include <flutter/dart_project.h>
#include <flutter/flutter_view_controller.h>
#include <dwmapi.h>
#include <windows.h>

#include "flutter_window.h"
#include "utils.h"

int APIENTRY wWinMain(_In_ HINSTANCE instance, _In_opt_ HINSTANCE prev,
                      _In_ wchar_t *command_line, _In_ int show_command) {
  // Attach to console when present (e.g., 'flutter run') or create a
  // new console when running with a debugger.
  if (!::AttachConsole(ATTACH_PARENT_PROCESS) && ::IsDebuggerPresent()) {
    CreateAndAttachConsole();
  }

  // Initialize COM, so that it is available for use in the library and/or
  // plugins.
  ::CoInitializeEx(nullptr, COINIT_APARTMENTTHREADED);

  flutter::DartProject project(L"data");

  std::vector<std::string> command_line_arguments =
      GetCommandLineArguments();

  project.set_dart_entrypoint_arguments(std::move(command_line_arguments));

  FlutterWindow window(project);
  Win32Window::Point origin(10, 10);
  Win32Window::Size size(1280, 720);
  if (!window.Create(L"organizer_patch_manager", origin, size)) {
    return EXIT_FAILURE;
  }
  const BOOL dark_mode = TRUE;
  const COLORREF caption_color = RGB(11, 11, 11);
  const COLORREF border_color = RGB(43, 43, 43);
  const COLORREF text_color = RGB(242, 242, 242);
  ::DwmSetWindowAttribute(window.GetHandle(), DWMWA_USE_IMMERSIVE_DARK_MODE,
                          &dark_mode, sizeof(dark_mode));
  ::DwmSetWindowAttribute(window.GetHandle(), DWMWA_CAPTION_COLOR,
                          &caption_color, sizeof(caption_color));
  ::DwmSetWindowAttribute(window.GetHandle(), DWMWA_BORDER_COLOR,
                          &border_color, sizeof(border_color));
  ::DwmSetWindowAttribute(window.GetHandle(), DWMWA_TEXT_COLOR, &text_color,
                          sizeof(text_color));
  window.SetQuitOnClose(true);

  ::MSG msg;
  while (::GetMessage(&msg, nullptr, 0, 0)) {
    ::TranslateMessage(&msg);
    ::DispatchMessage(&msg);
  }

  ::CoUninitialize();
  return EXIT_SUCCESS;
}
