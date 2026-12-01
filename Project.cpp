#include <iostream>
#include <iomanip>
#include <vector>
#include <SDL3/SDL.h> 
#include <windows.h>
using namespace std;
int int_input(int max, int min); // add max number input

class GOL
{
public:
  const static int ROWS = 31;
  const static int COLS = 51;

  bool field[ROWS][COLS]; // = {0}; // create 2d array
  // bool field[ROWS][COLS];// = {0}; // create 2d array

  void display_field(int frame);
  bool update_field();
  void display_field_H(int frame);
  bool update_field_H();
  void init_sample(int preset, int x, int y);
  void init_random();
  void display_SDL(SDL_Renderer* renderer);
  void display_SDLH(SDL_Renderer* renderer);
  // void Demo();
  int sumof(int r, int s);
  int sumof_H(int r, int s);
  bool check(int A) // tried casting the bools to bools but they Really wanted to be ints, so we have this
  {
    if (A == 0)
    {
      return 0;
    }
    else
    {
      return 1;
    }
  }
};

int GOL::sumof(int r, int s)
{
  int sum = 0;

  if (r > 0)
  {
    sum = sum + check(field[r - 1][s]);
    if (s > 0)
    {
      sum = sum + check(field[r - 1][s - 1]);
    }
    if (s < COLS)
    {
      sum = sum + check(field[r - 1][s + 1]);
    }
  }

  if (s > 0)
  {
    sum = sum + check(field[r][s - 1]);
  }
  if (s < COLS)
  {
    sum = sum + check(field[r][s + 1]);
  }

  if (r < ROWS)
  {
    sum = sum + check(field[r + 1][s]);
    if (s > 0)
    {
      sum = sum + check(field[r + 1][s - 1]);
    }
    if (s <= COLS)
    {
      sum = sum + check(field[r + 1][s + 1]);
    }
  }
  return sum;
}

void GOL::init_random()
{
  for (int r = 0; r < ROWS; r++)
  {
    // cout << "Row "<<  setw(2) << right << r + 1 << "    "; // row numbers
    for (int s = 0; s < COLS; s++)
    {
      field[r][s] = (rand() % 3 ? 0 : 1);
    }
  }
}

void GOL::init_sample(int preset, int x, int y)
{

  int locx = x;
  int locy = y;
  switch (preset)
  {
  case 0: /// Clear board
    for (int r = 0; r < ROWS; r++)
    {
      for (int s = 0; s < COLS; s++)
      {
        field[r][s] = 0;
      }
    }

    break;

  case 1: // 2x2
  {

    field[locy][locx] = 1;
    field[locy + 1][locx] = 1;
    field[locy][locx + 1] = 1;
    field[locy + 1][locx + 1] = 1;
    break;
  }
  case 2: // beehive
  {

    field[locy][locx] = 1;
    field[locy + 1][locx] = 1;
    field[locy - 1][locx + 1] = 1;
    field[locy + 2][locx + 1] = 1;
    field[locy][locx + 2] = 1;
    field[locy + 1][locx + 2] = 1;
    break;
  }
  case 3: // loaf
  {

    field[locy][locx] = 1;
    field[locy][locx + 1] = 1;

    field[locy + 1][locx - 1] = 1;
    field[locy + 1][locx + 2] = 1;

    field[locy + 2][locx] = 1;
    field[locy + 2][locx + 2] = 1;

    field[locy + 3][locx + 1] = 1;

    break;
  }
  case 4: // boat
  {

    field[locy][locx] = 1;
    field[locy][locx + 1] = 1;
    field[locy + 1][locx] = 1;
    field[locy + 1][locx + 2] = 1;
    field[locy + 2][locx + 1] = 1;
    break;
  }
  case 5: // tub
  {

    field[locy][locx + 1] = 1;
    field[locy + 1][locx] = 1;
    field[locy + 1][locx + 2] = 1;
    field[locy + 2][locx + 1] = 1;
    break;
  }
    //////                   OSCILLATORS
  case 7: // blinker

    field[locy - 1][locx] = 1;
    field[locy][locx] = 1;
    field[locy + 1][locx] = 1;
    break;

  case 8: // TOAD
  {
    field[locy][locx] = 1;
    field[locy][locx + 1] = 1;
    field[locy][locx + 2] = 1;

    field[locy + 1][locx - 1] = 1;
    field[locy + 1][locx] = 1;
    field[locy + 1][locx + 1] = 1;
    break;
  }

  case 9: // beacon
  {
    field[locy][locx] = 1;
    field[locy][locx + 1] = 1;

    field[locy + 1][locx] = 1;

    field[locy + 2][locx + 3] = 1;

    field[locy + 3][locx + 2] = 1;
    field[locy + 3][locx + 3] = 1;
    break;
  }
  case 10: // Pulsar

  {
    field[locy][locx + 2] = 1;
    field[locy][locx + 3] = 1;
    field[locy][locx + 4] = 1;
    field[locy][locx + 8] = 1;
    field[locy][locx + 9] = 1;
    field[locy][locx + 10] = 1;

    field[locy + 2][locx] = 1;
    field[locy + 2][locx + 5] = 1;
    field[locy + 2][locx + 7] = 1;
    field[locy + 2][locx + 12] = 1;

    field[locy + 3][locx] = 1;
    field[locy + 3][locx + 5] = 1;
    field[locy + 3][locx + 7] = 1;
    field[locy + 3][locx + 12] = 1;

    field[locy + 4][locx] = 1;
    field[locy + 4][locx + 5] = 1;
    field[locy + 4][locx + 7] = 1;
    field[locy + 4][locx + 12] = 1;

    field[locy + 5][locx + 2] = 1;
    field[locy + 5][locx + 3] = 1;
    field[locy + 5][locx + 4] = 1;
    field[locy + 5][locx + 8] = 1;
    field[locy + 5][locx + 9] = 1;
    field[locy + 5][locx + 10] = 1;

    field[locy + 7][locx + 2] = 1;
    field[locy + 7][locx + 3] = 1;
    field[locy + 7][locx + 4] = 1;
    field[locy + 7][locx + 8] = 1;
    field[locy + 7][locx + 9] = 1;
    field[locy + 7][locx + 10] = 1;

    field[locy + 8][locx] = 1;
    field[locy + 8][locx + 5] = 1;
    field[locy + 8][locx + 7] = 1;
    field[locy + 8][locx + 12] = 1;

    field[locy + 9][locx] = 1;
    field[locy + 9][locx + 5] = 1;
    field[locy + 9][locx + 7] = 1;
    field[locy + 9][locx + 12] = 1;

    field[locy + 10][locx] = 1;
    field[locy + 10][locx + 5] = 1;
    field[locy + 10][locx + 7] = 1;
    field[locy + 10][locx + 12] = 1;

    field[locy + 12][locx + 2] = 1;
    field[locy + 12][locx + 3] = 1;
    field[locy + 12][locx + 4] = 1;
    field[locy + 12][locx + 8] = 1;
    field[locy + 12][locx + 9] = 1;
    field[locy + 12][locx + 10] = 1;
    break;
  }

  case 11: // penta decatalon
  {
    field[locy][locx + 1] = 1;

    field[locy + 1][locx + 1] = 1;

    field[locy + 2][locx] = 1;
    field[locy + 2][locx + 2] = 1;

    field[locy + 3][locx + 1] = 1;
    field[locy + 4][locx + 1] = 1;
    field[locy + 5][locx + 1] = 1;
    field[locy + 6][locx + 1] = 1;

    field[locy + 7][locx] = 1;
    field[locy + 7][locx + 2] = 1;

    field[locy + 8][locx + 1] = 1;
    field[locy + 9][locx + 1] = 1;
    break;
  }

  case 13: // glider
           //  insert glider
  {
    field[locy - 1][locx - 1] = 1;
    field[locy - 1][locx + 1] = 1;
    field[locy][locx] = 1;
    field[locy][locx + 1] = 1;
    field[locy + 1][locx] = 1;
    break;
  }

  case 14: // light weight space ship
  {

    field[locy][locx + 1] = 1;
    field[locy][locx + 2] = 1;
    field[locy][locx + 3] = 1;
    field[locy][locx + 4] = 1;

    field[locy + 1][locx] = 1;
    field[locy + 1][locx + 4] = 1;

    field[locy + 2][locx + 4] = 1;

    field[locy + 3][locx] = 1;
    field[locy + 3][locx + 3] = 1;
    break;
  }

  case 15: // med. spaceship

  {
    field[locy][locx + 1] = 1;
    field[locy][locx + 2] = 1;
    field[locy][locx + 3] = 1;
    field[locy][locx + 4] = 1;
    field[locy][locx + 5] = 1;

    field[locy + 1][locx] = 1;
    field[locy + 1][locx + 5] = 1;

    field[locy + 2][locx + 5] = 1;

    field[locy + 3][locx] = 1;
    field[locy + 3][locx + 4] = 1;

    field[locy + 4][locx + 2] = 1;
    break;
  }

  case 16: // hvy. spaceship

  {
    field[locy][locx + 1] = 1;
    field[locy][locx + 2] = 1;
    field[locy][locx + 3] = 1;
    field[locy][locx + 4] = 1;
    field[locy][locx + 5] = 1;
    field[locy][locx + 6] = 1;

    field[locy + 1][locx] = 1;
    field[locy + 1][locx + 6] = 1;

    field[locy + 2][locx + 6] = 1;

    field[locy + 3][locx] = 1;
    field[locy + 3][locx + 5] = 1;

    field[locy + 4][locx + 2] = 1;
    field[locy + 4][locx + 3] = 1;
    break;
  }
  }
}

void GOL::display_field(int frame)
{
  cout << "Generation: " << frame << endl;
  for (int r = 0; r < ROWS; r++)
  {

    for (int s = 0; s < COLS; s++)
    {
      cout << (field[r][s] ? "O" : ".");
    }
    cout << endl;
  }
}

bool GOL::update_field()
{
  bool temp[ROWS][COLS];
  int sum = 0;
  int total = 0;
  for (int r = 0; r < ROWS; r++)
  {
    // cout << "Row "<<  setw(2) << right << r + 1 << "    "; // row numbers
    for (int s = 0; s < COLS; s++)
    {
      // sumof(r,s)
      sum = sumof(r, s);
      total = total + sum;

      // cout<<sum <<"="<< check(field[r - 1][s - 1]) << check(field[r][s - 1]) << check(field[r + 1][s - 1] )<<check( field[r][s - 1]) << check(field[r][s + 1] )<< check(field[r + 1][s - 1]) << check(field[r + 1][s]) << check(field[r + 1][s + 1])<<endl;

      if (sum == 3)
      {
        temp[r][s] = 1;
      }
      else if (sum == 2 && field[r][s])
      {
        temp[r][s] = 1;
      }
      else
      {
        temp[r][s] = 0;
      }
      // cout << (field[r][s] ? "O" : ".");
    }
  }

  int stale = 1;
  for (int r = 0; r < ROWS; r++)
  {
    for (int s = 0; s < COLS; s++)
    {
      if (!(field[r][s] == temp[r][s]))
      {
        stale = 0;
      }
    }
  }
  // cout<<stale;

  for (int r = 0; r < ROWS; r++)
  {
    for (int s = 0; s < COLS; s++)
    {
      field[r][s] = temp[r][s];
    }
  }

  // cout<<total;
  return stale;
}

int GOL::sumof_H(int r, int s)
{
  int sum = 0;

  if (s > 0)
    sum += field[r][s - 1];
  if (s < COLS - 1)
    sum += field[r][s + 1];
  if (r > 0)
  {
    if (r % 2 == 0)
    {
      if (s > 0)
        sum += field[r - 1][s - 1];

      sum += field[r - 1][s];
    }
    else
    {
      sum += field[r - 1][s];

      if (s < COLS - 1)
        sum += field[r - 1][s + 1];
    }
  }

  if (r < ROWS - 1)
  {
    if (r % 2 == 0)
    {
      if (s > 0)
        sum += field[r + 1][s - 1];

      sum += field[r + 1][s];
    }
    else
    {
      sum += field[r + 1][s];

      if (s < COLS - 1)
        sum += field[r + 1][s + 1];
    }
  }

  return sum;
}

void GOL::display_field_H(int frame)
{
  cout << "Generation: " << frame << endl;
  for (int r = 0; r < ROWS; r++)
  {
    if (r % 2 == 1)
      cout << " ";

    for (int s = 0; s < COLS; s++)
    {
      cout << (field[r][s] ? "O" : ".") << " ";
    }
    cout << endl;
  }
}

bool GOL::update_field_H()
{
  bool temp[ROWS][COLS];
  int sum = 0;
  int total = 0;
  for (int r = 0; r < ROWS; r++)
  {
    for (int s = 0; s < COLS; s++)
    {
      sum = sumof_H(r, s);
      total = total + sum;

      if (sum == 3)
      {
        temp[r][s] = 1;
      }
      else if (sum == 2 && field[r][s])
      {
        temp[r][s] = 1;
      }
      else
      {
        temp[r][s] = 0;
      }
    }
  }

  int stale = 1;
  for (int r = 0; r < ROWS; r++)
  {
    for (int s = 0; s < COLS; s++)
    {
      if (!(field[r][s] == temp[r][s]))
      {
        stale = 0;
      }
    }
  }

  for (int r = 0; r < ROWS; r++)
  {
    for (int s = 0; s < COLS; s++)
    {
      field[r][s] = temp[r][s];
    }
  }

  return stale;
}

void GOL::display_SDL(SDL_Renderer* renderer)
{
  const int size = 40;
  SDL_SetRenderDrawColor(renderer, 0, 0, 0, 255);
  SDL_RenderClear(renderer);

  for (int r = 0; r < ROWS; r++)
  {
    for (int s = 0; s < COLS; s++)
    {
      SDL_FRect cell;
      cell.x = s * size;
      cell.y = r * size;
      cell.w = size - 1;
      cell.h = size - 1;

      if (field[r][s])
      {
        SDL_SetRenderDrawColor(renderer, 255, 255,255, 255);
      }
      else
      {
        SDL_SetRenderDrawColor(renderer, 40, 40, 40, 255);
      }
      SDL_RenderFillRect(renderer, &cell);
    }
   }
  SDL_RenderPresent(renderer);
}

void GOL::display_SDLH(SDL_Renderer* renderer)
{
  const float rad = 22.5f;
  const float xDistance = 1.732f * rad;
  const float yDistance = 1.5f * rad;

  SDL_SetRenderDrawColor(renderer, 0, 0, 0, 255);
  SDL_RenderClear(renderer);

  for (int r = 0; r < ROWS; r++)
  {
    for (int s = 0; s < COLS; s++)
    {
      float cx = 30 + s * xDistance + (r % 2) * (xDistance / 2);
      float cy = 90 + r * yDistance;
      
      float xOffset[6] = {
        0, 0.866f * rad, 0.866f * rad,
        0, -0.866f * rad, -0.866f * rad
      };
      float yOffset[6] = {
        -rad, -0.5f * rad, 0.5f * rad,
        rad, 0.5f * rad, -0.5f * rad
      };

      int indices[18] = {
        0, 1, 2,
        0, 2, 3,
        0, 3, 4,
        0, 4, 5,
        0, 5, 6,
        0, 6, 1
      };

      SDL_FColor color;
      if (field[r][s])
      {
        color = {1.0f, 1.0f, 1.0f, 1.0f};
      }
      else
      {
        color = {0.15f, 0.15f, 0.15f, 1.0f};
      }

      SDL_Vertex vertices[7];

      vertices[0].position = {cx, cy};
      vertices[0].color = color;
      vertices[0].tex_coord = {0, 0};

      for (int i = 0; i < 6; i++)
      {
        vertices[i + 1].position = {cx + xOffset[i],cy + yOffset[i]};
        vertices[i + 1].color = color;
        vertices[i + 1].tex_coord = {0, 0};
      }
      SDL_RenderGeometry(renderer,nullptr,vertices,7,indices,18
      );
    }
  }

  SDL_RenderPresent(renderer);
}

void runSDL(GOL& game,int format)
{
  if (!SDL_Init(SDL_INIT_VIDEO))
  {
    cout << "Init Error: " << SDL_GetError() << endl;
    return;
  }

  SDL_Window* window = SDL_CreateWindow(
    "Game of Life", 2040, 1240, 0
  );

  if (window == nullptr)
  {
    cout << "Window Error: " << SDL_GetError() << endl;
    SDL_Quit();
    return;
  }

  SDL_Renderer* renderer = SDL_CreateRenderer(window, nullptr);

  if (renderer == nullptr)
  {
    cout << "Renderer Error: " << SDL_GetError() << endl;
    SDL_DestroyWindow(window);
    SDL_Quit();
    return;
  }

  bool running = true;
  SDL_Event event;

  Uint64 lastUpdate = SDL_GetTicks();

  while (running)
  {
    while (SDL_PollEvent(&event))
    {
      if (event.type == SDL_EVENT_QUIT)
      {
        running = false;
      }
    }

    Uint64 currentTime = SDL_GetTicks();

    if (currentTime - lastUpdate >= 400)
    {
      if (format == 2)
      {
        game.update_field_H();
      }
      else
      {
        game.update_field();
      }
      game.update_field();
      lastUpdate = currentTime;
    }

    if (format == 2)
    {
      game.display_SDLH(renderer);
    }
    else
    {
      game.display_SDL(renderer);
    }
    SDL_Delay(10);
  }

  SDL_DestroyRenderer(renderer);
  SDL_DestroyWindow(window);
  SDL_Quit();
}
/*
void GOL::change_filed_size()
{
cout<<"Enter the width you would like (0 to 100)";
ROWS=
}
*/

/////////////////////////////////////////////

int main()
{
  while (1)
  {

  int grid_choice = 0;
  int choice;
  int preset_choice = 0;
  bool receive = 0;
  int delay = 8;
  bool stale = 0; // a stale state is one in which nothing changes in one update
        system("cls");
  cout << "select a grid:\n";
  cout << "1.  square grid (normal game of life) \n2. hex grid\n3. Demo mode\n4. exit\n";
  do
  {

    cin >> grid_choice;
    if (grid_choice == 1 || grid_choice == 2 || grid_choice == 3 || grid_choice == 4)
      receive = 1;
  } while (receive == 0);
  cin.ignore(1);
  switch (grid_choice)
  {
  case 4:   //exit
  {
    return 0;
  }
  case 1:    //rectangular grid
  {
    GOL game;
    receive = 0;

    cout << "select a preset:" << endl;
    cout << "0. Random\n \
STATIC STRUCTURES: \n \
    1.  2x2\n \
    2.  Bee-hive\n \
    3.  Loaf\n \
    4.  Boat\n \
    5.  Tub\n \
    6.  All Statics\n  \
OSCILLATORS\n \
    7.  Blinker\n \
    8.  toad\n \
    9.  Beacon\n \
    10. Pulsar\n \
    11. Penta-Decathlon\n \
    12. All oscillators\n  \
MOVERS\n  \
    13. Glider\n  \
    14. Light Spaceship\n  \
    15. Medium Spaceship\n  \
    16. Heavy Spaceship\n  \
    17. All movers\n  ";

    cin.clear();

    do
    {
      cout << "enter a number:";
      cin >> choice;
      if (choice > -1 && grid_choice < 16)
        receive = 1;
    } while (receive == 0);

    if (choice == 0)
    {
      game.init_sample(0, 0, 0); // clear the field
      game.init_random();
    }
    else if (choice == 6) // a smattering of non-moving fellas
    {
      game.init_sample(0, 0, 0); // clear the field
      game.init_sample(1, 5, 5);
      game.init_sample(2, 5, 15);
      game.init_sample(3, 15, 5);
      game.init_sample(4, 25, 5);
      game.init_sample(5, 25, 15);
    }
    else if (choice == 12) //    assortment of oscilating guys
    {
      game.init_sample(0, 0, 0); // clear the field
      game.init_sample(7, 5, 5);
      game.init_sample(8, 5, 20);
      game.init_sample(9, 30, 20);

      game.init_sample(10, 25, 3);
      game.init_sample(11, 15, 15);
    }
    else if (choice == 17) //    assortment of moving guys
    {
      game.init_sample(0, 0, 0); // clear the field
      game.init_sample(13, 15, 25);
      game.init_sample(14, 5, 2);
      game.init_sample(15, 5, 10);
      game.init_sample(16, 5, 18);
    }
    else

    {

      game.init_sample(0, 0, 0); // clear the field
      game.init_sample(choice, 5, 5);
    }

    runSDL(game, grid_choice);
    break;
  }
  case 2:
  {
    GOL gameH;
    gameH.init_random();
    runSDL(gameH, grid_choice);
    break;
  }
  case 3:
  {
    int stale = 0;
    // square grid
    GOL gameD;
    // random
    gameD.init_random();
    // Run until stale

    // load up presets: stills
    gameD.init_sample(0, 0, 0); // clear the field
    gameD.init_sample(1, 5, 5);
    gameD.init_sample(2, 5, 15);
    gameD.init_sample(3, 15, 5);
    gameD.init_sample(4, 25, 5);
    gameD.init_sample(5, 25, 15);

    for (int i = 0; i < 5; i++)
    {
      cout << "A display of static structures ";
      gameD.display_field(i);

      Sleep(800);
      system("cls");

      stale = gameD.update_field();
    }
    // run 3 frames
    // load uposcillators
    gameD.init_sample(0, 0, 0); // clear the field
    gameD.init_sample(7, 5, 5);
    gameD.init_sample(8, 5, 20);
    gameD.init_sample(9, 30, 20);
    gameD.init_sample(10, 25, 3);
    gameD.init_sample(11, 15, 15);

    // run 5 frames
    for (int i = 0; i < 5; i++)
    {
      cout << "A display of oscillators ";
      gameD.display_field(i);

      Sleep(800);
      system("cls");

      stale = gameD.update_field();
    }

    // load up flyers
    gameD.init_sample(0, 0, 0); // clear the field
    gameD.init_sample(13, 15, 25);
    gameD.init_sample(14, 5, 2);
    gameD.init_sample(15, 5, 10);
    gameD.init_sample(16, 5, 18);
    // run till stale
    stale = 0;

    for (int i = 0; i < 25; i++)
    {

      cout << "A display of movers ";
      gameD.display_field(i);
      Sleep(300);
      system("cls");
      stale = gameD.update_field();

      i++;
    }

    // cls
    //  load up hex field, random
    gameD.init_sample(0, 0, 0);
    gameD.init_random();

    for (int i = 0; i < 55; i++)
    {
      cout << "A display of Hexagon mode";
      gameD.display_field_H(i);
      Sleep(500);
      system("cls");
      gameD.update_field_H();
    }
    gameD.init_random();
    runSDL(gameD, 1);
    gameD.init_random();
    runSDL(gameD, 2);
    //
  }
  default:
    break;
  }
}
}
int int_input(int max = INT_MAX, int min = 0)
{
  string input;

  do
  {
    bool baddata = 0;
    bool negative = 0;

    cin.clear();
    cin.clear();
    getline(cin, input);

    if (char(input[0]) == '-')
    {
      negative = 1;

      input[0] = '0';
    }

    for (char val : input) // loop thru the input
    {
      if (!isdigit(val))
      {
        baddata = 1;
      }
    }

    if (baddata)
    {
      cout << "invalid input: ";
      cout << input << endl;
      cin.clear();
    }
    else if (!((stoi(input) * (negative ? -1 : 1)) > 0 && (stoi(input) * (negative ? -1 : 1)) <= max))
    {
      cout << "invalid input: ";
      cout << input << endl;
      cin.clear();
    }
    else if (!((stoi(input) * (negative ? -1 : 1)) > 0 && (stoi(input) * (negative ? -1 : 1)) >= min))
    {
      cout << "invalid input: ";
      cout << input << endl;
      cin.clear();
    }
    else
    {
      // cout << "You entered the number: " << stoi(input) * (negative ? -1 : 1);

      return stoi(input);
    }
  } while (1);

  return 0;
}
