#if defined(_WIN32)
#include "../../../raylib/windows/include/raylib.h"
#else
#include "../../../raylib/linux/include/raylib.h"
#endif

Texture2D debugTexture;
int texFilter = TEXTURE_FILTER_POINT;

void initDebugTexture() {
  debugTexture = LoadTexture("blocks.png");
  SetTextureFilter(debugTexture, texFilter);
}

void renderDebugTexture(void) {
  Rectangle src = {0, 0, (float)debugTexture.width, (float)debugTexture.height};
  Vector2 origin = {0, 0};
  DrawTexturePro(debugTexture, src, (Rectangle){0, 0, 160, 120}, origin, 0,
                 WHITE);
  DrawTexturePro(debugTexture, src, (Rectangle){160, 0, 160, 120}, origin, 0,
                 WHITE);
  DrawTexturePro(debugTexture, src, (Rectangle){0, 120, 160, 120}, origin, 0,
                 WHITE);
  DrawTexturePro(debugTexture, src, (Rectangle){160, 120, 160, 120}, origin, 0,
                 WHITE);
}

void gameLoop(int fps) {
  const float maxFrameTime = (1.0f / (float)fps) * 2.0f;
  initDebugTexture();
  while (!WindowShouldClose()) {
    float deltaTime = GetFrameTime();
    if (deltaTime > maxFrameTime) {
      deltaTime = maxFrameTime;
    }
    BeginDrawing();
    ClearBackground(WHITE);
    renderDebugTexture();
    DrawFPS(15, 15);
    EndDrawing();
  }
}

int main(int argc, char *argv[]) {
  InitWindow(640, 480, "Debug");
  SetTargetFPS(60);
  gameLoop(60);
  CloseWindow();
  return 0;
}
