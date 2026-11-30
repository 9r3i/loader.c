#include "raylib.h"
#include <math.h>

typedef enum {
    STATE_LOADING,
    STATE_MAIN_MENU
} AppState;

int main(void) {
    // Initialization (800x450 fits landscape mobile screens well)
    const int screenWidth = 800;
    const int screenHeight = 450;

    SetConfigFlags(FLAG_MSAA_4X_HINT); // Smooth edges
    InitWindow(screenWidth, screenHeight, "Termux Raylib Loader");
    SetTargetFPS(60);

    AppState currentState = STATE_LOADING;
    float progress = 0.0f;
    float rotation = 0.0f;
    float fadeAlpha = 1.0f;

    // Custom Cyberpunk/Modern Dark Palette
    Color bgDark      = (Color){ 15, 17, 26, 255 };
    Color barBg       = (Color){ 30, 34, 50, 255 };
    Color accentCyan  = (Color){ 0, 240, 255, 255 };
    Color accentPink  = (Color){ 255, 42, 109, 255 };
    Color textLight   = (Color){ 230, 235, 245, 255 };

    while (!WindowShouldClose()) {
        float dt = GetFrameTime();

        // Update Logic
        if (currentState == STATE_LOADING) {
            rotation += 180.0f * dt;
            
            // Simulate asset loading speed
            if (progress < 1.0f) {
                progress += 0.35f * dt; 
                if (progress > 1.0f) progress = 1.0f;
            } else {
                // Fade out transition when done
                fadeAlpha -= 1.5f * dt;
                if (fadeAlpha <= 0.0f) {
                    fadeAlpha = 0.0f;
                    currentState = STATE_MAIN_MENU;
                }
            }
        }

        // Draw
        BeginDrawing();
        ClearBackground(bgDark);

        if (currentState == STATE_LOADING) {
            int centerX = screenWidth / 2;
            int centerY = screenHeight / 2 - 30;

            // 1. Animated Outer & Inner Arcs
            DrawRing((Vector2){centerX, centerY}, 42, 48, rotation, rotation + 270, 36, Fade(accentCyan, fadeAlpha));
            DrawRing((Vector2){centerX, centerY}, 30, 35, -rotation * 1.5f, (-rotation * 1.5f) + 180, 36, Fade(accentPink, fadeAlpha));

            // 2. Pulsing Center Dot
            float pulse = 8.0f + sinf(GetTime() * 6.0f) * 3.0f;
            DrawCircle(centerX, centerY, pulse, Fade(textLight, fadeAlpha));

            // 3. Title & Dynamic Status Text
            const char *title = "SYSTEM INITIALIZING";
            int titleWidth = MeasureText(title, 24);
            DrawText(title, centerX - titleWidth / 2, centerY + 65, 24, Fade(textLight, fadeAlpha));

            const char *status = "Loading modules...";
            if (progress > 0.3f) status = "Compiling shaders...";
            if (progress > 0.7f) status = "Starting interface...";
            if (progress >= 1.0f) status = "Ready!";

            int statusWidth = MeasureText(status, 16);
            DrawText(status, centerX - statusWidth / 2, centerY + 98, 16, Fade(accentCyan, fadeAlpha));

            // 4. Styled Progress Bar
            int barWidth = 360;
            int barHeight = 12;
            int barX = centerX - barWidth / 2;
            int barY = centerY + 130;

            DrawRectangleRounded((Rectangle){barX, barY, barWidth, barHeight}, 0.8f, 10, Fade(barBg, fadeAlpha));
            if (progress > 0.0f) {
                DrawRectangleRounded((Rectangle){barX, barY, barWidth * progress, barHeight}, 0.8f, 10, Fade(accentCyan, fadeAlpha));
            }

            // 5. Percentage Counter
            const char *pctText = TextFormat("%d%%", (int)(progress * 100));
            int pctWidth = MeasureText(pctText, 16);
            DrawText(pctText, centerX - pctWidth / 2, barY + 20, 16, Fade(textLight, fadeAlpha));

        } else if (currentState == STATE_MAIN_MENU) {
            // Main UI after loader finishes
            const char *welcome = "WELCOME TO THE APP";
            DrawText(welcome, screenWidth / 2 - MeasureText(welcome, 30) / 2, screenHeight / 2 - 20, 30, accentCyan);
            
            const char *sub = "Press ESC or close window to exit";
            DrawText(sub, screenWidth / 2 - MeasureText(sub, 18) / 2, screenHeight / 2 + 25, 18, textLight);
        }

        EndDrawing();
    }

    CloseWindow();
    return 0;
}
