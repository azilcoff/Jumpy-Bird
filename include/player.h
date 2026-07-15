#pragma once

#include "raylib.h"

class Player
{
public:
  Player();

  void Update(bool* game_over);
  void Draw() const;

  const Vector2 GetPos() const;

  ~Player();

  static constexpr float SIZE = 60.0f;
  static constexpr float HALF_SIZE = SIZE / 2.0f;
private:
  Texture2D texture;
  Camera2D camera;
  Rectangle hitbox;
  Vector2 position;
  Vector2 velocity;
  float horizontal_speed;
};
