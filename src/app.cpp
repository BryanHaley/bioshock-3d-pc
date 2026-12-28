// Start-up, shut-down and the phone's key, pause and resume events.

#include "bioshock.h"

void App::Close() {
  Shell *shell;
  Shell *close_shell;

  shell = GetApp()->shell;
  GetApp()->shell->unknown_0->callback_3(shell, 0, 0);
  close_shell = GetApp()->shell;
  GetApp()->shell->unknown_0->callback_2(close_shell, 0);
  is_closing = 1;
}

void App_FreeData(App *app_data) {
  if (app_data->game != NULL) {
    delete app_data->game;
    app_data->game = NULL;
  }
  if (app_data->engine != NULL) {
    delete app_data->engine;
    app_data->engine = NULL;
  }
}

int App_HandleEvent(App *app_data, int event, int key, int key_param) {
  int param;
  GameEngine *engine;
  InputManager *input;
  InputManager *release_input;

  param = (unsigned int)(key_param * 0x10000) >> 16;
  engine = app_data->engine;
  switch (event) {
  case 1280:
  case 1282:
    app_data->game->Quit();
    break;
  case 256:
  case 260:
    if (engine != NULL) {
      input = engine->input;
      input->KeyReleased(key, param, param);
    }
    break;
  case 258:
    if (engine != NULL) {
      release_input = engine->input;
      release_input->Method7(key, param, param);
    }
    break;
  case 2:
    app_data->game->Interrupt(key, engine, param);
    ((Function)AT(int, ((Block106 *)app_data->shell)->unknown_0, 48))(app_data->shell, (int)App_Tick, app_data);
    break;
  case 3:
    ((Block106 *)app_data->shell)->unknown_0->callback(app_data->shell, app_data->frame_time, (int)App_Tick, app_data);
    app_data->game->ClearInput();
  case 0:
  case 1:
  case 1029:
    break;
  default:
    return 0;
  }
  return 1;
}

int App::InitData() {
  engine = NULL;
  ((Block106 *)shell)->unknown_0->callback(shell, frame_time, (int)App_StartGame, this);
  unknown_34 = 0;
  ((Function)AT(int, ((Block106 *)shell)->unknown_0, 8))(shell, 0x1001002, &unknown_30);
  unknown_34 = unknown_30->unknown_0->callback(unknown_30);
  is_closing = 0;
  return 1;
}

int App_StartGame(App *app_data) {
  GameEngine *engine;
  Game *game;

  app_data->frame_time = 2;
  engine = new GameEngine();
  app_data->engine = engine;
  engine->Initialise((IShell *)app_data->shell, app_data->display);
  game = new Game(app_data->engine);
  app_data->game = game;
  game->Initialise();
  ((IShell *)app_data->shell)->unknown_0->callback_2(app_data->shell, app_data->frame_time, (int)App_Tick, app_data);
  return app_data->display->unknown_0->callback(app_data->display, 1);
}

int App_Tick(App *app_data) {
  if (app_data->is_closing == 0) {
    app_data->game->Tick();
    app_data->engine->input->Method9();
    ((Block105 *)app_data->display)->unknown_0->callback(app_data->display, 1);
    ((Block106 *)app_data->shell)->unknown_0->callback(app_data->shell, app_data->frame_time, (int)App_Tick, app_data);
    return ((Block105 *)app_data->display)->unknown_0->callback_2(app_data->display, 1);
  }
  return app_data->is_closing;
}

int AEEClsCreateInstance(int class_id, int shell, int module, AppletOut *applet_out) {
  applet_out->app_data = NULL;
  if (class_id == 0x1090059 &&
      AEEApplet_New(60, class_id, shell, module, (int)applet_out, (int)App_HandleEvent, (int)App_FreeData) == 1 &&
      applet_out->app_data->InitData() != 0) {
    return 0;
  }
  return 1;
}

int BaseEngine::Method2() { return 1; }

int PivotAnimation::Accept() { return 1; }

void Weapon::Method9() {}

BrewHelpers *Weapon::ApplyUpgrade(int) {}

HandleHolder::HandleHolder(int handle) { *(int *)this = handle; }

int Interface_Release(ImageSource *object) { return ((Function)AT(int, object->chars, 4))(object); }

void Timer::RefreshCachedValue() {
  Timer *self;

  self = this;
  AT(int, this, 8) = self->Method4();
}

int Overlay_Restart(Overlay *overlay) {
  overlay->unknown_4->unknown_0->callback(overlay->unknown_4);
  overlay->unknown_1c->unknown_4 = 1;
  return 1;
}

int Stream_Peek(ImageSource *stream, int wanted_size, int size_out, int status_out) {
  return ((Function)AT(int, stream->chars, 20))(stream, wanted_size, size_out, status_out);
}
