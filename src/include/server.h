#ifndef SERVER_H
#define SERVER_H

#include <cstdlib>
#include <iostream>
#include <queue>

/*
 * You may need to define some global variables for the information of the game map here.
 * Although we don't encourage to use global variables in real cpp projects, you may have to use them because the use of
 * class is not taught yet. However, if you are member of A-class or have learnt the use of cpp class, member functions,
 * etc., you're free to modify this structure.
 */
int rows;         // The count of rows of the game map. You MUST NOT modify its name.
int columns;      // The count of columns of the game map. You MUST NOT modify its name.
int total_mines;  // The count of mines of the game map. You MUST NOT modify its name. You should initialize this
                  // variable in function InitMap. It will be used in the advanced task.
int game_state;  // The state of the game, 0 for continuing, 1 for winning, -1 for losing. You MUST NOT modify its name.

// Internal game storage
static bool is_mine[35][35];
static bool visited[35][35];
static bool marked[35][35];
static int adj[35][35];
static int visited_non_mine;
static int correctly_marked_mines;

static inline bool in_bounds(int r, int c) {
  return r >= 0 && r < rows && c >= 0 && c < columns;
}

static void compute_adj() {
  for (int i = 0; i < rows; ++i) {
    for (int j = 0; j < columns; ++j) {
      int cnt = 0;
      for (int dr = -1; dr <= 1; ++dr) {
        for (int dc = -1; dc <= 1; ++dc) {
          if (dr == 0 && dc == 0) continue;
          int nr = i + dr, nc = j + dc;
          if (in_bounds(nr, nc) && is_mine[nr][nc]) ++cnt;
        }
      }
      adj[i][j] = cnt;
    }
  }
}

static void flood_visit_zero(int r, int c) {
  std::queue<std::pair<int, int>> q;
  if (!in_bounds(r, c)) return;
  if (is_mine[r][c]) return;
  if (visited[r][c] || marked[r][c]) return;
  visited[r][c] = true;
  ++visited_non_mine;
  if (adj[r][c] != 0) return;
  q.emplace(r, c);
  while (!q.empty()) {
    auto [cr, cc] = q.front();
    q.pop();
    for (int dr = -1; dr <= 1; ++dr) {
      for (int dc = -1; dc <= 1; ++dc) {
        if (dr == 0 && dc == 0) continue;
        int nr = cr + dr, nc = cc + dc;
        if (!in_bounds(nr, nc)) continue;
        if (is_mine[nr][nc]) continue;
        if (visited[nr][nc] || marked[nr][nc]) continue;
        visited[nr][nc] = true;
        ++visited_non_mine;
        if (adj[nr][nc] == 0) q.emplace(nr, nc);
      }
    }
  }
}

static void check_victory() {
  if (visited_non_mine == rows * columns - total_mines) {
    game_state = 1;
  } else {
    game_state = 0;
  }
}

/**
 * @brief The definition of function InitMap()
 *
 * @details This function is designed to read the initial map from stdin. For example, if there is a 3 * 3 map in which
 * mines are located at (0, 1) and (1, 2) (0-based), the stdin would be
 *     3 3
 *     .X.
 *     ...
 *     ..X
 * where X stands for a mine block and . stands for a normal block. After executing this function, your game map
 * would be initialized, with all the blocks unvisited.
 */
void InitMap() {
  std::cin >> rows >> columns;
  game_state = 0;
  total_mines = 0;
  visited_non_mine = 0;
  correctly_marked_mines = 0;
  for (int i = 0; i < rows; ++i) {
    for (int j = 0; j < columns; ++j) {
      is_mine[i][j] = false;
      visited[i][j] = false;
      marked[i][j] = false;
      adj[i][j] = 0;
    }
  }
  for (int i = 0; i < rows; ++i) {
    for (int j = 0; j < columns; ++j) {
      char ch;
      std::cin >> ch;
      is_mine[i][j] = (ch == 'X');
      if (is_mine[i][j]) ++total_mines;
    }
  }
  compute_adj();
}

/**
 * @brief The definition of function VisitBlock(int, int)
 * ...
 */
void VisitBlock(int r, int c) {
  if (!in_bounds(r, c)) return;
  if (game_state != 0) return;
  if (visited[r][c] || marked[r][c]) {
    game_state = 0;
    return;
  }
  if (is_mine[r][c]) {
    visited[r][c] = true;  // reveal the mine
    game_state = -1;
    return;
  }
  if (adj[r][c] == 0) {
    flood_visit_zero(r, c);
  } else {
    visited[r][c] = true;
    ++visited_non_mine;
  }
  check_victory();
}

/**
 * @brief The definition of function MarkMine(int, int)
 */
void MarkMine(int r, int c) {
  if (!in_bounds(r, c)) return;
  if (game_state != 0) return;
  if (visited[r][c] || marked[r][c]) {
    game_state = 0;
    return;
  }
  marked[r][c] = true;
  if (is_mine[r][c]) {
    ++correctly_marked_mines;
    game_state = 0;
  } else {
    game_state = -1;  // wrong mark ends game
  }
}

/**
 * @brief The definition of function AutoExplore(int, int)
 */
void AutoExplore(int r, int c) {
  if (!in_bounds(r, c)) return;
  if (game_state != 0) return;
  if (!visited[r][c] || is_mine[r][c]) return;  // must be a visited non-mine grid
  int need = adj[r][c];
  int marked_cnt = 0;
  int unknown_cnt = 0;
  for (int dr = -1; dr <= 1; ++dr) {
    for (int dc = -1; dc <= 1; ++dc) {
      if (dr == 0 && dc == 0) continue;
      int nr = r + dr, nc = c + dc;
      if (!in_bounds(nr, nc)) continue;
      if (marked[nr][nc]) marked_cnt++;
      if (!visited[nr][nc] && !marked[nr][nc]) unknown_cnt++;
    }
  }
  if (marked_cnt == need) {
    for (int dr = -1; dr <= 1; ++dr) {
      for (int dc = -1; dc <= 1; ++dc) {
        if (dr == 0 && dc == 0) continue;
        int nr = r + dr, nc = c + dc;
        if (!in_bounds(nr, nc)) continue;
        if (is_mine[nr][nc]) continue;  // only visit non-mine neighbors
        if (!visited[nr][nc] && !marked[nr][nc]) {
          if (adj[nr][nc] == 0) {
            flood_visit_zero(nr, nc);
          } else {
            visited[nr][nc] = true;
            ++visited_non_mine;
          }
        }
      }
    }
    check_victory();
  }
}

/**
 * @brief The definition of function ExitGame()
 */
void ExitGame() {
  if (game_state == 1) {
    std::cout << "YOU WIN!" << std::endl;
    std::cout << visited_non_mine << " " << total_mines << std::endl;
  } else if (game_state == -1) {
    std::cout << "GAME OVER!" << std::endl;
    std::cout << visited_non_mine << " " << correctly_marked_mines << std::endl;
  }
  exit(0);  // Exit the game immediately
}

/**
 * @brief The definition of function PrintMap()
 */
void PrintMap() {
  for (int i = 0; i < rows; ++i) {
    for (int j = 0; j < columns; ++j) {
      char ch = '?';
      if (game_state == 1 && is_mine[i][j]) {
        ch = '@';
      } else if (marked[i][j]) {
        ch = is_mine[i][j] ? '@' : 'X';
      } else if (visited[i][j]) {
        ch = is_mine[i][j] ? 'X' : static_cast<char>('0' + adj[i][j]);
      } else {
        ch = '?';
      }
      std::cout << ch;
    }
    std::cout << std::endl;
  }
}

#endif
