#include <vector>
#include <cstddef>
#include <iostream>
#include "raylib.h"
#include "player.h"
#include "pipe.h"

int main()
{
  SetConfigFlags(FLAG_WINDOW_RESIZABLE);
  SetTargetFPS(60);
  InitWindow(1100, 840, "Jumpy Bird");
  MaximizeWindow();

  Font font = GetFontDefault();

  Player player;
  std::vector<Pipe> pipes{};
  int pipe_counter = 0;
  int pipe_interval = GetRandomValue(60, 120);
  bool game_over = false;

  while (!WindowShouldClose()){
    if (IsKeyPressed(KEY_F11)){
      ToggleFullscreen();
    }
    if (game_over){
      if (IsKeyPressed(KEY_R)){
        game_over = false;
        pipes.clear();
        player.Reset();
      }
    }
    else{
      player.Update();
      const Rectangle player_pos = player.GetHitbox();
      ++pipe_counter;
      if (pipe_counter >= pipe_interval){
        pipes.push_back(Pipe({ player.GetPosition().x + GetScreenWidth() + Pipe::WIDTH + 40.0f, GetScreenHeight() / 2.0f + (static_cast<float>(GetRandomValue(90, 180)) * (GetRandomValue(0, 1) == 1 ? -1 : 1))}, static_cast<float>(GetRandomValue(150, 190))));
        pipe_interval = GetRandomValue(60, 120);
        pipe_counter = 0;
      }
      for (std::size_t i = 0; i < pipes.size(); i++){
        auto pipe = pipes.at(i);
        if (pipe.gap_pos.x + Pipe::WIDTH <= player_pos.x - GetScreenWidth() / 2.0f){
          pipes.erase(pipes.begin() + i);
          --i;
          std::cout << "Removed" << '\n';
        }
        else pipe.Update(player_pos, &game_over);
      }
    }

    BeginDrawing();
      ClearBackground(Color(115, 241, 255, 255));
      player.Draw();
      for (const auto& pipe : pipes){
        pipe.Draw();
      }
      EndMode2D();
      if (game_over){
        const char* text =
        "          Game Over\n"
        "Press Esc to exit or R to retry";
        const Vector2 text_dimensions = MeasureTextEx(font, text, 82, 5);
        DrawText(text, GetScreenWidth() / 2.0f - text_dimensions.x / 2.0f, GetScreenHeight() / 2.0f - text_dimensions.y / 2.0f, 82, { 255, 0, 0, 255 });
      }
    EndDrawing();
  }

  UnloadFont(font);
  CloseWindow();
  return 0;
}
