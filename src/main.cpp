#include <vector>
#include "raylib.h"
#include "player.h"
#include "pipe.h"

int main()
{
  SetConfigFlags(FLAG_WINDOW_RESIZABLE);
  SetTargetFPS(60);
  InitWindow(1100, 840, "Jumpy Bird");

  Player player;
  std::vector<Pipe> pipes{};
  bool game_over = false;

  while (!game_over && !WindowShouldClose()){
    if (IsKeyPressed(KEY_F11)){
      ToggleFullscreen();
    }
    player.Update(&game_over);
    const Vector2 player_pos = player.GetPos();

    BeginDrawing();
      ClearBackground(Color(115, 241, 255, 255));
      player.Draw();
      EndMode2D();
    EndDrawing();
  }

  CloseWindow();
  return 0;
}
