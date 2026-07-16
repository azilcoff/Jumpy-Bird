#pragma once

#include "raylib.h"

class Pipe
{
public:
  Vector2 gap_pos;
  float gap_height;
  Pipe(const Vector2& gap_pos, const float gap_height);
  void Draw() const;
  void Update(const Rectangle& player_hitbox, bool* const game_over);
  static constexpr float WIDTH = 90.0f;
private:
  static constexpr Color COLOR = { 50, 199, 16, 255 };
};
