#include "raylib.h"
#include <cstddef>
#include <cstdio>
#include <cstdlib>

int main(int argc, char* argv[])
{
    if (argc < 2) {
        std::fprintf(stderr, "Usage: %s <file.gif> [loops]\n", argv[0]);
        return 1;
    }

    const char* path = argv[1];
    int loops = (argc >= 3) ? std::atoi(argv[2]) : 1;
    if (loops < 1) loops = 1;

    // Load the GIF before opening a window, so the window can match its size
    int frameCount = 0;
    Image anim = LoadImageAnim(path, &frameCount);
    if (anim.data == nullptr || frameCount == 0) {
        return 1;
    }

    const int frameWidth = anim.width;
    const int frameHeight = anim.height;
    const size_t frameBytes = (size_t)frameWidth * frameHeight * 4; // RGBA

    InitWindow(frameWidth, frameHeight, "Animation");
    SetTargetFPS(60);

    Image firstFrame = ImageFromImage(anim,
        Rectangle{0.0f, 0.0f, (float)frameWidth, (float)frameHeight});
    Texture2D texture = LoadTextureFromImage(firstFrame);
    UnloadImage(firstFrame);

    int currentFrame = 0;
    int playedLoops = 0;
    int counter = 0;
    const int framesPerUpdate = 6; // lower = faster

    while (!WindowShouldClose() && playedLoops < loops) {
        // Any click or key press skips the rest of the animation
        if (IsMouseButtonPressed(MOUSE_BUTTON_LEFT) || GetKeyPressed() != 0) {
            break;
        }

        counter++;
        if (counter >= framesPerUpdate) {
            counter = 0;
            currentFrame++;
            if (currentFrame >= frameCount) {
                currentFrame = 0;
                playedLoops++;
            }
            UpdateTexture(texture,
                (unsigned char*)anim.data + currentFrame * frameBytes);
        }

        BeginDrawing();
        ClearBackground(BLACK);
        DrawTexture(texture, 0, 0, WHITE);
        EndDrawing();
    }

    UnloadTexture(texture);
    UnloadImage(anim);
    CloseWindow();
    return 0;
}
