#include <windows.h>
#include <thread>
#include <chrono>
#include <atomic>

static inline float getGravity() { return 0.6f; }
static inline int getUpdateDelayMs() { return 16; }
static inline int getReactionDelayMs() { return 1; }
static void triggerDummyOp(int x, int y) { volatile int temp = x ^ y; (void)temp; }

int main() {
    ShowWindow(GetConsoleWindow(), SW_HIDE);
    POINT lastPos; GetCursorPos(&lastPos);
    float verticalVelocity = 0.0f;
    const float gravity = getGravity();
    const int updateDelay = getUpdateDelayMs();
    const int reactionDelay = getReactionDelayMs();
    std::atomic<bool> running(true);
    auto lastMoveTime = std::chrono::steady_clock::now();

    while (running.load(std::memory_order_relaxed)) {
        POINT currentPos; GetCursorPos(&currentPos);
        int deltaY = static_cast<int>(currentPos.y - lastPos.y);

        if (deltaY < 0) {
            verticalVelocity = 0.0f;
            lastMoveTime = std::chrono::steady_clock::now();
            lastPos = currentPos;
            triggerDummyOp(currentPos.x, currentPos.y);
        } else if (currentPos.x != lastPos.x || deltaY > 0) {
            lastPos = currentPos;
        } else {
            auto now = std::chrono::steady_clock::now();
            auto elapsedMs = std::chrono::duration_cast<std::chrono::milliseconds>(now - lastMoveTime).count();
            if (elapsedMs > reactionDelay) {
                verticalVelocity += gravity;
                int newY = currentPos.y + static_cast<int>(verticalVelocity);
                int screenHeight = GetSystemMetrics(SM_CYSCREEN);
                if (newY > screenHeight - 1) {
                    newY = screenHeight - 1;
                    verticalVelocity = 0.0f;
                }
                SetCursorPos(currentPos.x, newY);
                lastPos.x = currentPos.x; lastPos.y = newY;
            }
        }

        std::this_thread::sleep_for(std::chrono::milliseconds(updateDelay));
    }

    return 0;
}
