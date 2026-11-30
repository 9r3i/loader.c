#include "raylib.h"
#include <math.h>

int main(void) {
    // Initialize a borderless, transparent-ready window
    const int screenWidth = 400;
    const int screenHeight = 400;
    
    SetConfigFlags(FLAG_MSAA_4X_HINT | FLAG_WINDOW_UNDECORATED);
    InitWindow(screenWidth, screenHeight, "Modern C Loader UI");
    SetTargetFPS(60);

    Vector2 center = { screenWidth / 2.0f, screenHeight / 2.0f };
    float rotationOuter = 0.0f;
    float rotationInner = 0.0f;
    float pulseTimer = 0.0f;

    // Color Palette (Dark Slate & Neon Cyan/Magenta)
    Color bgColor      = { 18, 20, 28, 255 };
    Color outerRingCol = { 0, 229, 255, 255 };   // Neon Cyan
    Color innerRingCol = { 255, 42, 109, 255 };  // Neon Pink
    Color trackColor   = { 35, 40, 55, 255 };    // Subtle background track

    while (!WindowShouldClose()) {
        // --- UPDATE ANIMATION ---
        float dt = GetFrameTime();
        rotationOuter += 220.0f * dt;  // Clockwise speed
        rotationInner -= 300.0f * dt;  // Counter-clockwise speed
        pulseTimer += dt * 4.0f;

        // Calculate smooth pulsing radius for the center dot
        float pulseRadius = 10.0f + sinf(pulseTimer) * 3.0f;
        float glowAlpha = 0.3f + (sinf(pulseTimer) + 1.0f) * 0.25f;

        // --- DRAW UI ---
        BeginDrawing();
        ClearBackground(bgColor);

        // 1. Subtle background ring track
        DrawRing(center, 62.0f, 70.0f, 0, 360, 64, trackColor);

        // 2. Outer rotating arc (Cyan)
        DrawRing(center, 62.0f, 70.0f, rotationOuter, rotationOuter + 110.0f, 64, outerRingCol);
        DrawRing(center, 62.0f, 70.0f, rotationOuter + 180.0f, rotationOuter + 290.0f, 64, outerRingCol);

        // 3. Inner counter-rotating arc (Neon Pink)
        DrawRing(center, 44.0f, 50.0f, rotationInner, rotationInner + 140.0f, 64, innerRingCol);

        // 4. Glowing center core
        DrawCircleV(center, pulseRadius * 1.8f, Fade(outerRingCol, glowAlpha));
        DrawCircleV(center, pulseRadius, WHITE);

        // 5. Minimalist status text
        const char* statusText = "INITIALIZING...";
        int fontSize = 14;
        int textWidth = MeasureText(statusText, fontSize);
        DrawText(statusText, (screenWidth - textWidth) / 2, center.y + 105, fontSize, LIGHTGRAY);

        // Subtle close hint
        DrawText("ESC to exit", 15, screenHeight - 25, 10, GRAY);

        EndDrawing();
    }

    CloseWindow();
    return 0;
}
