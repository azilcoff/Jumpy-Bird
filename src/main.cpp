#include <vector>
#include <string>
#include <cstddef>
#include <cstdint>
#include <cstdio>
#include "raylib.h"
#include "player.h"
#include "pipe.h"

int main()
{
  SetConfigFlags(FLAG_WINDOW_RESIZABLE);
  SetTargetFPS(60);
  InitWindow(1100, 840, "Jumpy Bird");
  Image icon = LoadImage("../resources/icons/icon_48x48.png");
  SetWindowIcon(icon);
  ToggleFullscreen();

  if (!FileExists("../resources/data/high_score.dat")){
    if (!DirectoryExists("../resources/data"))
      MakeDirectory("../resources/data");
    SaveFileText("../resources/data/high_score.dat", "0");
  }

  Font font = GetFontDefault();

  Player player;
  std::vector<Pipe> pipes{};
  int pipe_counter = 0;
  int score_counter = 0;
  int pipe_interval = GetRandomValue(60, 120);
  std::uint32_t score = 0;
  std::uint32_t high_score = 0;
  bool first_game_over = true;
  bool game_over = false;

  while (!WindowShouldClose()){
    if (IsKeyPressed(KEY_F11)){
      ToggleFullscreen();
    }
    const Vector2 window_dimensions = { static_cast<float>(GetScreenWidth()), static_cast<float>(GetScreenHeight()) };
    if (game_over){
      if (first_game_over){
        const char* high_score_file_path = "../resources/data/high_score.dat";
        char* file_text = LoadFileText(high_score_file_path);
        high_score = static_cast<std::uint32_t>(std::stoul(file_text));
        if (score > high_score){
          high_score = score;
          char text[11];
          std::sprintf(text, "%u", score);
          text[10] = '\0';
          SaveFileText(high_score_file_path, text);
        }
        UnloadFileText(file_text);
        first_game_over = false;
      }
      if (IsKeyPressed(KEY_SPACE)){
        game_over = false;
        score = 0;
        pipes.clear();
        player.Reset();
        first_game_over = true;
      }
    }
    else{
      player.Update();
      const Rectangle player_hitbox = player.GetHitbox();
      ++pipe_counter;
      if (pipe_counter >= pipe_interval){
        pipes.push_back(Pipe({ player.GetPosition().x + window_dimensions.x + Pipe::WIDTH + 40.0f, window_dimensions.y / 2.0f + (static_cast<float>(GetRandomValue(90, 180)) * (GetRandomValue(0, 1) == 1 ? -1 : 1))}, static_cast<float>(GetRandomValue(150, 190))));
        pipe_interval = GetRandomValue(60, 120);
        pipe_counter = 0;
      }
      ++score_counter;
      if (score_counter >= 60){
        score += 50;
        score_counter = 0;
      }
      if (player_hitbox.y >= window_dimensions.y){
        game_over = true;
      }
      for (std::size_t i = 0; i < pipes.size(); i++){
        auto pipe = pipes.at(i);
        if (pipe.gap_pos.x + Pipe::WIDTH <= player_hitbox.x - window_dimensions.x / 2.0f){
          pipes.erase(pipes.begin() + i);
          --i;
        }
        else pipe.Update(player_hitbox, &game_over);
      }
    }

    BeginDrawing();
      ClearBackground(Color(115, 241, 255, 255));
      player.Draw();
      for (const auto& pipe : pipes){
        pipe.Draw();
      }
      EndMode2D();

      char score_text[32];
      std::sprintf(score_text, "Score: %u", score);
      DrawText(score_text, 0, 0, 64, WHITE);

      if (game_over){
        char game_over_text[128];
        std::sprintf(
        game_over_text,
        "     Game Over, High score: %u\n"
        "Press Esc to exit or Space to retry",
        high_score
        );
        ;
        const Vector2 game_over_text_dimensions = MeasureTextEx(font, game_over_text, 76, 5);
        DrawText(game_over_text, window_dimensions.x / 2.0f - game_over_text_dimensions.x / 2.0f, window_dimensions.y / 2.0f - game_over_text_dimensions.y / 2.0f, 76, { 255, 0, 0, 255 });
      }
    EndDrawing();
  }

  UnloadImage(icon);
  UnloadFont(font);
  CloseWindow();
  return 0;
}
