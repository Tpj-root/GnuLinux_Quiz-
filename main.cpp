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

    int screenWidth = 800;
    int screenHeight = 600;
    InitWindow(screenWidth, screenHeight, "Quiz Game - Raylib");

    int currentQuestion = 0;
    int score = 0;
    bool finished = false;

    SetTargetFPS(60);

    while (!WindowShouldClose()) {
        BeginDrawing();
        ClearBackground(RAYWHITE);

        if (!finished) {
            Question &q = questions[currentQuestion];

            DrawText(q.text.c_str(), 50, 50, 20, BLACK);

            for (int i = 0; i < 4; i++) {
                Rectangle btn = { 100.0f, 150.0f + i * 80.0f, 600.0f, 60.0f };
                //Rectangle btn = { 100, 150 + i * 80, 600, 60 };
                DrawRectangleRec(btn, LIGHTGRAY);
                DrawText(q.answers[i].text.c_str(), btn.x + 10, btn.y + 20, 20, BLACK);

                if (CheckCollisionPointRec(GetMousePosition(), btn) && IsMouseButtonPressed(MOUSE_LEFT_BUTTON)) {
                    if (q.answers[i].is_correct) score++;
                    currentQuestion++;
                    if (currentQuestion >= (int)questions.size()) {
                        finished = true;
                    }
                }
            }

        } else {
            std::string result = "Quiz Finished! Score: " + std::to_string(score) + "/" + std::to_string(questions.size());
            DrawText(result.c_str(), 150, 250, 30, BLACK);
        }

        EndDrawing();
    }

    CloseWindow();
    return 0;
}

