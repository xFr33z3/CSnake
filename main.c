#include <stdio.h>
#include <unistd.h>
#include <termios.h>
#include <sys/select.h>
#include <time.h>
#include <stdlib.h>

#define ROWS 11
#define COLS 31
#define SNAKE_LEN ((ROWS-1)*(COLS-1))
#define GRID_SIZE (ROWS*COLS)
#define CLR_SCREEN "\033[3J\033[H\033[2J"
#define TICK_TIME 100000

typedef struct Point{
  int x;
  int y;
} t_point;

t_point fruit_position = {-1,-1};

/* Enable non-input-blocking terminal mode */
void enable_raw_mode(){
  struct termios oldt, newt;
  tcgetattr(STDIN_FILENO, &oldt);
  newt = oldt;
  newt.c_lflag &= ~(ICANON | ECHO);
  tcsetattr(STDIN_FILENO, TCSANOW, &newt);
}

int kbhit(void) {
    struct timeval tv = {0, 0};
    fd_set fds;
    FD_ZERO(&fds);
    FD_SET(STDIN_FILENO, &fds);
    return select(STDIN_FILENO + 1, &fds, NULL, NULL, &tv);
}

/* Util to generate random int */
int random_int(int min, int max) {
    return min + rand() % (max - min + 1);
}

/* Clear the screen */
void clear(){
  printf(CLR_SCREEN);
}

/* Get grid cordinate */
int get_grid_index(char *grid, int x, int y){
  return y*COLS+x;
}

/* Set grid cordinate */
void set_grid_index(char *grid, int x, int y, char type){
  grid[y*COLS+x] = type;
}

/* Create the field borders */
void init_grid(char *grid){
  for(int y = 0; y<ROWS; y++){
    for(int x = 0; x<COLS; x++){
      if(y == 0 || y == ROWS-1 || x == 0 || x == COLS-1){
        set_grid_index(grid, x,y,'@');
      }else{
        set_grid_index(grid,x,y,' ');
      }
    }
  }
}

/* Draw the snake on the field */
int draw_snake(t_point *snake, int x, int y){
  for(int i = 0; i < SNAKE_LEN; i++){
    if(x == snake[i].x && y == snake[i].y){
      printf("*");
      return 1;
    }
  } 
  return 0;
}

/* Generate a random point for the fruit */
t_point generate_fruit_position(){
  int rx = random_int(1, COLS-2);
  int ry = random_int(1, ROWS-2);
  t_point pos = {rx, ry};
  return pos;
}

/* Eating the fruit */
void snake_eating_logic(t_point *snake){
  if (snake[0].x == fruit_position.x && snake[0].y == fruit_position.y){
    fruit_position.x = -1;
    fruit_position.y = -1;
    for (int i = 0; i < SNAKE_LEN; i++){
      if (snake[i].x == -1 || snake[i].y == -1){
        snake[i] = snake[i-1];
        break;
      }
    }
  }
}

/* Hits himself: Game-over */
int snake_hits_himself(t_point *snake){
  for (int i = 1; i < SNAKE_LEN; i++){
    if (snake[0].x == snake[i].x && snake[0].y == snake[i].y){
      return 1;
    }
  }
  return 0;
}

/* Move the snake, change all the points of the snake to their next one */
void move_snake(t_point *snake, int nx, int ny){
  for(int i = SNAKE_LEN-1; i >= 0; i--){
    // DEBUG printf("%d\n", i);
    if(snake[i].x != -1){
      if(i == 0){
        if (nx == 0) nx = COLS-2;
        else if (ny == 0) ny = ROWS-2;
        else if (nx == COLS-1) nx = 1;
        else if (ny == ROWS-1) ny = 1;
        snake[i].x = nx;
        snake[i].y = ny;
      }else{
        snake[i].x = snake[i-1].x;
        snake[i].y = snake[i-1].y;
      }
    }
  }
}

/* Creating the main snake points */
void init_snake(t_point *snake){
  for(int i = 0; i < SNAKE_LEN; i++){
    switch(i){
      case 0:
        snake[i].x = 5;
        snake[i].y = 5;
        break;
      case 1: 
        snake[i].x = 4;
        snake[i].y = 5;
        break;
      default: 
        snake[i].x = -1;
        snake[i].y = -1;
        break;
    }
  }
}

/* Main function used to draw the entire game field */
void display_scene(char *grid, t_point *snake){
  for(int y = 0; y<ROWS; y++){
    for(int x = 0; x<COLS; x++){
      if (draw_snake(snake, x, y) == 0){
        if (fruit_position.x == x && fruit_position.y == y){
          printf("#");
        }else{
          printf("%c", grid[get_grid_index(grid, x,y)]);
        }
      }
    }
    printf("\n");
  }
}

/* Get the keyboard input, returns the snake direction */
void parse_input(int *nx, int *ny){
  if (kbhit()) {
        char c;
        read(STDIN_FILENO, &c, 1);
        if (c == 27) { // ESC
                char seq[2];
                read(STDIN_FILENO, &seq[0], 1);
                read(STDIN_FILENO, &seq[1], 1);

                if (seq[0] == '[') {
                    if (seq[1] == 'A') { // UP
                      if(*ny == 0) *ny = -1; *nx = 0;
                    }
                    if (seq[1] == 'B') { // DOWN
                      if(*ny == 0)  *ny = 1; *nx = 0;
                    }
                    if (seq[1] == 'C') { // RIGHT
                      if(*nx == 0) *nx = 1; *ny = 0;
                    }
                    if (seq[1] == 'D') { // LEFT
                      if(*nx == 0) *nx = -1; *ny = 0;
                    }
                }
            }
    }
}

/* Main game logic */
void ticking(char *grid, t_point *snake){
  int running = 1;
  int nx = 0, ny = 0;
  while(running)
  {
    float tick = TICK_TIME;
    if (ny != 0) tick = TICK_TIME*1.3;
    usleep(tick);
    clear();

    /* If a key is being pressed */
    parse_input(&nx,&ny);

    /* Regenerate fruit position if eaten */
    if (fruit_position.x == -1 || fruit_position.y == -1){
      fruit_position = generate_fruit_position();
    }
    move_snake(snake, snake[0].x+nx,snake[0].y+ny);
    snake_eating_logic(snake);
    display_scene(grid,snake);
    if (nx != 0 || ny != 0) if (snake_hits_himself(snake)) running = 0;
  }
  printf("\nGame over.");
}

void init_game(char *grid, t_point *snake){
  init_snake(snake);
  init_grid(grid);
  clear();
}

int main(void){
  
  srand(time(NULL));
  enable_raw_mode();

  char grid[GRID_SIZE];
  t_point snake[SNAKE_LEN];
  
  init_game(grid,snake); // Initialize game vars
  ticking(grid,snake);  // Start the game loop
  printf("\n");
  return 0;
}
