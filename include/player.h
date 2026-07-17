#pragma once

#include "raylib.h"

class Player
{
public:
  Player();

  void Reset();
  void Update();
  void Draw() const;

  const Rectangle GetHitbox() const;
  const Vector2 GetPosition() const;

  ~Player();

  static constexpr float SIZE = 60.0f;
  static constexpr float HALF_SIZE = SIZE / 2.0f;
private:
  Texture2D texture;
  Sound jump_sound;
  Camera2D camera;
  Rectangle hitbox;
  Vector2 position;
  Vector2 velocity;
  float horizontal_speed;
};
