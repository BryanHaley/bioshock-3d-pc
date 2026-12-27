// Start-up, shut-down and the phone's key, pause and resume events.

#include "bioshock.h"

void App_Close(App *application) {
  Shell *shell;
  Shell *close_shell;

  shell = GetApp()->shell;
  GetApp()->shell->unknown_0->callback_3(shell, 0, 0);
  close_shell = GetApp()->shell;
  GetApp()->shell->unknown_0->callback_2(close_shell, 0);
  application->is_closing = 1;
}

void App_FreeData(AppData *app_data) {
  if (app_data->game != NULL) {
    VCALL(app_data->game, OBJECT_DESTROY)(app_data->game, 1);
    app_data->game = NULL;
  }
  if (app_data->engine != NULL) {
    VCALL(app_data->engine, ENTITY_DESTROY)(app_data->engine, 1);
    app_data->engine = NULL;
  }
}

int App_HandleEvent(AppData *app_data, int event, int key, int key_param) {
  int param;
  Engine *engine;
  Input *input;
  PressMethods *press_methods;
  int press_offset;
  Input *release_input;
  PressMethods *release_methods;
  int release_offset;

  param = (unsigned int)(key_param * 0x10000) >> 16;
  engine = (Engine *)app_data->engine;
  switch (event) {
  case 1280:
  case 1282:
    Game_Quit(app_data->game);
    break;
  case 256:
  case 260:
    if (engine != NULL) {
      input = (Input *)engine->input;
      press_methods = (PressMethods *)input->press_methods;
      press_offset = press_methods->press_offset;
      ((Function)(press_offset + (int)press_methods))(input, key, param, param);
    }
    break;
  case 258:
    if (engine != NULL) {
      release_input = (Input *)engine->input;
      release_methods = (PressMethods *)release_input->press_methods;
      release_offset = release_methods->release_offset;
      ((Function)(release_offset + (int)release_methods))(release_input, key, param, param);
    }
    break;
  case 2:
    Game_Interrupt(app_data->game, key, engine, param);
    ((Function)AT(int, app_data->unknown_c->unknown_0, 48))(app_data->unknown_c, App_Tick, app_data);
    break;
  case 3:
    app_data->unknown_c->unknown_0->callback(app_data->unknown_c, app_data->unknown_2c, App_Tick, app_data);
    Game_ClearInput(app_data->game);
  case 0:
  case 1:
  case 1029:
    break;
  default:
    return 0;
  }
  return 1;
}

int App_InitData(AppData *app_data) {
  app_data->engine = NULL;
  app_data->unknown_c->unknown_0->callback(app_data->unknown_c, app_data->unknown_2c, App_StartGame, app_data);
  app_data->unknown_34 = 0;
  ((Function)AT(int, app_data->unknown_c->unknown_0, 8))(app_data->unknown_c, 0x1001002, &app_data->unknown_30);
  app_data->unknown_34 = app_data->unknown_30->unknown_0->callback(app_data->unknown_30);
  app_data->unknown_38 = 0;
  return 1;
}

int App_StartGame(App2 *app_data) {
  Engine *engine;
  Game *game;

  app_data->frame_time = 2;
  engine = (Engine *)operator_new(92);
  if (engine != NULL) {
    Engine_Create(engine);
    engine->methods = (int)BaseEngine_methods;
  }
  app_data->engine = engine;
  Engine_Initialise(engine, app_data->shell, app_data->display);
  game = Game_Create(NULL, app_data->engine);
  app_data->game = game;
  Game_Initialise((Game3 *)game);
  app_data->shell->unknown_0->callback_2(app_data->shell, app_data->frame_time, App_Tick, app_data);
  return app_data->display->unknown_0->callback(app_data->display, 1);
}

int App_Tick(AppData *app_data) {
  if (app_data->unknown_38 == 0) {
    Game_Tick(app_data->game);
    VCALL(app_data->engine->unknown_1c, 36)(app_data->engine->unknown_1c);
    app_data->unknown_14->unknown_0->callback(app_data->unknown_14, 1);
    app_data->unknown_c->unknown_0->callback(app_data->unknown_c, app_data->unknown_2c, App_Tick, app_data);
    return app_data->unknown_14->unknown_0->callback_2(app_data->unknown_14, 1);
  }
  return app_data->unknown_38;
}

int AEEClsCreateInstance(int class_id, int shell, int module, AppletOut *applet_out) {
  applet_out->app_data = NULL;
  if (class_id == 0x1090059 &&
      AEEApplet_New(60, class_id, shell, module, (int)applet_out, (int)App_HandleEvent, (int)App_FreeData) == 1 &&
      App_InitData(applet_out->app_data) != 0) {
    return 0;
  }
  return 1;
}

int AlwaysSucceed(void) { return 1; }

int DefaultEventHandler_Accept(void) { return 1; }

void DoNothing(void) {}

void DoNothing2(void) {}

void HandleHolder_Create(int *holder, int handle) {
  if (holder == NULL) {
    holder = (int *)operator_new(32);
  }
  if (holder != NULL) {
    *holder = handle;
  }
}

int Interface_Release(ImageSource *object) { return ((Function)AT(int, object->chars, 4))(object); }

void Object_RefreshCachedValue(Entity *object) {
  Entity *self;

  self = object;
  AT(int, object, 8) = VCALL(self, ENTITY_UPDATE_FLOOR_HEIGHT)(self);
}

int Overlay_Restart(Overlay *overlay) {
  overlay->unknown_4->unknown_0->callback(overlay->unknown_4);
  overlay->unknown_1c->unknown_4 = 1;
  return 1;
}

int Stream_Peek(ImageSource *stream, int wanted_size, int size_out, int status_out) {
  return ((Function)AT(int, stream->chars, 20))(stream, wanted_size, size_out, status_out);
}
