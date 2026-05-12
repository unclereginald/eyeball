#include <ncurses.h>
#include <stdio.h>

int
main() {
  int y, x;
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
  attron(COLOR_PAIR(1));
  getmaxyx(stdscr, y, x);
  y = y * 0.5;
  x = (x * 0.5) - 6;
  mvwprintw(stdscr, y, x, "Hello world!");
  mvwprintw(stdscr, 2, 2, "Hello world!");
  refresh();

  attroff(COLOR_PAIR(1));
  getch();
  endwin();
  return 0;
}
