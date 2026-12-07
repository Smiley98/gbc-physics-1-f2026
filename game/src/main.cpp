#include "raylib.h"
#include "raymath.h"
#include "raygui.h"

#include <array>
#include <vector>
#include <cassert>

enum SlingshotState
{
    SLINGSHOT_STATE_NONE,
    SLINGSHOT_STATE_DRAGGING,
    SLINGSHOT_STATE_RELEASED
};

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
    Vector2 slingshot_anchor = slingshot_top - Vector2UnitY * 30.0f;

    SlingshotState state = SLINGSHOT_STATE_NONE;
    Vector2 launch_velocitry = Vector2Zeros;

    Vector2 bird_position = slingshot_anchor;
    Vector2 bird_velocity = Vector2Zeros;

    while (!WindowShouldClose())
    {
        if (state == SLINGSHOT_STATE_NONE)
        {
            if (IsMouseButtonDown(MOUSE_BUTTON_LEFT))
                state = SLINGSHOT_STATE_DRAGGING;
        }
        
        if (state == SLINGSHOT_STATE_DRAGGING)
        {
            if (IsMouseButtonUp(MOUSE_BUTTON_LEFT))
            {
                state = SLINGSHOT_STATE_RELEASED;

                // Fire bird
                bird_position = slingshot_anchor;
                bird_velocity = launch_velocitry;
            }
        }

        if (state == SLINGSHOT_STATE_RELEASED)
        {
            bird_velocity += Vector2UnitY * 100.0f * GetFrameTime();
            bird_position += bird_velocity * GetFrameTime();

            if (bird_position.y >= ground_rec.y - 10.0f)
            {
                state = SLINGSHOT_STATE_NONE;
                bird_position = slingshot_anchor;
            }
        }

        BeginDrawing();
            ClearBackground(WHITE);
            DrawFPS(720, 10);

            if (state == SLINGSHOT_STATE_DRAGGING)
            {
                launch_velocitry = (GetMousePosition() - slingshot_anchor) * -1.0f;
                DrawLineEx(GetMousePosition(), slingshot_anchor, 2.0f, RED);
                DrawLineEx(slingshot_anchor, slingshot_anchor + launch_velocitry, 2.0f, ORANGE);
            }

            DrawRectangleRec(ground_rec, DARKGREEN);
            DrawLineEx(slingshot_bottom, slingshot_top, 4.0f, BEIGE);
            DrawLineEx(slingshot_top, slingshot_top - Vector2Rotate(Vector2UnitY,  30.0f * DEG2RAD) * 40.0f, 4.0f, BEIGE);
            DrawLineEx(slingshot_top, slingshot_top - Vector2Rotate(Vector2UnitY, -30.0f * DEG2RAD) * 40.0f, 4.0f, BEIGE);

            DrawCircleV(bird_position, 10.0f, ORANGE);
            DrawCircleV(slingshot_anchor, 5.0f, RED);

        EndDrawing();
    }

    CloseAudioDevice();
    CloseWindow();
    return 0;
}
