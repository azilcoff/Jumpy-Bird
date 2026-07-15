#include "raylib.h"

int main()
{
  SetConfigFlags(FLAG_WINDOW_RESIZABLE);
  InitWindow(1100, 840, "Jumpy Bird");

  while (!WindowShouldClose()){
    BeginDrawing();
      ClearBackground(Color(115, 241, 255, 255));
    EndDrawing();
  }

  CloseWindow();
  return 0;
}
