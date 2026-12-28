// Finds the original game's files, and copies them in the first time.
#ifndef ASSETS_H
#define ASSETS_H

#include <string>

bool Assets_AreHere(const std::string &folder);

// Copies the game from a module, or a folder that holds it, into our own folder. The message says how it went.
bool Assets_Import(const std::string &from, const std::string &folder, std::string *message);

#endif
