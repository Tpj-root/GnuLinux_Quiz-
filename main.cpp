#include "raylib.h"
#include "json.hpp"
#include <fstream>
#include <string>
#include <vector>

using json = nlohmann::json;

struct Answer {
    std::string text;
    bool is_correct;
};

struct Question {
    std::string text;
    std::vector<Answer> answers;
};

int main() {
    // Load JSON from file
    std::ifstream file("questions.json");
    json j;
    file >> j;

    std::vector<Question> questions;
    for (auto &q : j) {
        Question ques;
        ques.text = q["question"];
        for (auto &a : q["answers"]) {
            Answer ans;
            ans.text = a["text"];
            ans.is_correct = a["is_correct"];
            ques.answers.push_back(ans);
        }
        questions.push_back(ques);
    }

    int totalQuestions = (int)questions.size();

    int screenWidth = 800;
    int screenHeight = 600;
    InitWindow(screenWidth, screenHeight, "GNU/Linux Quiz");

    int currentQuestion = 0;
    int score = 0;
    int answeredCount = 0;
    bool finished = false;

    SetTargetFPS(60);

    while (!WindowShouldClose()) {
        BeginDrawing();
        ClearBackground(RAYWHITE);

        if (!finished) {
            Question &q = questions[currentQuestion];

            // Show progress
            std::string progress = "Question " + std::to_string(currentQuestion + 1) + "/" + std::to_string(totalQuestions);
            DrawText(progress.c_str(), 50, 20, 20, DARKGRAY);

            // Question text
            DrawText(q.text.c_str(), 50, 60, 20, BLACK);

            // Answer buttons
            for (int i = 0; i < 4; i++) {
                Rectangle btn = { 100.0f, 150.0f + i * 80.0f, 600.0f, 60.0f };
                DrawRectangleRec(btn, LIGHTGRAY);
                DrawText(q.answers[i].text.c_str(), btn.x + 10, btn.y + 20, 20, BLACK);

                if (CheckCollisionPointRec(GetMousePosition(), btn) && IsMouseButtonPressed(MOUSE_LEFT_BUTTON)) {
                    if (q.answers[i].is_correct) score++;
                    answeredCount++;
                    currentQuestion++;
                    if (currentQuestion >= totalQuestions) {
                        finished = true;
                    }
                }
            }

            // Give Up button
            Rectangle giveUpBtn = { 650.0f, 20.0f, 120.0f, 40.0f };
            DrawRectangleRec(giveUpBtn, RED);
            DrawText("Give Up", giveUpBtn.x + 15, giveUpBtn.y + 10, 20, WHITE);

            if (CheckCollisionPointRec(GetMousePosition(), giveUpBtn) && IsMouseButtonPressed(MOUSE_LEFT_BUTTON)) {
                finished = true; // End quiz immediately
            }

        } else {
            // Show result
            std::string result = "Quiz Finished! Score: " + std::to_string(score) + "/" + std::to_string(answeredCount);
            DrawText(result.c_str(), 150, 250, 30, BLACK);
            DrawText("Press ESC to Exit", 250, 320, 20, DARKGRAY);
        }

        EndDrawing();
    }

    CloseWindow();
    return 0;
}
