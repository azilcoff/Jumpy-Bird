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

void Pipe::Update()
{
}
