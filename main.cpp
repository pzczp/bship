#include <bits/stdc++.h>
#include <cstdio>
#include <cstdlib>
#include <iostream>
#include <map>
#include <string>
#include <utility>
// #include "raylib.h"
#include "./build/_deps/raylib-src/src/raylib.h"
using namespace std;
// #define unsigned unsigned
struct cell {
    Rectangle rect;
    int stat;
};
using Location = pair<char, unsigned short>;




void opnFile(char* path) {
    FILE* pipe = popen(path, "r");
    if (!pipe) {
        perror("popen");
        return;
    }
    pclose(pipe);
}

const int gameW = 400;
const int gameH = 560;
const int animW = 800;
const int animH = 600;

void playGif(const std::string& gifPath, int loops = 1)
{
    std::string cmd = "./gif_viewer \"" + gifPath + "\" " + std::to_string(loops);
    system(cmd.c_str()); 
}

void showAnim(char anim) {
    switch (anim) {
        case 'b':
        playGif("./asset/bomb/anim.gif");break;
        case 'l':
        playGif("./asset/lose/anim.gif");break;
        case 'w':
        playGif("./asset/win/anim.gif");break;
    }
}
bool isValidInput(int stat) {
    switch (stat) {
        case 0:
            // cout << "\ndud";
            return true;
        case 1:
            // cout << "\nhit";
            return true;
        default:
            return false;
    }
}

// Assumes showAnim(char) is defined elsewhere.
void showAnim(char result);

void playGame(map<Location, cell>& state, float margin) {
    int score = 0;
    int duds = 0;

    while (!WindowShouldClose()) {
        BeginDrawing();
        ClearBackground(RAYWHITE);

        for (auto& [key, cell] : state) {
            bool revealed = cell.stat >= 10;
            Color color = !revealed ? LIGHTGRAY
                        : (cell.stat == 11 ? RED : DARKGRAY);

            DrawRectangleRec(cell.rect, color);
            DrawText(TextFormat("%c%d", key.first, key.second),
                     cell.rect.x + 10, cell.rect.y + 10, 20, BLACK);
        }

        DrawText(TextFormat("Bombs: %d/2   Duds: %d/10", score, duds),
                 margin, margin, 10, BLACK);

        auto& cella1 =state[{'A',1}];
        Rectangle manualBtn = {
            cella1.rect.x,
            cella1.rect.y - 60,
            cella1.rect.width *3,
            cella1.rect.height /2
        };
        DrawRectangleRec(manualBtn, BLUE);
        DrawText("Console Input", manualBtn.x +10, manualBtn.y +10, 30, WHITE);
        EndDrawing();

        Vector2 mouse = GetMousePosition();
        Location hovered{'X', 0};
        cell selected;
        for (const auto& [key, cell] : state) {
            if (CheckCollisionPointRec(mouse, cell.rect)) {
                hovered = key;
                break;
            }
        }
        if(CheckCollisionPointRec(mouse, manualBtn) && IsMouseButtonPressed(MOUSE_BUTTON_LEFT)) {
            string i;
            cout<<"Input the area that you want to bomb:"<<endl;
            while (cin>>i) {
                auto& chrloc = i[0];
                auto& intloc = i[1];
                if (chrloc >60) {
                    i[0] = i[0] - 0x20;
                }
                if ((0x41<=i[0]&&i[0]<=0x44) && (0x31<=i[1]&&i[1]<=0x34)) {
                    break;
                } else {
                    cout<<"Invalid console input.\nTry again:"<<endl;
                }
            }
            auto& chrloc = i[0];
            auto intloc = i[1]-'0';
            cout<<"Bombing "<<chrloc<<intloc<<"..."<<endl;
            selected = state[Location{chrloc,intloc}];
            hovered = {chrloc,intloc};
        }
        else if (hovered == Location{'X', 0} ||
            !IsMouseButtonPressed(MOUSE_BUTTON_LEFT)) {
            continue;
        }

        selected = state[hovered];
        if (!isValidInput(selected.stat)) {
            cout<<"invalid input"<<endl;
            continue;
        }

        
        if (selected.stat == 0) {
            state[hovered].stat = 10;}
        else if(selected.stat ==1) {
            state[hovered].stat = 11;}
        // selected.stat += 10;



        
        //stat: 0dud,1goal, 10done,11donegoal,-1input
        if (selected.stat == 1) {
            showAnim('b');
            ++score;
        } else {
            ++duds;
        }
        //gamestate
        if (score >= 2) {
            showAnim('w');
            break;
        }

        if (duds >= 10) {
            showAnim('l');
            break;
        }
    }
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    const int screenW = 400;
    const int screenH = 560;
    const float margin = 20.0f;
    const float gap = 12.0f;
    const float displayH = 90.0f;
    const float btnW = (screenW - 2 * margin - 3 * gap) / 4.0f;
    const float btnH = btnW;
    const float startY = margin + displayH + 20.0f;

    InitWindow(screenW, screenH, "battleship");
    SetTargetFPS(60);

    map<Location, cell> state;

    for (int i = 0; i < 4; ++i) {
        char letter = 'A' + i;

        for (int j = 0; j < 4; ++j) {
            cell cell;
            cell.rect = {
                margin + j * (btnW + gap),
                startY + i * (btnH + gap),
                btnW,
                btnH
            };
            cell.stat = 0;
            state[{letter, static_cast<unsigned short>(j + 1)}] = cell;
        }
    }

    Location r, s;
    random_device rd;
    mt19937 gen(rd());
    uniform_int_distribution<int> dist(0, 3);

    do {
        r = {static_cast<char>(dist(gen) + 'A'),
             static_cast<unsigned short>(dist(gen) + 1)};
        s = {static_cast<char>(dist(gen) + 'A'),
             static_cast<unsigned short>(dist(gen) + 1)};
    } while (r == s);

    state[r].stat = 1;
    state[s].stat = 1;

    playGame(state, margin);

    CloseWindow();
    return 0;
}