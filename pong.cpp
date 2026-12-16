#include "raylib.h"
#include <cmath>

int main() {
    const int W = 800, H = 450;
    InitWindow(W, H, "Pong");
    SetTargetFPS(60);

    const float pw = 12, ph = 80, paddleSpeed = 360;
    const float botSpeed = 260; // aumente pra deixar o bot mais difícil
    const float ballR = 8, startSpeed = 300, maxSpeed = 800;

    Rectangle left  { 20,          H / 2.0f - ph / 2, pw, ph };
    Rectangle right { W - 20 - pw, H / 2.0f - ph / 2, pw, ph };
    Vector2 ball { W / 2.0f, H / 2.0f };
    Vector2 vel  { 0, 0 };
    int scoreL = 0, scoreR = 0;
    bool playing = false;

    auto resetBall = [&]() {
        ball = { W / 2.0f, H / 2.0f };
        vel = { 0, 0 };
        playing = false;
    };

    while (!WindowShouldClose()) {
        float dt = GetFrameTime();

        if (IsKeyDown(KEY_W) || IsKeyDown(KEY_UP))   left.y -= paddleSpeed * dt;
        if (IsKeyDown(KEY_S) || IsKeyDown(KEY_DOWN)) left.y += paddleSpeed * dt;

        {
            float target = (playing && vel.x > 0) ? ball.y : H / 2.0f;
            float center = right.y + ph / 2;
            float diff = target - center;
            if (fabsf(diff) > 10) {
                right.y += (diff > 0 ? 1.0f : -1.0f) * botSpeed * dt;
            }
        }

        if (left.y < 0) left.y = 0;
        if (left.y > H - ph) left.y = H - ph;
        if (right.y < 0) right.y = 0;
        if (right.y > H - ph) right.y = H - ph;

        if (!playing && IsKeyPressed(KEY_SPACE)) {
            float dirX = GetRandomValue(0, 1) ? 1.0f : -1.0f;
            float dirY = GetRandomValue(-50, 50) / 100.0f;
            vel = { dirX * startSpeed, dirY * startSpeed };
            playing = true;
        }

        if (playing) {
            ball.x += vel.x * dt;
            ball.y += vel.y * dt;

            if (ball.y - ballR < 0)  { ball.y = ballR;     vel.y = fabsf(vel.y); }
            if (ball.y + ballR > H)  { ball.y = H - ballR; vel.y = -fabsf(vel.y); }

            float speed = sqrtf(vel.x * vel.x + vel.y * vel.y) * 1.05f;
            if (speed > maxSpeed) speed = maxSpeed;

            if (vel.x < 0 && CheckCollisionCircleRec(ball, ballR, left)) {
                float off = (ball.y - (left.y + ph / 2)) / (ph / 2); // -1 a 1
                float ang = off * 0.9f;
                vel.x =  cosf(ang) * speed;
                vel.y =  sinf(ang) * speed;
                ball.x = left.x + pw + ballR;
            }
            if (vel.x > 0 && CheckCollisionCircleRec(ball, ballR, right)) {
                float off = (ball.y - (right.y + ph / 2)) / (ph / 2);
                float ang = off * 0.9f;
                vel.x = -cosf(ang) * speed;
                vel.y =  sinf(ang) * speed;
                ball.x = right.x - ballR;
            }

            if (ball.x < 0) { scoreR++; resetBall(); }
            if (ball.x > W) { scoreL++; resetBall(); }
        }

        BeginDrawing();
        ClearBackground(BLACK);

        for (int y = 0; y < H; y += 20) DrawRectangle(W / 2 - 2, y, 4, 10, DARKGRAY);
        DrawRectangleRec(left, WHITE);
        DrawRectangleRec(right, WHITE);
        DrawCircleV(ball, ballR, WHITE);

        DrawText(TextFormat("%d", scoreL), W / 2 - 60, 20, 40, WHITE);
        DrawText(TextFormat("%d", scoreR), W / 2 + 35, 20, 40, WHITE);

        if (!playing)
            DrawText("Pressione ESPACO para sacar", W / 2 - 150, H - 40, 20, GRAY);

        EndDrawing();
    }

    CloseWindow();
    return 0;
}