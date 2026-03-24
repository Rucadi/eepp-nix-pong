#include <eepp/ee.hpp>
#include <algorithm>

using namespace EE;
using namespace EE::Graphics;
using namespace EE::Math;

class Game {
public:
    Window::Window* win = nullptr;
    Primitives P;

    Rectf leftPaddle{20.f, 200.f, 30.f, 280.f};
    Rectf rightPaddle{610.f, 200.f, 620.f, 280.f};
    Rectf ball{320.f, 240.f, 330.f, 250.f};

    Vector2f ballVelocity{200.f, 150.f};
    float paddleSpeed = 300.f;

    void resetBall() {
        ball.Left = 320.f;
        ball.Top = 240.f;
        ball.Right = 330.f;
        ball.Bottom = 250.f;

        ballVelocity.x = (Math::randf() > 0.5f ? 200.f : -200.f);
        ballVelocity.y = (Math::randf() > 0.5f ? 150.f : -150.f);
    }

    void updatePaddle(Rectf &paddle, bool moveUp, bool moveDown, Float dt) {
        const float height = paddle.Bottom - paddle.Top;
        if (moveUp)   paddle.Top -= paddleSpeed * dt;
        if (moveDown) paddle.Top += paddleSpeed * dt;

        // Clamp Top to screen and recalc Bottom
        paddle.Top = std::clamp(paddle.Top, 0.f, 480.f - height);
        paddle.Bottom = paddle.Top + height;
    }

    void updateGame(Float dt) {
        Input* input = win->getInput();

        // Update paddles
        updatePaddle(leftPaddle,
                     input->isKeyDown(KEY_W),
                     input->isKeyDown(KEY_S),
                     dt);

        updatePaddle(rightPaddle,
                     input->isKeyDown(KEY_UP),
                     input->isKeyDown(KEY_DOWN),
                     dt);

        // Ball movement
        const float ballSize = 10.f;
        ball.Left += ballVelocity.x * dt;
        ball.Top  += ballVelocity.y * dt;
        ball.Right  = ball.Left + ballSize;
        ball.Bottom = ball.Top + ballSize;

        // Top / bottom walls
        if (ball.Top <= 0.f || ball.Bottom >= 480.f) {
            ballVelocity.y *= -1.f;
        }

        // Paddle collisions
        if (ball.intersect(leftPaddle) && ballVelocity.x < 0.f) {
            ball.Left = leftPaddle.Right;
            ball.Right = ball.Left + ballSize;
            ballVelocity.x *= -1.f;
        }
        if (ball.intersect(rightPaddle) && ballVelocity.x > 0.f) {
            ball.Left = rightPaddle.Left - ballSize;
            ball.Right = rightPaddle.Left;
            ballVelocity.x *= -1.f;
        }

        // Ball out of bounds → reset
        if (ball.Left < 0.f || ball.Right > 640.f) {
            resetBall();
        }
    }

    void drawGame() {
        win->clear();
        P.setColor(Color::White);

        P.drawRectangle(leftPaddle);
        P.drawRectangle(rightPaddle);
        P.drawRectangle(ball);

        win->display();
    }

    void mainLoop() {
        win->getInput()->update();

        if (win->getInput()->isKeyDown(KEY_ESCAPE))
            win->close();

        const auto dt = win->getElapsed().asSeconds();
        updateGame(dt);
        drawGame();
    }
};

EE_MAIN_FUNC int main() {
    Game game;

    game.win = Engine::instance()->createWindow(
        WindowSettings(640, 480, "Pong - eepp"),
        ContextSettings(true)
    );

    if (game.win && game.win->isOpen()) {
        game.resetBall();

        game.win->runMainLoop([&game]() {
            game.mainLoop();
        });
    }

    Engine::destroySingleton();
    return 0;
}