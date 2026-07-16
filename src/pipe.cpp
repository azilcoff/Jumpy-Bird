#include "pipe.h"
#include "raylib.h"

Pipe::Pipe(const Vector2& gap_pos, const float gap_height): gap_pos(gap_pos), gap_height(gap_height)
{
}

void Pipe::Draw() const
{
  DrawRectangle(static_cast<int>(gap_pos.x), 0.0f, WIDTH, gap_pos.y, COLOR);
  DrawRectangle(static_cast<int>(gap_pos.x), static_cast<int>(gap_pos.y + gap_height), WIDTH, GetScreenHeight(), COLOR);
}

void Pipe::Update(const Rectangle& player_hitbox, bool* const game_over)
{
  if ((player_hitbox.y + player_hitbox.height <= 0.0f && (player_hitbox.x + player_hitbox.width >= gap_pos.x && player_hitbox.x <= gap_pos.x + WIDTH)) || (CheckCollisionRecs(player_hitbox, { gap_pos.x, 0.0f, WIDTH, gap_pos.y }) || CheckCollisionRecs(player_hitbox, { gap_pos.x, gap_pos.y + gap_height, WIDTH, static_cast<float>(GetScreenHeight()) })))
  {
    *game_over = true;
  }
}
