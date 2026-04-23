#ifndef CLIENT_H
#define CLIENT_H

#include <iostream>

extern int rows;         // The count of rows of the game map.
extern int columns;      // The count of columns of the game map.
extern int total_mines;  // The count of mines of the game map.

void Execute(int r, int c, int type);

static char view[35][35];

static inline bool inb(int r, int c) { return r >= 0 && r < rows && c >= 0 && c < columns; }

void InitGame() {
  for (int i = 0; i < rows; ++i) for (int j = 0; j < columns; ++j) view[i][j] = '?';
  int first_row, first_column;
  std::cin >> first_row >> first_column;
  Execute(first_row, first_column, 0);
}

void ReadMap() {
  for (int i = 0; i < rows; ++i) {
    for (int j = 0; j < columns; ++j) {
      char ch;
      std::cin >> ch;
      view[i][j] = ch;
    }
  }
}

void Decide() {
  // Rule A: mark when (marked + unknown) == number
  for (int r = 0; r < rows; ++r) {
    for (int c = 0; c < columns; ++c) {
      if (view[r][c] >= '0' && view[r][c] <= '8') {
        int need = view[r][c] - '0';
        int marked = 0, unknown = 0; int ur = -1, uc = -1;
        for (int dr = -1; dr <= 1; ++dr) {
          for (int dc = -1; dc <= 1; ++dc) {
            if (dr == 0 && dc == 0) continue;
            int nr = r + dr, nc = c + dc; if (!inb(nr, nc)) continue;
            if (view[nr][nc] == '@') marked++;
            else if (view[nr][nc] == '?') { unknown++; ur = nr; uc = nc; }
          }
        }
        if (unknown > 0 && marked + unknown == need) { Execute(ur, uc, 1); return; }
      }
    }
  }
  // Rule B: auto-explore when marked == number
  for (int r = 0; r < rows; ++r) {
    for (int c = 0; c < columns; ++c) {
      if (view[r][c] >= '0' && view[r][c] <= '8') {
        int need = view[r][c] - '0';
        int marked = 0, unknown = 0;
        for (int dr = -1; dr <= 1; ++dr) {
          for (int dc = -1; dc <= 1; ++dc) {
            if (dr == 0 && dc == 0) continue;
            int nr = r + dr, nc = c + dc; if (!inb(nr, nc)) continue;
            if (view[nr][nc] == '@') marked++; else if (view[nr][nc] == '?') unknown++;
          }
        }
        if (unknown > 0 && marked == need) { Execute(r, c, 2); return; }
      }
    }
  }
  // Fallback: visit first unknown
  for (int r = 0; r < rows; ++r) for (int c = 0; c < columns; ++c) if (view[r][c] == '?') { Execute(r, c, 0); return; }
}

#endif
