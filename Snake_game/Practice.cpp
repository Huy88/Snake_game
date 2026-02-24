#include <iostream>
#include <conio.h>
#include <vector>
#include <windows.h>
struct Point {
	int x, y;
};

class Snake {
public:
	std::vector<Point> Body;

	enum direction {
		NORTH,WEST,SOUTH,EAST
	};
	direction dir;
	Snake(int StartX,int StartY) {
		dir = EAST;
		Body.push_back({ StartX,StartY });
		Body.push_back({ StartX-1,StartY });
		Body.push_back({ StartX-2,StartY });
	}

	void Move() {
		Point newHead;
		newHead = Body[0];
		if (dir == EAST) { newHead.x += 1; }
		if (dir == WEST) { newHead.x -= 1; }
		if (dir == SOUTH) { newHead.y -= 1; }
		if (dir == NORTH) { newHead.y += 1; }
		Body.insert(Body.begin(), newHead);
	}

	void Grow() {
		Move();
		Body.pop_back();
	}
};

int main() {
	srand(time(0));
	char ch;
	Snake mySnake(10, 10);
	Point fruit({ rand() % 20, rand() % 20 });
	while (true) {
		if (_kbhit) {
			ch = _getch();
			if (ch == 'W' || ch == 'w') mySnake.dir = mySnake.NORTH;
			if (ch == 'S' || ch == 's') mySnake.dir = mySnake.SOUTH;
			if (ch == 'A' || ch == 'a') mySnake.dir = mySnake.WEST;
			if (ch == 'D' || ch == 'd') mySnake.dir = mySnake.EAST;
		}
		if (mySnake.Body[0].x == fruit.x && mySnake.Body[0].y == fruit.y) {
			mySnake.Grow();
			fruit.x = rand() % 20;
			fruit.y = rand() % 20;
		}
		else { mySnake.Move(); }
		

		COORD cursorPosition = { 0, 0 };
		SetConsoleCursorPosition(GetStdHandle(STD_OUTPUT_HANDLE), cursorPosition);
		for (int y = 0; y < 20; y++) {
			for (int x = 0; x < 20; x++) {
				bool isBody = false;
				for (auto& part : mySnake.Body) {
					if (part.x == x && part.y == y) {
						std::cout << "O";
						isBody = true;
						break;
					}
				}
				if (!isBody) {
					std::cout << "X";
				}
				else
					std::cout << ".";
				
			}
			std::cout << "\n";
		}
		sleep(100);
		
	}
}