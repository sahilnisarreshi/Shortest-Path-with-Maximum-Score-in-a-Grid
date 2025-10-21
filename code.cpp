#include <bits/stdc++.h>
#include <SFML/Graphics.hpp>
using namespace std;

struct Cell {
    int row, col, steps, score;
    Cell(int r, int c, int s, int sc) : row(r), col(c), steps(s), score(sc) {}
};

const int INF = INT_MAX;
const int BLOCK = INT_MIN;

vector<pair<int,int>> solve(const vector<vector<int>>& grid, int &finalSteps, int &finalScore) {
    int rows = grid.size();
    int cols = grid[0].size();
    int startRow = rows - 1, startCol = cols - 1;
    int endRow = 0, endCol = 0;

    vector<vector<int>> steps(rows, vector<int>(cols, INF));
    vector<vector<int>> score(rows, vector<int>(cols, BLOCK));
    vector<vector<int>> parentRow(rows, vector<int>(cols, -1));
    vector<vector<int>> parentCol(rows, vector<int>(cols, -1));

    if (grid[startRow][startCol] == BLOCK || grid[endRow][endCol] == BLOCK) {
        cout << "No path exists\n";
        return {};
    }

    queue<Cell> q;
    steps[startRow][startCol] = 0;
    score[startRow][startCol] = 0;
    q.push(Cell(startRow, startCol, 0, 0));

    int dr[4] = {-1,1,0,0};
    int dc[4] = {0,0,-1,1};

    while (!q.empty()) {
        Cell cur = q.front(); q.pop();
        for (int k = 0; k < 4; k++) {
            int nr = cur.row + dr[k];
            int nc = cur.col + dc[k];
            if (nr < 0 || nc < 0 || nr >= rows || nc >= cols) continue;
            if (grid[nr][nc] == BLOCK) continue;

            int ns = cur.steps + 1;
            int sc = cur.score + grid[nr][nc];

            if (ns < steps[nr][nc] || (ns == steps[nr][nc] && sc > score[nr][nc])) {
                steps[nr][nc] = ns;
                score[nr][nc] = sc;
                parentRow[nr][nc] = cur.row;
                parentCol[nr][nc] = cur.col;
                q.push(Cell(nr, nc, ns, sc));
            }
        }
    }

    if (steps[endRow][endCol] == INF) {
        cout << "No path exists\n";
        return {};
    }

    vector<pair<int,int>> path;
    int r = endRow, c = endCol;
    while (r != -1 && c != -1) {
        path.push_back({r,c});
        int tr = parentRow[r][c];
        int tc = parentCol[r][c];
        r = tr; c = tc;
    }
    reverse(path.begin(), path.end());

    finalSteps = steps[endRow][endCol];
    finalScore = score[endRow][endCol];
    return path;
}

int main() {
    int rows, cols;
    cout << "Enter rows and cols: ";
    cin >> rows >> cols;

    vector<vector<int>> grid(rows, vector<int>(cols,0));
    cout << "Enter grid values (X for block):\n";
    for (int i = 0; i < rows; i++) {
        for (int j = 0; j < cols; j++) {
            string val;
            cin >> val;
            if (val == "X" || val == "x") grid[i][j] = BLOCK;
            else grid[i][j] = stoi(val);
        }
    }

    int finalSteps = 0, finalScore = 0;
    vector<pair<int,int>> path = solve(grid, finalSteps, finalScore);

    if (path.empty()) return 0;

    cout << "Steps: " << finalSteps << " | Score: " << finalScore << "\n";

    int cellSize = 60;
    sf::RenderWindow window(sf::VideoMode(cols*cellSize, rows*cellSize), "Grid Path Solver");

    while (window.isOpen()) {
        sf::Event event;
        while (window.pollEvent(event)) {
            if (event.type == sf::Event::Closed) window.close();
        }

        window.clear();

        for (int i = 0; i < rows; i++) {
            for (int j = 0; j < cols; j++) {
                sf::RectangleShape rect(sf::Vector2f(cellSize-2, cellSize-2));
                rect.setPosition(j*cellSize, i*cellSize);

                if (i == rows-1 && j == cols-1) rect.setFillColor(sf::Color::Green); // START
                else if (i == 0 && j == 0) rect.setFillColor(sf::Color::Red);        // END
                else if (grid[i][j] == BLOCK) rect.setFillColor(sf::Color(100,100,100)); // BLOCK
                else rect.setFillColor(sf::Color::White);

                window.draw(rect);
            }
        }

        // Draw path
        for (auto [r,c] : path) {
            if (!(r == rows-1 && c == cols-1) && !(r == 0 && c == 0)) {
                sf::RectangleShape rect(sf::Vector2f(cellSize-2, cellSize-2));
                rect.setPosition(c*cellSize, r*cellSize);
                rect.setFillColor(sf::Color::Cyan);
                window.draw(rect);
            }
        }

        window.display();
    }

    return 0;
}
//-lsfml-graphics -lsfml-window -lsfml-system