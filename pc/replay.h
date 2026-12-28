// Plays a recorded game without a window, to compare it with the original.
#ifndef REPLAY_H
#define REPLAY_H

// The script starts with the number of steps. Then comes a line for every key: the step, the key, and 1 or 0 for
// down or up. The width and height are the shape to draw in.
int Replay_Run(const char *assets, const char *saves, const char *script, const char *result, int scale, int width,
               int height);

#endif
