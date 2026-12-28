// The windows of our own: the launcher and the options, in the game's style.

#include "interface.h"
#include "view.h"

#include "imgui.h"
#include "imgui_impl_sdl3.h"
#include "imgui_impl_sdlrenderer3.h"

// The colours of Rapture: brass, deep sea green and the red of the health bar.
static const ImVec4 brass(0.80f, 0.62f, 0.33f, 1);
static const ImVec4 bright_brass(0.97f, 0.83f, 0.54f, 1);
static const ImVec4 dark_brass(0.36f, 0.26f, 0.13f, 1);
static const ImVec4 deep_sea(0.02f, 0.07f, 0.07f, 0.96f);
static const ImVec4 sea(0.05f, 0.17f, 0.16f, 1);
static const ImVec4 bright_sea(0.09f, 0.31f, 0.28f, 1);
static const ImVec4 paper(0.93f, 0.89f, 0.77f, 1);
static const ImVec4 health_red(0.90f, 0.36f, 0.22f, 1);
static const ImVec4 clear(0, 0, 0, 0);

const float TEXT_SIZE = 18;

static void ApplyTheme() {
  ImGuiStyle &style = ImGui::GetStyle();
  style.WindowBorderSize = 0;
  style.WindowPadding = ImVec2(34, 30);
  style.FramePadding = ImVec2(12, 7);
  style.FrameBorderSize = 1;
  style.ItemSpacing = ImVec2(10, 11);
  style.GrabMinSize = 16;
  style.WindowTitleAlign = ImVec2(0.5f, 0.5f);

  ImVec4 *colours = style.Colors;
  colours[ImGuiCol_Text] = paper;
  colours[ImGuiCol_TextDisabled] = brass;
  colours[ImGuiCol_WindowBg] = deep_sea;
  colours[ImGuiCol_PopupBg] = deep_sea;
  colours[ImGuiCol_Border] = brass;
  colours[ImGuiCol_FrameBg] = sea;
  colours[ImGuiCol_FrameBgHovered] = bright_sea;
  colours[ImGuiCol_FrameBgActive] = bright_sea;
  colours[ImGuiCol_CheckMark] = health_red;
  colours[ImGuiCol_SliderGrab] = brass;
  colours[ImGuiCol_SliderGrabActive] = bright_brass;
  colours[ImGuiCol_Button] = dark_brass;
  colours[ImGuiCol_ButtonHovered] = ImVec4(0.55f, 0.40f, 0.19f, 1);
  colours[ImGuiCol_ButtonActive] = brass;
  colours[ImGuiCol_Header] = dark_brass;
  colours[ImGuiCol_HeaderHovered] = ImVec4(0.55f, 0.40f, 0.19f, 1);
  colours[ImGuiCol_HeaderActive] = brass;
  colours[ImGuiCol_Separator] = brass;
  colours[ImGuiCol_NavCursor] = bright_brass;
}

void Interface_Open(SDL_Window *window, SDL_Renderer *renderer) {
  ImGui::CreateContext();
  ImGuiIO &io = ImGui::GetIO();
  io.IniFilename = NULL;
  io.ConfigFlags |= ImGuiConfigFlags_NavEnableKeyboard | ImGuiConfigFlags_NavEnableGamepad;
  io.Fonts->AddFontDefaultVector();
  ImGui::GetStyle().FontSizeBase = TEXT_SIZE;
  ApplyTheme();
  ImGui_ImplSDL3_InitForSDLRenderer(window, renderer);
  ImGui_ImplSDLRenderer3_Init(renderer);
}

void Interface_Close() {
  ImGui_ImplSDLRenderer3_Shutdown();
  ImGui_ImplSDL3_Shutdown();
  ImGui::DestroyContext();
}

void Interface_ProcessEvent(const SDL_Event *event) { ImGui_ImplSDL3_ProcessEvent(event); }

void Interface_Begin() {
  ImGui_ImplSDLRenderer3_NewFrame();
  ImGui_ImplSDL3_NewFrame();
  ImGui::NewFrame();
}

void Interface_End(SDL_Renderer *renderer) {
  ImGui::Render();
  ImGui_ImplSDLRenderer3_RenderDrawData(ImGui::GetDrawData(), renderer);
}

// Two brass lines with stepped corners, like the frames in Rapture.
static void DrawFrame() {
  ImDrawList *list = ImGui::GetWindowDrawList();
  ImVec2 low = ImGui::GetWindowPos();
  ImVec2 high = ImVec2(low.x + ImGui::GetWindowWidth(), low.y + ImGui::GetWindowHeight());
  for (int i = 0; i < 2; i++) {
    float inset = 5.0f + i * 6;
    float step = i == 0 ? 8.0f : 14.0f;
    float left = low.x + inset, right = high.x - inset, top = low.y + inset, bottom = high.y - inset;
    const ImVec2 points[] = {{left + step, top},     {right - step, top},    {right - step, top + step},
                             {right, top + step},    {right, bottom - step}, {right - step, bottom - step},
                             {right - step, bottom}, {left + step, bottom},  {left + step, bottom - step},
                             {left, bottom - step},  {left, top + step},     {left + step, top + step}};
    list->AddPolyline(points, IM_ARRAYSIZE(points), ImGui::GetColorU32(i == 0 ? brass : dark_brass), ImDrawFlags_Closed,
                      i == 0 ? 2.0f : 1.0f);
  }
}

static void CentreText(const ImVec4 &colour, const char *text) {
  float room = ImGui::GetContentRegionAvail().x - ImGui::CalcTextSize(text).x;
  ImGui::SetCursorPosX(ImGui::GetCursorPosX() + (room > 0 ? room / 2 : 0));
  ImGui::TextColored(colour, "%s", text);
}

// A heading above a fan of rays.
static void DrawHeading(const char *text) {
  ImDrawList *list = ImGui::GetWindowDrawList();
  ImGui::PushFont(NULL, TEXT_SIZE * 1.9f);
  CentreText(bright_brass, text);
  ImGui::PopFont();
  ImVec2 start = ImGui::GetCursorScreenPos();
  float width = ImGui::GetContentRegionAvail().x;
  ImVec2 middle(start.x + width / 2, start.y + 16);
  for (int i = -3; i <= 3; i++) {
    float reach = 16.0f - (i < 0 ? -i : i) * 2.5f;
    list->AddLine(middle, ImVec2(middle.x + i * 7, middle.y - reach), ImGui::GetColorU32(brass), 1.5f);
  }
  list->AddLine(ImVec2(start.x, middle.y), ImVec2(start.x + width, middle.y), ImGui::GetColorU32(brass), 1.5f);
  ImGui::Dummy(ImVec2(0, 24));
}

static void OpenPanel(const char *name, float width, float height) {
  ImVec2 screen = ImGui::GetIO().DisplaySize;
  width = width < screen.x ? width : screen.x;
  height = height < screen.y ? height : screen.y;
  ImGui::SetNextWindowPos(ImVec2(screen.x / 2, screen.y / 2), ImGuiCond_Always, ImVec2(0.5f, 0.5f));
  ImGui::SetNextWindowSize(ImVec2(width, height));
  ImGui::Begin(name, NULL,
               ImGuiWindowFlags_NoTitleBar | ImGuiWindowFlags_NoResize | ImGuiWindowFlags_NoMove |
                   ImGuiWindowFlags_NoSavedSettings);
  DrawFrame();
}

static bool WideButton(const char *text) { return ImGui::Button(text, ImVec2(-1, 40)); }

bool Interface_DrawLauncher(const std::string &message, bool is_dragging) {
  ImVec2 screen = ImGui::GetIO().DisplaySize;
  OpenPanel("Launcher", screen.x, screen.y);
  ImGui::Dummy(ImVec2(0, 6));
  DrawHeading("BIOSHOCK 3D");
  CentreText(paper, "Drag your bio3d.mod file here or choose it below.");
  ImGui::Dummy(ImVec2(0, 4));

  ImVec2 low = ImGui::GetCursorScreenPos();
  float bottom_part = 40 + ImGui::GetTextLineHeightWithSpacing() * 3 + 24;
  float height = ImGui::GetContentRegionAvail().y - bottom_part;
  height = height > 70 ? height : 70;
  ImVec2 high(low.x + ImGui::GetContentRegionAvail().x, low.y + height);
  ImDrawList *list = ImGui::GetWindowDrawList();
  list->AddRectFilled(low, high, ImGui::GetColorU32(is_dragging ? bright_sea : sea));
  list->AddRect(low, high, ImGui::GetColorU32(is_dragging ? bright_brass : dark_brass), 0.0f, 2.0f);
  const char *hint = "Drop bio3d.mod here";
  ImVec2 size = ImGui::CalcTextSize(hint);
  list->AddText(ImVec2((low.x + high.x - size.x) / 2, (low.y + high.y - size.y) / 2), ImGui::GetColorU32(bright_brass),
                hint);
  ImGui::Dummy(ImVec2(0, height));

  bool is_choosing = WideButton("Choose bio3d.mod...");
  ImGui::PushStyleColor(ImGuiCol_Text, health_red);
  ImGui::TextWrapped("%s", message.c_str());
  ImGui::PopStyleColor();
  ImGui::End();
  return is_choosing;
}

static void DrawKeys() {
  static const char *const keys[][2] = {{"W A S D", "Walk"},
                                        {"Arrows", "Turn and look; choose in menus"},
                                        {"Space, left click", "Attack; choose in menus"},
                                        {"E", "Use, pick up"},
                                        {"Q", "Plasmids; hold for the wheel"},
                                        {"F", "Weapons; hold for the wheel"},
                                        {"Tab", "Change ammunition"},
                                        {"R", "Reload, refill EVE; left menu button"},
                                        {"H", "First aid; right menu button"},
                                        {"C, Enter", "Crouch; choose in menus"},
                                        {"Esc, Backspace", "Pause menu, back"},
                                        {"0-9 * #", "The phone's own keys"}};
  if (ImGui::BeginTable("keys", 2)) {
    ImGui::TableSetupColumn("key", ImGuiTableColumnFlags_WidthFixed);
    ImGui::TableSetupColumn("meaning", ImGuiTableColumnFlags_WidthStretch);
    for (const auto &key : keys) {
      ImGui::TableNextColumn();
      ImGui::TextColored(bright_brass, "%s", key[0]);
      ImGui::TableNextColumn();
      ImGui::TextWrapped("%s", key[1]);
    }
    ImGui::EndTable();
  }
}

static const int window_sizes[][2] = {{720, 960},   {960, 720},   {1280, 720},  {1280, 800}, {1600, 900},
                                      {1920, 1080}, {2560, 1080}, {2560, 1440}, {3840, 2160}};

static void DescribeResolution(char *text, size_t size, int scale) {
  ImVec2 screen = ImGui::GetIO().DisplaySize;
  int width;
  int height;
  View_Measure(scale, (int)screen.x, (int)screen.y, &width, &height);
  snprintf(text, size, "%d x %d", width, height);
}

OptionsAnswer Interface_DrawOptions(PlayerSettings *settings) {
  OptionsAnswer answer = OPTIONS_STAY;
  bool is_changed = false;
  char text[64];

  OpenPanel("Options", 540, 860);
  DrawHeading("OPTIONS");
  ImGui::PushItemWidth(ImGui::GetContentRegionAvail().x * 0.52f);

  if (ImGui::IsWindowAppearing()) {
    ImGui::SetKeyboardFocusHere();
  }
  snprintf(text, sizeof(text), "%d x %d", settings->window_width, settings->window_height);
  ImGui::BeginDisabled(settings->is_fullscreen != 0);
  if (ImGui::BeginCombo("Window", text)) {
    for (const auto &size : window_sizes) {
      snprintf(text, sizeof(text), "%d x %d", size[0], size[1]);
      if (ImGui::Selectable(text, settings->window_width == size[0] && settings->window_height == size[1])) {
        settings->window_width = size[0];
        settings->window_height = size[1];
        is_changed = true;
      }
    }
    ImGui::EndCombo();
  }
  ImGui::EndDisabled();
  bool is_fullscreen = settings->is_fullscreen != 0;
  if (ImGui::Checkbox("Fullscreen", &is_fullscreen)) {
    settings->is_fullscreen = is_fullscreen;
    is_changed = true;
  }

  DescribeResolution(text, sizeof(text), settings->picture_scale);
  if (ImGui::BeginCombo("Resolution", text)) {
    for (int scale = 1; scale <= SHARPEST_PICTURE; scale++) {
      DescribeResolution(text, sizeof(text), scale);
      if (ImGui::Selectable(text, settings->picture_scale == scale)) {
        settings->picture_scale = scale;
        is_changed = true;
      }
    }
    ImGui::EndCombo();
  }
  bool is_smooth = settings->is_smooth != 0;
  if (ImGui::Checkbox("Smooth the picture", &is_smooth)) {
    settings->is_smooth = is_smooth;
    is_changed = true;
  }
  is_changed |= ImGui::SliderInt("Field of view", &settings->field_of_view, NORMAL_FIELD_OF_VIEW, WIDEST_FIELD_OF_VIEW,
                                 "%d degrees", ImGuiSliderFlags_AlwaysClamp);
  is_changed |= ImGui::SliderInt("Volume", &settings->volume, 0, 100, "%d%%", ImGuiSliderFlags_AlwaysClamp);
  ImGui::PopItemWidth();
  ImGui::SeparatorText("Keys");
  DrawKeys();
  ImGui::Dummy(ImVec2(0, 2));
  if (WideButton("Back to the game")) {
    answer = OPTIONS_CLOSE;
  }
  if (WideButton("Quit")) {
    answer = OPTIONS_QUIT;
  }
  ImGui::End();
  return answer != OPTIONS_STAY ? answer : is_changed ? OPTIONS_CHANGED : OPTIONS_STAY;
}

void Interface_DrawNote(const char *text, float opacity) {
  ImVec2 screen = ImGui::GetIO().DisplaySize;
  ImVec2 size = ImGui::CalcTextSize(text);
  ImVec2 low((screen.x - size.x) / 2 - 14, screen.y - size.y - 34);
  ImVec2 high(low.x + size.x + 28, low.y + size.y + 16);
  ImDrawList *list = ImGui::GetForegroundDrawList();
  ImVec4 back = deep_sea, edge = brass, ink = paper;
  back.w = edge.w = ink.w = opacity;
  list->AddRectFilled(low, high, ImGui::GetColorU32(back));
  list->AddRect(low, high, ImGui::GetColorU32(edge));
  list->AddText(ImVec2(low.x + 14, low.y + 8), ImGui::GetColorU32(ink), text);
}
