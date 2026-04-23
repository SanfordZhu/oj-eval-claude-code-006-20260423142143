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
  // Fallback: probability-based safest guess
  int total_unknown = 0, total_marked = 0;
  for (int i = 0; i < rows; ++i) for (int j = 0; j < columns; ++j) {
    if (view[i][j] == '?') total_unknown++;
    else if (view[i][j] == '@') total_marked++;
  }
  double global_p = total_unknown ? (double)(total_mines - total_marked) / (double)total_unknown : 1.0;
  double best_p = 1e9; int br = -1, bc = -1;
  for (int r = 0; r < rows; ++r) {
    for (int c = 0; c < columns; ++c) if (view[r][c] == '?') {
      double p = 1e9; bool has_num = false;
      for (int dr = -1; dr <= 1; ++dr) for (int dc = -1; dc <= 1; ++dc) {
        if (dr == 0 && dc == 0) continue; int nr = r + dr, nc = c + dc; if (!inb(nr, nc)) continue;
        if (view[nr][nc] >= '0' && view[nr][nc] <= '8') {
          has_num = true;
          int need = view[nr][nc] - '0'; int mk = 0, unk = 0;
          for (int ddr = -1; ddr <= 1; ++ddr) for (int ddc = -1; ddc <= 1; ++ddc) {
            if (ddr == 0 && ddc == 0) continue; int xr = nr + ddr, xc = nc + ddc; if (!inb(xr, xc)) continue;
            if (view[xr][xc] == '@') mk++; else if (view[xr][xc] == '?') unk++;
          }
          int need_left = need - mk; if (need_left < 0) need_left = 0;
          if (unk > 0) {
            double cand = (double)need_left / (double)unk;
            if (cand < p) p = cand;
          }
        }
      }
      if (!has_num) p = global_p;
      if (p < best_p) { best_p = p; br = r; bc = c; }
    }
  }
  if (br != -1) { Execute(br, bc, 0); return; }
}

#endif
