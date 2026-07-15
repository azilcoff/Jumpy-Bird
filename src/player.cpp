#include "player.h"
#include "raylib.h"
#include "raymath.h"

Player::Player()
{
  horizontal_speed = 6.0f;
  const Vector2 window_center = { GetScreenWidth() / 2.0f, GetScreenHeight() / 2.0f };
  position = window_center;
  hitbox = { position.x + 4.0f - HALF_SIZE, position.y + 12.0f - HALF_SIZE, 48.0, 36.0f }; // Subtract HALF_SIZE so offset the position to top left instead of the center since it's origin is set to its center
  velocity = { horizontal_speed, 5.0f };
  camera = {
    .offset = window_center,
    .target = position,
    .rotation = 0.0f,
    .zoom = 1.0f
  };
  texture = LoadTexture("../resources/textures/player.png");
}

void Player::Draw() const
{
  BeginMode2D(camera);
  DrawTexturePro(
    texture,
    { 0.0f, 0.0f, 15.0f, 15.0f },
    { position.x, position.y, SIZE, SIZE },
    { HALF_SIZE, HALF_SIZE },
    0.0f,
    WHITE
  );
  //DrawRectangleRec(hitbox, RED);
}

void Player::Update(bool* game_over)
{
  if (IsWindowResized()){
    camera.offset = { GetScreenWidth() / 2.0f, GetScreenHeight() / 2.0f };
  }
  if (IsKeyPressed(KEY_SPACE)){
    velocity.y = -10.0f;
  }

  velocity.y += 0.5f;
  position = Vector2Add(position, velocity);
  hitbox = { position.x + 4.0f - HALF_SIZE, position.y + 12.0f - HALF_SIZE, 48.0, 36.0f };
  camera.target.x = position.x;
}

const Vector2 Player::GetPos() const
{
  return position;
}

Player::~Player()
{
  UnloadTexture(texture);
}
