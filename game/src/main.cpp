#include "raylib.h"
#include "raymath.h"
#include "raygui.h"

#include <array>
#include <vector>
#include <cassert>

int main()
{
    InitWindow(800, 800, "Physics-1");
    InitAudioDevice();
    SetTargetFPS(60);


    Rectangle ground_rec{};
    ground_rec.x = 0.0f;
    ground_rec.y = 700.0f;
    ground_rec.width = GetScreenWidth();
    ground_rec.height = 20.0f;

    Vector2 slingshot_bottom = { 100.0f, ground_rec.y };
    Vector2 slingshot_top = slingshot_bottom - Vector2UnitY * 60.0f;

    while (!WindowShouldClose())
    {
        BeginDrawing();
            ClearBackground(WHITE);
            DrawFPS(720, 10);

            DrawRectangleRec(ground_rec, DARKGREEN);
            DrawLineEx(slingshot_bottom, slingshot_top, 4.0f, BEIGE);
            DrawLineEx(slingshot_top, slingshot_top - Vector2Rotate(Vector2UnitY,  30.0f * DEG2RAD) * 40.0f, 4.0f, BEIGE);
            DrawLineEx(slingshot_top, slingshot_top - Vector2Rotate(Vector2UnitY, -30.0f * DEG2RAD) * 40.0f, 4.0f, BEIGE);

        EndDrawing();
    }

    CloseAudioDevice();
    CloseWindow();
    return 0;
}
