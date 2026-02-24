#include <iostream>
#include <vector>
#include <windows.h>
#include <cmath>
#include <conio.h>
#include<time.h>
struct Point {
	int x, y;
};

class Snake {
public:
	std::vector<Point> Body;
	enum direction {
		EASTH,
		NORTH,
		WEST,
		SOUTH
	};
	direction dir;
	Snake(int StartX, int StartY) {
		Body.push_back({StartX, StartY});
		Body.push_back({ StartX-1, StartY });
		Body.push_back({ StartX-2, StartY });
		dir = EASTH;
	}
	void Move() {
		Grow();
		Body.pop_back();
	}

	void Grow() {
		Point newHead = Body[0];
		if (dir == EASTH) {
			newHead.x++;
		}
		else if (dir == WEST) {
			newHead.x--;
		}
		else if (dir == SOUTH) {
			newHead.y++;
		}
		else {
			newHead.y--;
		}
		Body.insert(Body.begin(), newHead);
	}

};

int main() {
	Snake mySnake(10, 10);
	srand(time(0));
	int randomX = rand() % 20;
	int randomY = rand() % 20;
	Point fruit{ randomX,randomY };
	char ch;
	while (true) {		

		if (_kbhit()) {
			ch = _getch();
			if (ch == 'W' || ch== 'w') mySnake.dir = mySnake.NORTH;
			if (ch == 'S'||ch=='s') mySnake.dir = mySnake.SOUTH;
			if (ch == 'A'||ch=='a') mySnake.dir = mySnake.WEST;
			if (ch == 'D'||ch=='d') mySnake.dir = mySnake.EASTH;
		}
		if (mySnake.Body[0].x == fruit.x && mySnake.Body[0].y == fruit.y) {
			mySnake.Grow();
			fruit.x = rand() % 20;
			fruit.y = rand() % 20;
		}
		else mySnake.Move();

		// 1. Move cursor to top-left (much faster than system("cls"))
		COORD cursorPosition = { 0, 0 };
		SetConsoleCursorPosition(GetStdHandle(STD_OUTPUT_HANDLE), cursorPosition);

		// 2. Draw the Grid
		for (int y = 0; y < 20; y++) {
			for (int x = 0; x < 20; x++) {
				bool isBody = false;

				// Check if current (x,y) is a snake body part
				for (auto& part : mySnake.Body) {
					if (part.x == x && part.y == y) {
						std::cout << "O"; // Draw Snake
						isBody = true;
						break;
					}
				}

				if (!isBody) {
					if (x == fruit.x && y == fruit.y)
						std::cout << "X"; // Draw Fruit
					else
						std::cout << "."; // Draw Empty Space
				}
			}
			std::cout << "\n";
		}

		Sleep(100);
	}
}