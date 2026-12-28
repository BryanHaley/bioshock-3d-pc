// Telekinesis: the plasmid that pulls things to the player.

#include "bioshock.h"

Telekinesis::Telekinesis() {
  STRLEN("Telekinesis");
  STRCPY(((char *)((int)this + 36)), "Telekinesis");
}

void Telekinesis::Load() { owner = (PlayerView7 *)GetApp()->game->FindEntityByName("player"); }
