// The state machines that enemies and machines run on.

#include "bioshock.h"

void StateMachine_AddTransition(NextState *state, int event, NextState *next_state) {
  *(int *)((int)state + state->unknown_b4 * 8 + 20) = event;
  *(int *)((int)state + state->unknown_b4 * 8 + 24) = (int)next_state;
  state->unknown_b4++;
}

// Leaves the current state and enters the new one.
LittleSister *StateMachine_ChangeState(StateMachine *machine, int state_id) {
  LittleSister *id;
  LittleSister *new_state;
  LittleSister *result;
  LittleSister *old_state;
  int exit_function;
  LittleSister *owner;

  id = (LittleSister *)(state_id & 255);
  new_state = machine->states[(int)id];
  if (new_state != NULL) {
    result = machine->owner;
    if (result != NULL) {
      old_state = machine->current_state;
      machine->previous_state = old_state;
      if (old_state != NULL) {
        exit_function = old_state->exit;
        if (exit_function != 0) {
          result = (LittleSister *)((Function)exit_function)(result);
        }
      }
      machine->current_state = new_state;
      if (new_state->name != NULL) {
        owner = machine->owner;
        return (LittleSister *)new_state->name(owner);
      }
    }
    return result;
  }
  return id;
}

Player *StateMachine_ChangeStateById(Player *machine, int state_id) {
  Player *id;
  Player *state;
  Player *result;
  Player *old_state;
  StateTable **exit_handler;
  Player *owner;

  id = (Player *)(state_id & 255);
  state = (Player *)*(int *)(machine->exit + (int)id * 4);
  if (state != NULL) {
    result = machine->type;
    if (result != NULL) {
      old_state = (Player *)machine->name;
      machine->update = (Function)old_state;
      if (old_state != NULL) {
        exit_handler = (StateTable **)old_state->exit;
        if (exit_handler != NULL) {
          result = (Player *)((Function)exit_handler)(result);
        }
      }
      machine->name = (Function)state;
      if (state->name != NULL) {
        owner = machine->type;
        return (Player *)state->name(owner);
      }
    }
    return result;
  }
  return id;
}

LeadheadSplicer *StateMachine_HandleEvent(LeadheadStateMachine *machine, int event) {
  LeadheadSplicer *result;
  LeadheadState *next_state;
  LeadheadSplicer *owner;
  LeadheadState *previous_state;
  int exit_handler;
  LeadheadSplicer *enter_owner;

  result = (LeadheadSplicer *)(event & 255);
  next_state = (LeadheadState *)*(int *)(machine->slots + (int)result * 4);
  if (next_state != NULL) {
    owner = machine->leadhead_splicer;
    if (owner != NULL) {
      previous_state = machine->current_state;
      machine->leadhead_state = previous_state;
      if (previous_state != NULL) {
        exit_handler = previous_state->exit_handler;
        if (exit_handler != 0) {
          owner = (LeadheadSplicer *)((Function)exit_handler)(owner);
        }
      }
      machine->current_state = next_state;
      if (next_state->callback != NULL) {
        enter_owner = machine->leadhead_splicer;
        return (LeadheadSplicer *)next_state->callback(enter_owner);
      }
    }
    return owner;
  }
  return result;
}

Player *StateMachine_RequestState(Player *machine, int state_id, int force) {
  Player *result;
  Player *state;
  Player *owner;
  Player *old_state;
  StateTable **exit_handler;
  Player *new_owner;

  result = (Player *)(state_id & 255);
  state = (Player *)*(int *)(machine->exit + (int)result * 4);
  if (force == 0) {
    result = (Player *)machine->name;
    if (result == state) {
      return result;
    }
  }
  if (state != NULL) {
    owner = machine->type;
    if (owner != NULL) {
      old_state = (Player *)machine->name;
      machine->update = (Function)old_state;
      if (old_state != NULL) {
        exit_handler = (StateTable **)old_state->exit;
        if (exit_handler != NULL) {
          owner = (Player *)((Function)exit_handler)(owner);
        }
      }
      machine->name = (Function)state;
      if (state->name != NULL) {
        new_owner = machine->type;
        return (Player *)state->name(new_owner);
      }
    }
    return owner;
  }
  return result;
}

int StateMachine_RunTransitions(LeadheadStateMachine *machine, int unused) {
  LeadheadState *state;
  int i;
  LeadheadState *current_state;
  LeadheadState *next_state;
  LeadheadSplicer *owner;
  int exit_handler;
  LeadheadSplicer *enter_owner;

  if (machine->leadhead_splicer != NULL) {
    state = machine->current_state;
    if (state != NULL) {
      if (state->callback_2 != NULL) {
        state->callback_2(machine->leadhead_splicer);
        if (machine->current_state == NULL) {
          return 0;
        }
      }
      for (i = 0; machine->current_state->unknown_b4 > i; i = (i + 1) & 255) {
        if (((Function) * (int *)((int)machine->current_state + i * 8 + 20))(machine->leadhead_splicer) != 0) {
          current_state = machine->current_state;
          next_state = (LeadheadState *)*(int *)((int)current_state + i * 8 + 24);
          if (next_state != NULL) {
            owner = machine->leadhead_splicer;
            if (owner != NULL) {
              machine->leadhead_state = current_state;
              if (current_state != NULL) {
                exit_handler = current_state->exit_handler;
                if (exit_handler != 0) {
                  ((Function)exit_handler)(owner);
                }
              }
              machine->current_state = next_state;
              if (next_state->callback != NULL) {
                enter_owner = machine->leadhead_splicer;
                next_state->callback(enter_owner);
              }
            }
          }
          return 0;
        }
      }
    }
  }
  return 0;
}

LittleSister *StateMachine_SetState(StateMachine *machine, int state_id, int force) {
  LittleSister *id;
  LittleSister *new_state;
  LittleSister *result;
  LittleSister *old_state;
  int exit_function;
  LittleSister *owner;

  id = (LittleSister *)(state_id & 255);
  new_state = machine->states[(int)id];
  if (force == 0) {
    id = machine->current_state;
    if (id == new_state) {
      return id;
    }
  }
  if (new_state != NULL) {
    result = machine->owner;
    if (result != NULL) {
      old_state = machine->current_state;
      machine->previous_state = old_state;
      if (old_state != NULL) {
        exit_function = old_state->exit;
        if (exit_function != 0) {
          result = (LittleSister *)((Function)exit_function)(result);
        }
      }
      machine->current_state = new_state;
      if (new_state->name != NULL) {
        owner = machine->owner;
        return (LittleSister *)new_state->name(owner);
      }
    }
    return result;
  }
  return id;
}

Player *StateMachine_SwitchToState(Player *machine, Player *state) {
  Player *result;
  Player *old_state;
  StateTable **exit_handler;
  Player *owner;

  if (state != NULL) {
    result = machine->type;
    if (result != NULL) {
      old_state = (Player *)machine->name;
      machine->update = (Function)old_state;
      if (old_state != NULL) {
        exit_handler = (StateTable **)old_state->exit;
        if (exit_handler != NULL) {
          result = (Player *)((Function)exit_handler)(result);
        }
      }
      machine->name = (Function)state;
      if (state->name != NULL) {
        owner = machine->type;
        return (Player *)state->name(owner);
      }
    }
    return result;
  }
  return machine;
}

// Runs the current state and moves on when one of its exit tests passes.
int StateMachine_Update(StateMachine *machine, Engine *engine) {
  LittleSister *state;
  int i;
  LittleSister *old_state;
  LittleSister *new_state;
  LittleSister *owner;
  int exit_function;
  LittleSister *entering_owner;

  if (machine->owner != NULL) {
    state = machine->current_state;
    if (state != NULL) {
      if (state->update != NULL) {
        state->update(machine->owner);
        if (machine->current_state == NULL) {
          return 0;
        }
      }
      for (i = 0; machine->current_state->transition_count > i; i = (i + 1) & 255) {
        if (((Function) * (int *)((int)machine->current_state + i * 8 + 20))(machine->owner) != 0) {
          old_state = machine->current_state;
          new_state = (LittleSister *)*(int *)((int)old_state + i * 8 + 24);
          if (new_state != NULL) {
            owner = machine->owner;
            if (owner != NULL) {
              machine->previous_state = old_state;
              if (old_state != NULL) {
                exit_function = old_state->exit;
                if (exit_function != 0) {
                  ((Function)exit_function)(owner);
                }
              }
              machine->current_state = new_state;
              if (new_state->name != NULL) {
                entering_owner = machine->owner;
                new_state->name(entering_owner);
              }
            }
          }
          return 0;
        }
      }
    }
  }
  return 0;
}

BigDaddy *BigDaddyStateMachine_ChangeState(AnimatedModel *machine, int state_id, int force) {
  BigDaddy *result;
  BigDaddy *new_state;
  BigDaddy *owner;
  BigDaddy *old_state;
  int exit_function;
  BigDaddy *new_owner;

  result = (BigDaddy *)(state_id & 255);
  new_state = (BigDaddy *)*(int *)(machine->states + (int)result * 4);
  if (force == 0) {
    result = machine->current_state;
    if (result == new_state) {
      return result;
    }
  }
  if (new_state != NULL) {
    owner = machine->owner;
    if (owner != NULL) {
      old_state = machine->current_state;
      machine->previous_state = old_state;
      if (old_state != NULL) {
        exit_function = old_state->exit;
        if (exit_function != 0) {
          owner = (BigDaddy *)((Function)exit_function)(owner);
        }
      }
      machine->current_state = new_state;
      if (AT(int, new_state, 8) != 0) {
        new_owner = machine->owner;
        return (BigDaddy *)((Function)AT(int, new_state, 8))(new_owner);
      }
    }
    return owner;
  }
  return result;
}

BigDaddy *BigDaddyStateMachine_ForceState(AnimatedModel *machine, int state_id) {
  BigDaddy *result;
  BigDaddy *new_state;
  BigDaddy *owner;
  BigDaddy *old_state;
  int exit_function;
  BigDaddy *new_owner;

  result = (BigDaddy *)(state_id & 255);
  new_state = (BigDaddy *)*(int *)(machine->states + (int)result * 4);
  if (new_state != NULL) {
    owner = machine->owner;
    if (owner != NULL) {
      old_state = machine->current_state;
      machine->previous_state = old_state;
      if (old_state != NULL) {
        exit_function = old_state->exit;
        if (exit_function != 0) {
          owner = (BigDaddy *)((Function)exit_function)(owner);
        }
      }
      machine->current_state = new_state;
      if (AT(int, new_state, 8) != 0) {
        new_owner = machine->owner;
        return (BigDaddy *)((Function)AT(int, new_state, 8))(new_owner);
      }
    }
    return owner;
  }
  return result;
}

int BigDaddyStateMachine_Update(AnimatedModel *machine, Engine *engine) {
  BigDaddy *state;
  int i;
  BigDaddy *old_state;
  BigDaddy *next_state;
  BigDaddy *owner;
  int exit_function;
  BigDaddy *new_owner;

  if (machine->owner != NULL) {
    state = machine->current_state;
    if (state != NULL) {
      if (state->update != NULL) {
        state->update(machine->owner);
        if (machine->current_state == NULL) {
          return 0;
        }
      }
      for (i = 0; machine->current_state->transition_count > i; i = (i + 1) & 255) {
        if (((Function) * (int *)((int)machine->current_state + i * 8 + 20))(machine->owner) != 0) {
          old_state = machine->current_state;
          next_state = (BigDaddy *)*(int *)((int)old_state + i * 8 + 24);
          if (next_state != NULL) {
            owner = machine->owner;
            if (owner != NULL) {
              machine->previous_state = old_state;
              if (old_state != NULL) {
                exit_function = old_state->exit;
                if (exit_function != 0) {
                  ((Function)exit_function)(owner);
                }
              }
              machine->current_state = next_state;
              if (AT(int, next_state, 8) != 0) {
                new_owner = machine->owner;
                ((Function)AT(int, next_state, 8))(new_owner);
              }
            }
          }
          return 0;
        }
      }
    }
  }
  return 0;
}

BigDaddy *SplicerStateMachine_ChangeState(AnimatedModel *machine, int state_id, int force) {
  BigDaddy *result;
  BigDaddy *new_state;
  BigDaddy *owner;
  BigDaddy *old_state;
  int exit_function;
  BigDaddy *new_owner;

  result = (BigDaddy *)(state_id & 255);
  new_state = (BigDaddy *)*(int *)(machine->states + (int)result * 4);
  if (force == 0) {
    result = machine->current_state;
    if (result == new_state) {
      return result;
    }
  }
  if (new_state != NULL) {
    owner = machine->owner;
    if (owner != NULL) {
      old_state = machine->current_state;
      machine->previous_state = old_state;
      if (old_state != NULL) {
        exit_function = old_state->exit;
        if (exit_function != 0) {
          owner = (BigDaddy *)((Function)exit_function)(owner);
        }
      }
      machine->current_state = new_state;
      if (AT(int, new_state, 8) != 0) {
        new_owner = machine->owner;
        return (BigDaddy *)((Function)AT(int, new_state, 8))(new_owner);
      }
    }
    return owner;
  }
  return result;
}

BigDaddy *SplicerStateMachine_ForceState(AnimatedModel *machine, int state_id) {
  BigDaddy *result;
  BigDaddy *new_state;
  BigDaddy *owner;
  BigDaddy *old_state;
  int exit_function;
  BigDaddy *new_owner;

  result = (BigDaddy *)(state_id & 255);
  new_state = (BigDaddy *)*(int *)(machine->states + (int)result * 4);
  if (new_state != NULL) {
    owner = machine->owner;
    if (owner != NULL) {
      old_state = machine->current_state;
      machine->previous_state = old_state;
      if (old_state != NULL) {
        exit_function = old_state->exit;
        if (exit_function != 0) {
          owner = (BigDaddy *)((Function)exit_function)(owner);
        }
      }
      machine->current_state = new_state;
      if (AT(int, new_state, 8) != 0) {
        new_owner = machine->owner;
        return (BigDaddy *)((Function)AT(int, new_state, 8))(new_owner);
      }
    }
    return owner;
  }
  return result;
}

// Runs the current mood and switches to another when its condition is met.
int SplicerStateMachine_Update(AnimatedModel *machine, Engine *engine) {
  BigDaddy *state;
  int i;
  BigDaddy *old_state;
  BigDaddy *next_state;
  BigDaddy *owner;
  int exit_function;
  BigDaddy *new_owner;

  if (machine->owner != NULL) {
    state = machine->current_state;
    if (state != NULL) {
      if (state->update != NULL) {
        state->update(machine->owner);
        if (machine->current_state == NULL) {
          return 0;
        }
      }
      for (i = 0; machine->current_state->transition_count > i; i = (i + 1) & 255) {
        if (((Function) * (int *)((int)machine->current_state + i * 8 + 20))(machine->owner) != 0) {
          old_state = machine->current_state;
          next_state = (BigDaddy *)*(int *)((int)old_state + i * 8 + 24);
          if (next_state != NULL) {
            owner = machine->owner;
            if (owner != NULL) {
              machine->previous_state = old_state;
              if (old_state != NULL) {
                exit_function = old_state->exit;
                if (exit_function != 0) {
                  ((Function)exit_function)(owner);
                }
              }
              machine->current_state = next_state;
              if (AT(int, next_state, 8) != 0) {
                new_owner = machine->owner;
                ((Function)AT(int, next_state, 8))(new_owner);
              }
            }
          }
          return 0;
        }
      }
    }
  }
  return 0;
}

SecurityCamera *CameraStateMachine_ForceState(CameraStateMachine *machine, int state_id) {
  SecurityCamera *result;
  CameraState *new_state;
  SecurityCamera *owner;
  CameraState *old_state;
  int exit_function;
  SecurityCamera *new_owner;

  result = (SecurityCamera *)(state_id & 255);
  new_state = (CameraState *)*(int *)(machine->states + (int)result * 4);
  if (new_state != NULL) {
    owner = machine->owner;
    if (owner != NULL) {
      old_state = machine->current_state;
      machine->previous_state = old_state;
      if (old_state != NULL) {
        exit_function = old_state->exit;
        if (exit_function != 0) {
          owner = (SecurityCamera *)((Function)exit_function)(owner);
        }
      }
      machine->current_state = new_state;
      if (new_state->enter != NULL) {
        new_owner = machine->owner;
        return (SecurityCamera *)new_state->enter(new_owner);
      }
    }
    return owner;
  }
  return result;
}

int CameraStateMachine_Update(CameraStateMachine *machine, Engine *engine) {
  CameraState *state;
  int i;
  CameraState *old_state;
  CameraState *next_state;
  SecurityCamera *owner;
  int exit_function;
  SecurityCamera *new_owner;

  if (machine->owner != NULL) {
    state = machine->current_state;
    if (state != NULL) {
      if (state->update != NULL) {
        state->update(machine->owner);
        if (machine->current_state == NULL) {
          return 0;
        }
      }
      for (i = 0; machine->current_state->transition_count > i; i = (i + 1) & 255) {
        if (((Function) * (int *)((int)machine->current_state + i * 8 + 20))(machine->owner) != 0) {
          old_state = machine->current_state;
          next_state = (CameraState *)*(int *)((int)old_state + i * 8 + 24);
          if (next_state != NULL) {
            owner = machine->owner;
            if (owner != NULL) {
              machine->previous_state = old_state;
              if (old_state != NULL) {
                exit_function = old_state->exit;
                if (exit_function != 0) {
                  ((Function)exit_function)(owner);
                }
              }
              machine->current_state = next_state;
              if (next_state->enter != NULL) {
                new_owner = machine->owner;
                next_state->enter(new_owner);
              }
            }
          }
          return 0;
        }
      }
    }
  }
  return 0;
}

NitroSplicer *NitroStateMachine_ForceState(NitroStateMachine *machine, int state_id) {
  NitroSplicer *result;
  NitroState *new_state;
  NitroSplicer *owner;
  NitroState *old_state;
  int exit_function;
  NitroSplicer *new_owner;

  result = (NitroSplicer *)(state_id & 255);
  new_state = machine->states[(int)result];
  if (new_state != NULL) {
    owner = machine->owner;
    if (owner != NULL) {
      old_state = machine->current_state;
      machine->previous_state = old_state;
      if (old_state != NULL) {
        exit_function = old_state->exit;
        if (exit_function != 0) {
          owner = (NitroSplicer *)((Function)exit_function)(owner);
        }
      }
      machine->current_state = new_state;
      if (new_state->enter != NULL) {
        new_owner = machine->owner;
        return (NitroSplicer *)new_state->enter(new_owner);
      }
    }
    return owner;
  }
  return result;
}

int NitroStateMachine_Update(NitroStateMachine *machine, Engine *engine) {
  NitroState *state;
  int i;
  NitroState *old_state;
  NitroState *next_state;
  NitroSplicer *owner;
  int exit_function;
  NitroSplicer *new_owner;

  if (machine->owner != NULL) {
    state = machine->current_state;
    if (state != NULL) {
      if (state->update != NULL) {
        state->update(machine->owner);
        if (machine->current_state == NULL) {
          return 0;
        }
      }
      for (i = 0; machine->current_state->transition_count > i; i = (i + 1) & 255) {
        if (((Function) * (int *)((int)machine->current_state + i * 8 + 20))(machine->owner) != 0) {
          old_state = machine->current_state;
          next_state = (NitroState *)*(int *)((int)old_state + i * 8 + 24);
          if (next_state != NULL) {
            owner = machine->owner;
            if (owner != NULL) {
              machine->previous_state = old_state;
              if (old_state != NULL) {
                exit_function = old_state->exit;
                if (exit_function != 0) {
                  ((Function)exit_function)(owner);
                }
              }
              machine->current_state = next_state;
              if (next_state->enter != NULL) {
                new_owner = machine->owner;
                next_state->enter(new_owner);
              }
            }
          }
          return 0;
        }
      }
    }
  }
  return 0;
}

SecurityBot *SecurityBotStateMachine_SetState(SecurityBotStateMachine *machine, int state_id) {
  SecurityBot *result;
  SecurityBotState *new_state;
  SecurityBot *owner;
  SecurityBotState *old_state;
  int exit_function;
  SecurityBot *new_owner;

  result = (SecurityBot *)(state_id & 255);
  new_state = (SecurityBotState *)*(int *)(machine->states + (int)result * 4);
  if (new_state != NULL) {
    owner = machine->bot;
    if (owner != NULL) {
      old_state = machine->current_state;
      machine->previous_state = old_state;
      if (old_state != NULL) {
        exit_function = old_state->exit;
        if (exit_function != 0) {
          owner = (SecurityBot *)((Function)exit_function)(owner);
        }
      }
      machine->current_state = new_state;
      if (new_state->enter != NULL) {
        new_owner = machine->bot;
        return (SecurityBot *)new_state->enter(new_owner);
      }
    }
    return owner;
  }
  return result;
}

int SecurityBotStateMachine_Update(SecurityBotStateMachine *machine, Engine *engine) {
  SecurityBotState *state;
  int i;
  SecurityBotState *from_state;
  SecurityBotState *next_state;
  SecurityBot *bot;
  int exit_function;
  SecurityBot *new_bot;

  if (machine->bot != NULL) {
    state = machine->current_state;
    if (state != NULL) {
      if (state->update != NULL) {
        state->update(machine->bot);
        if (machine->current_state == NULL) {
          return 0;
        }
      }
      for (i = 0; machine->current_state->transition_count > i; i = (i + 1) & 255) {
        if (((Function) * (int *)((int)machine->current_state + i * 8 + 20))(machine->bot) != 0) {
          from_state = machine->current_state;
          next_state = (SecurityBotState *)*(int *)((int)from_state + i * 8 + 24);
          if (next_state != NULL) {
            bot = machine->bot;
            if (bot != NULL) {
              machine->previous_state = from_state;
              if (from_state != NULL) {
                exit_function = from_state->exit;
                if (exit_function != 0) {
                  ((Function)exit_function)(bot);
                }
              }
              machine->current_state = next_state;
              if (next_state->enter != NULL) {
                new_bot = machine->bot;
                next_state->enter(new_bot);
              }
            }
          }
          return 0;
        }
      }
    }
  }
  return 0;
}

Steinman *SteinmanStateMachine_ForceState(SteinmanStateMachine *machine, int state_id) {
  Steinman *result;
  SteinmanState *new_state;
  Steinman *owner;
  SteinmanState *old_state;
  int exit_function;
  Steinman *new_owner;

  result = (Steinman *)(state_id & 255);
  new_state = (SteinmanState *)*(int *)(machine->states + (int)result * 4);
  if (new_state != NULL) {
    owner = machine->owner;
    if (owner != NULL) {
      old_state = machine->current_state;
      machine->previous_state = old_state;
      if (old_state != NULL) {
        exit_function = old_state->exit;
        if (exit_function != 0) {
          owner = (Steinman *)((Function)exit_function)(owner);
        }
      }
      machine->current_state = new_state;
      if (new_state->enter != NULL) {
        new_owner = machine->owner;
        return (Steinman *)new_state->enter(new_owner);
      }
    }
    return owner;
  }
  return result;
}

int SteinmanStateMachine_Update(SteinmanStateMachine *machine, int engine) {
  SteinmanState *state;
  int i;
  SteinmanState *old_state;
  SteinmanState *next_state;
  Steinman *owner;
  int exit_function;
  Steinman *new_owner;

  if (machine->owner != NULL) {
    state = machine->current_state;
    if (state != NULL) {
      if (state->update != NULL) {
        state->update(machine->owner);
        if (machine->current_state == NULL) {
          return 0;
        }
      }
      for (i = 0; machine->current_state->transition_count > i; i = (i + 1) & 255) {
        if (((Function) * (int *)((int)machine->current_state + i * 8 + 20))(machine->owner) != 0) {
          old_state = machine->current_state;
          next_state = (SteinmanState *)*(int *)((int)old_state + i * 8 + 24);
          if (next_state != NULL) {
            owner = machine->owner;
            if (owner != NULL) {
              machine->previous_state = old_state;
              if (old_state != NULL) {
                exit_function = old_state->exit;
                if (exit_function != 0) {
                  ((Function)exit_function)(owner);
                }
              }
              machine->current_state = next_state;
              if (next_state->enter != NULL) {
                new_owner = machine->owner;
                next_state->enter(new_owner);
              }
            }
          }
          return 0;
        }
      }
    }
  }
  return 0;
}

Turret *TurretStateMachine_SetState(TurretStateMachine *machine, int state_id) {
  Turret *result;
  TurretState *new_state;
  Turret *owner;
  TurretState *old_state;
  int exit_function;
  Turret *new_owner;

  result = (Turret *)(state_id & 255);
  new_state = (TurretState *)*(int *)(machine->states + (int)result * 4);
  if (new_state != NULL) {
    owner = machine->turret;
    if (owner != NULL) {
      old_state = machine->current_state;
      machine->previous_state = old_state;
      if (old_state != NULL) {
        exit_function = old_state->exit;
        if (exit_function != 0) {
          owner = (Turret *)((Function)exit_function)(owner);
        }
      }
      machine->current_state = new_state;
      if (new_state->enter != NULL) {
        new_owner = machine->turret;
        return (Turret *)new_state->enter(new_owner);
      }
    }
    return owner;
  }
  return result;
}

int TurretStateMachine_Update(TurretStateMachine *machine, Engine *engine) {
  TurretState *state;
  int i;
  TurretState *from_state;
  TurretState *next_state;
  Turret *turret;
  int exit_function;
  Turret *new_turret;

  if (machine->turret != NULL) {
    state = machine->current_state;
    if (state != NULL) {
      if (state->update != NULL) {
        state->update(machine->turret);
        if (machine->current_state == NULL) {
          return 0;
        }
      }
      for (i = 0; machine->current_state->transition_count > i; i = (i + 1) & 255) {
        if (((Function) * (int *)((int)machine->current_state + i * 8 + 20))(machine->turret) != 0) {
          from_state = machine->current_state;
          next_state = (TurretState *)*(int *)((int)from_state + i * 8 + 24);
          if (next_state != NULL) {
            turret = machine->turret;
            if (turret != NULL) {
              machine->previous_state = from_state;
              if (from_state != NULL) {
                exit_function = from_state->exit;
                if (exit_function != 0) {
                  ((Function)exit_function)(turret);
                }
              }
              machine->current_state = next_state;
              if (next_state->enter != NULL) {
                new_turret = machine->turret;
                next_state->enter(new_turret);
              }
            }
          }
          return 0;
        }
      }
    }
  }
  return 0;
}

void PlayerState_AddTransition(AttackState *state, int condition, AttackState *target) {
  *(int *)((int)state + state->unknown_b4 * 8 + 20) = condition;
  *(int *)((int)state + state->unknown_b4 * 8 + 24) = (int)target;
  state->unknown_b4++;
}

void SecurityBotState_AddTransition(SecurityBotState *state, int condition, SecurityBotState *next_state) {
  *(int *)((int)state + state->transition_count * 8 + 20) = condition;
  *(int *)((int)state + state->transition_count * 8 + 24) = (int)next_state;
  state->transition_count++;
}

void SplicerState_AddTransition(StateOne *state, int condition, Vent *target) {
  *(int *)((int)state + state->unknown_b4 * 8 + 20) = condition;
  *(int *)((int)state + state->unknown_b4 * 8 + 24) = (int)target;
  state->unknown_b4++;
}

void State_AddTransition(StateMachine *state, int condition, StateMachine *target) {
  *(int *)((int)state + state->unknown_b4 * 8 + 20) = condition;
  *(int *)((int)state + state->unknown_b4 * 8 + 24) = (int)target;
  state->unknown_b4++;
}

void TurretState_AddTransition(TurretState *state, int condition, TurretState *next_state) {
  *(int *)((int)state + state->transition_count * 8 + 20) = condition;
  *(int *)((int)state + state->transition_count * 8 + 24) = (int)next_state;
  state->transition_count++;
}
