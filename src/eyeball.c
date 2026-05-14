#include <ncurses.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <dirent.h>

struct dirent **entries;

int
updatepwd(const char *loc, char **fp) {
  int n;
  size_t newl;
  char *tmp, *up;
  if (!strncmp(loc, ".", 2*sizeof(char))) {
    n = scandir(*fp, &entries, NULL, alphasort);
    return n;
  }
  if (!strncmp(loc, "..", 2*sizeof(char))) {
    up = strrchr(*fp, '/');
    if (up != NULL && up != *fp) {
      newl = up - *fp;
      tmp = calloc(newl+1, sizeof(char));
      strncpy(tmp, *fp, newl);
    } else {
      tmp = strdup("/");
    }
    n = scandir(tmp, &entries, NULL, alphasort);
    free(*fp);
    *fp = tmp;
    return n;
  }
  newl = strlen(*fp) + strlen(loc) + 2;
  tmp = calloc(newl, sizeof(char));
  snprintf(tmp, newl, "%s/%s", *fp, loc);
  n = scandir(tmp, &entries, NULL, alphasort);
  if (n < 0) { perror("scandir"); } 
  free(*fp);
  *fp = tmp;
  return n;
}

int
main() {
  int n, ni, y, x, hwy, hwx, index, k, q;
  char *pwd;
  pwd = strdup("");
  n = updatepwd("/", &pwd);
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
  q = 0;
  while (!q) {
    erase();
    attron(COLOR_PAIR(1));
    getmaxyx(stdscr, y, x);
    hwy = y-1;
    hwx = (int)(x * 0.75) - 6;
    mvwprintw(stdscr, hwy, hwx, "%s", pwd);
    for (ni = 0; ni < n && ni < y; ni++) {
      if (ni == index) { attroff(COLOR_PAIR(1)); attron(COLOR_PAIR(2)); }
      mvwprintw(stdscr, ni, 2, "%s", entries[ni]->d_name);
      if (ni == index) { attroff(COLOR_PAIR(2)); attron(COLOR_PAIR(1)); }
    }
    refresh();

    attroff(COLOR_PAIR(1));
    k = getch();
    switch (k) {
      case '\n':
        n =updatepwd(entries[index]->d_name, &pwd);
        index = 0;
        break;
      case KEY_UP:
        if (index > 0) { index--; }
        break;
      case KEY_DOWN:
        if (index < n - 1) { index++; }
        break;
      case 'q':
      case 27 /* Escape */:
        q = 1;
        break;
    }
  }
  endwin();
  echo();
  for (ni = 0; ni < n && ni < y; ni++) {
    free(entries[ni]);
  }
  free(entries);
  free(pwd);
  return 0;
}
