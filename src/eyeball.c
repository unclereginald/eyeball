#include <ncurses.h>
#include <stdio.h>
#include <stdlib.h>
#include <dirent.h>

struct dirent **entries;

int
main() {
  int n, ni, y, x, hwy, hwx, index, k;
  n = scandir("/", &entries, NULL, alphasort);
  if (n < 0) { perror("scandir"); }
  initscr();
  noecho();
  cbreak();
  keypad(stdscr, TRUE);
  curs_set(1);
  if (!(has_colors())) {
    endwin();
    fprintf(stdout, "Your terminal doesn't support colors.\n");
    return 1;
  }
  start_color();
  init_pair(1, COLOR_WHITE, COLOR_BLUE);
  init_pair(2, COLOR_BLUE, COLOR_WHITE);
  index = 0;
  while (1) {
    attron(COLOR_PAIR(1));
    getmaxyx(stdscr, y, x);
    hwy = (int)(y * 0.5);
    hwx = (int)(x * 0.5) - 6;
    mvwprintw(stdscr, hwy, hwx, "Hello world!");
    for (ni = 0; ni < n && ni < y; ni++) {
      if (ni == index) { attroff(COLOR_PAIR(1)); attron(COLOR_PAIR(2)); }
      mvwprintw(stdscr, ni, 2, "%s", entries[ni]->d_name);
      if (ni == index) { attroff(COLOR_PAIR(2)); attron(COLOR_PAIR(1)); }
    }
    refresh();

    attroff(COLOR_PAIR(1));
    k = getch();
    switch (k) {
      case KEY_UP:
        index--;
        break;
      case KEY_DOWN:
        index++;
        break;
      case 'q':
      case 27 /* Escape */:
        goto escape;
    }
  }
escape:
  endwin();
  for (ni = 0; ni < n && ni < y; ni++) {
    free(entries[ni]);
  }
  free(entries);
  return 0;
}
