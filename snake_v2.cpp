#include <iostream>
#include <vector>
#include <cstdlib>
#include <ctime>
#include <conio.h>   // for _kbhit(), _getch()
#include <windows.h> // for Sleep()

using namespace std;

const int WIDTH = 40;
const int HEIGHT = 20;

struct Segment {
    int x, y;
};

enum GameState {
    INTRO,
    PLAYING,
    GAMEOVER
};

void draw(vector<Segment>& snake, Segment food, int score) {
    system("cls");

    for (int i = 0; i < WIDTH + 2; i++) cout << "#";
    cout << endl;

    for (int y = 0; y < HEIGHT; y++) {
        cout << "#";
        for (int x = 0; x < WIDTH; x++) {

            bool printed = false;

            // snake
            for (int i = 0; i < snake.size(); i++) {
                if (snake[i].x == x && snake[i].y == y) {
                    if (i == 0) cout << "O"; // head
                    else cout << "o";
                    printed = true;
                    break;
                }
            }

            // food
            if (!printed && food.x == x && food.y == y) {
                cout << "*";
                printed = true;
            }

            if (!printed) cout << " ";
        }
        cout << "#" << endl;
    }

    for (int i = 0; i < WIDTH + 2; i++) cout << "#";
    cout << endl;

    cout << "Score: " << score << endl;
    cout << "Controls: W A S D" << endl;
}

int main() {
    srand(time(0));

    GameState state = INTRO;

    vector<Segment> snake;
    Segment food;

    int dx = 1, dy = 0;
    int score = 0;

    while (true) {

        if (state == INTRO) {
            system("cls");
            cout << "==== SNAKE GAME ====" << endl;
            cout << "Press SPACE to start" << endl;

            if (_kbhit() && _getch() == ' ')
                state = PLAYING;
        }

        if (state == PLAYING) {

            if (snake.empty()) {
                snake.push_back({10, 10});
                food = {rand() % WIDTH, rand() % HEIGHT};
            }

            if (_kbhit()) {
                char key = _getch();

                if (key == 'w' && dy == 0) { dx = 0; dy = -1; }
                if (key == 's' && dy == 0) { dx = 0; dy = 1; }
                if (key == 'a' && dx == 0) { dx = -1; dy = 0; }
                if (key == 'd' && dx == 0) { dx = 1; dy = 0; }
            }

            Segment head = snake.front();
            head.x += dx;
            head.y += dy;

            // collision with wall
            if (head.x < 0 || head.y < 0 || head.x >= WIDTH || head.y >= HEIGHT)
                state = GAMEOVER;

            // self collision
            for (int i = 1; i < snake.size(); i++)
                if (head.x == snake[i].x && head.y == snake[i].y)
                    state = GAMEOVER;

            snake.insert(snake.begin(), head);

            // food
            if (head.x == food.x && head.y == food.y) {
                score++;
                food = {rand() % WIDTH, rand() % HEIGHT};
            } else {
                snake.pop_back();
            }

            draw(snake, food, score);
            Sleep(100);
        }

        if (state == GAMEOVER) {
            system("cls");
            cout << "==== GAME OVER ====" << endl;
            cout << "Final Score: " << score << endl;
            cout << "Press R to restart" << endl;

            if (_kbhit() && _getch() == 'r') {
                snake.clear();
                dx = 1; dy = 0;
                score = 0;
                state = PLAYING;
            }
        }
    }

    return 0;
}