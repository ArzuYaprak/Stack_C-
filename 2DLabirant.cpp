
/*
KODUN AMACI:
Verilen bir labirentte (0 geçilebilir yol, 1 duvar) başlangıç noktasından (startX, startY) bitiş noktasına (endX, endY) bir yol bulmak.

Stack (LIFO) yapısı kullanılarak geri izleme (backtracking) yapılır.

Geçilen yolları stack’e ekleyerek çözüm bulunur.

Çıkmaz yolda geriye dönmek için stack.pop() kullanılır.
*/
#include <iostream>
#include <stack>
#include <vector>

using namespace std;

// Maze boyutları
const int ROWS = 5;
const int COLS = 5;

// Maze: 0 = yolu, 1 = duvarı temsil ediyor
int maze[ROWS][COLS] = {
    {0, 1, 0, 0, 0},
    {0, 1, 0, 1, 0},
    {0, 0, 0, 1, 0},
    {1, 1, 1, 1, 0},
    {0, 0, 0, 0, 0}
};

//Daha önce gidilen hücreleri işaretlemek için kullanılır. Böylece aynı yere tekrar girilmez
bool visited[ROWS][COLS] = {false};

struct Point {
    int x, y;
};

bool isValid(int x, int y) {
    return (x >= 0 && x < ROWS && y >= 0 && y < COLS &&
            maze[x][y] == 0 && !visited[x][y]);
}

void solveMaze(int startX, int startY, int endX, int endY) {
    stack<Point> path;
    path.push({startX, startY});
    visited[startX][startY] = true;

    int dx[] = {-1, 1, 0, 0}; // yukarı, aşağı
    int dy[] = {0, 0, -1, 1}; // sol, sağ

    while (!path.empty()) {
        Point current = path.top();

        if (current.x == endX && current.y == endY) {
            cout << "Çözüm yolu bulundu:\n";
            stack<Point> solution;
            while (!path.empty()) {
                solution.push(path.top());
                path.pop();
            }
            while (!solution.empty()) {
                Point p = solution.top();
                solution.pop();
                cout << "(" << p.x << ", " << p.y << ") ";
            }
            cout << endl;
            return;
        }

        bool moved = false;
        for (int i = 0; i < 4; ++i) {
            int nx = current.x + dx[i];
            int ny = current.y + dy[i];
            if (isValid(nx, ny)) {
                visited[nx][ny] = true;
                path.push({nx, ny});
                moved = true;
                break;
            }
        }

        if (!moved) {
            path.pop(); // geri dönmek için
        }
    }

    cout << "Çözüm bulunamadı.\n";
}
int main() {
    solveMaze(0, 0, 4, 4); // (başlangıç x,y), (bitiş x,y)
    return 0;
}
