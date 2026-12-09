#include "raylib.h"
#include "raymath.h"
#include "raygui.h"

#include <array>
#include <vector>
#include <cassert>

bool HitTestPointOrientedBoundingBox1(Vector2 point, Matrix obb_transform, Vector2 obb_half_extents)
{
    // 1) Transform point to obb's coordinate system
    point *= MatrixInvert(obb_transform);

    // 2) Test point-aabb collision (local-space removes rotation, so collision simplifies to aabb about world-origin)
    bool collision =
        point.x >= -obb_half_extents.x && point.x <= obb_half_extents.x &&
        point.y >= -obb_half_extents.y && point.y <= obb_half_extents.y;
    return collision;
}

// Question: is it better design to constrain the user to passing in translation and rotation, or allow passing in a transformation matrix directly?
bool HitTestPointOrientedBoundingBox2(Vector2 point, Vector2 obb_translation, float obb_rotation, Vector2 obb_half_extents)
{
    // Marginally more optimal to manually build the inverse-matrix since we know its restrictions
    point *= MatrixTranslate(-obb_translation.x, -obb_translation.y, 0.0f) * MatrixRotateZ(-obb_rotation);

    bool collision =
        point.x >= -obb_half_extents.x && point.x <= obb_half_extents.x &&
        point.y >= -obb_half_extents.y && point.y <= obb_half_extents.y;
    return collision;
}

// Is Game Physics Cookbook Geometry2D.cpp line 66 removing the rotation only and doing the collision test in world-space!?
bool HitTestPointOrientedBoundingBox3(Vector2 point, Vector2 obb_translation, float obb_rotation, Vector2 obb_half_extents)
{
    // Concept: world-space point-aabb collision by removing ROTATION but NOT TRANSLATION?
    Vector2 point_local = point - obb_translation;

    // Cancel rotation by rotating both point and box by inverse rotation
    Matrix inv_rot = MatrixRotateZ(-obb_rotation);
    point_local *= inv_rot;

    // Apply translation to half-extents to do world-space point-aabb test
    bool collision =
        point.x >= -obb_half_extents.x + obb_translation.x && point.x <= obb_half_extents.x + obb_translation.x &&
        point.y >= -obb_half_extents.y + obb_translation.y && point.y <= obb_half_extents.y + obb_translation.y;
    return collision;

    // This is slightly bugged but closest to Game Physics Cookbook algorithm
    // I personally don't like this because I find it simpler to do a local-space collision test rather than world-space test
    // Draw your own conclusions :)
}

void DrawOrientedBoundingBox(Matrix obb_transform, Vector2 obb_half_extents, float thick, Color color)
{
    Vector2 vertices_local[4] =
    {
        Vector2{ -obb_half_extents.x, -obb_half_extents.y },    // top-left
        Vector2{ -obb_half_extents.x,  obb_half_extents.y },    // bottom-left
        Vector2{ obb_half_extents.x,  obb_half_extents.y },     // bottom-right
        Vector2{ obb_half_extents.x, -obb_half_extents.y }      // top-right
    };

    Vector2 vertices_world[4];
    for (int i = 0; i < 4; i++)
        vertices_world[i] = vertices_local[i] * obb_transform;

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

    Vector2 obb_translation = { 300.0f, 200.0f };
    Vector2 obb_extents = { 40.0f, 30.0f }; // Width of 80, height of 30
    float obb_rotation = 30.0f * DEG2RAD;
    Matrix obb_transform = MatrixRotateZ(obb_rotation) * MatrixTranslate(obb_translation.x, obb_translation.y, 0.0f);

    while (!WindowShouldClose())
    {
        BeginDrawing();
            ClearBackground(WHITE);
            DrawFPS(720, 10);

            Vector2 point = GetMousePosition();
            bool collision = HitTestPointOrientedBoundingBox1(point, obb_transform, obb_extents);
            //bool collision = HitTestPointOrientedBoundingBox2(point, obb_translation, obb_rotation, obb_extents);
            //bool collision = HitTestPointOrientedBoundingBox3(point, obb_translation, obb_rotation, obb_extents);
            DrawOrientedBoundingBox(obb_transform, obb_extents, 4.0f, collision ? RED : GREEN);
            DrawCircleV(point, 2.0f, collision ? RED : GREEN);
        EndDrawing();
    }

    CloseAudioDevice();
    CloseWindow();
    return 0;
}
