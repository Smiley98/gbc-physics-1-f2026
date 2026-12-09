#include "raylib.h"
#include "raymath.h"
#include "raygui.h"

#include <array>
#include <vector>
#include <cassert>

//bool HitTestPointOrientedBoundingBox(Vector2 point, Vector2 obb_position, Vector2 obb_half_extents)
//{
//
//}

void DrawOrientedBoundingBox(Matrix transform, Vector2 half_extents, float thick, Color color)
{
    Vector2 vertices_local[4] =
    {
        Vector2{ -half_extents.x, -half_extents.y },    // top-left
        Vector2{ -half_extents.x,  half_extents.y },    // bottom-left
        Vector2{ half_extents.x,  half_extents.y },     // bottom-right
        Vector2{ half_extents.x, -half_extents.y }      // top-right
    };

    Vector2 vertices_world[4];
    for (int i = 0; i < 4; i++)
        vertices_world[i] = vertices_local[i] * transform;

    for (int i = 0; i < 4; i++)
    {
        Vector2 v0 = vertices_world[(i + 0) % 4];
        Vector2 v1 = vertices_world[(i + 1) % 4];
        DrawLineEx(v0, v1, thick, color);
    }
}

int main()
{
    InitWindow(800, 800, "Physics-1");
    InitAudioDevice();
    SetTargetFPS(60);

    Vector2 obb_extents = { 40.0f, 30.0f }; // Width of 80, height of 30
    Matrix obb_transform = MatrixRotateZ(30.0f * DEG2RAD) * MatrixTranslate(300.0f, 200.0f, 0.0f);

    while (!WindowShouldClose())
    {
        BeginDrawing();
            ClearBackground(WHITE);
            DrawFPS(720, 10);
            DrawOrientedBoundingBox(obb_transform, obb_extents, 4.0f, ORANGE);
        EndDrawing();
    }

    CloseAudioDevice();
    CloseWindow();
    return 0;
}
