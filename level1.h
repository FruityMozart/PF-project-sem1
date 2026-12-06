#ifndef LEVEL1_H
#define LEVEL1_H
#include <iostream>
#include <fstream>
using namespace std;

// Fills the whole map with empty tiles
void clear_map(char grid[][MAP_W], int rows, int cols)
{ for (int i = 0; i < rows; i++)
    for (int j = 0; j < cols; j++)
      grid[i][j] = ' ';
}

// Sets every crumbling-block timer to zero
void reset_fragile_timers(float timers[][MAP_W], int rows, int cols)
{ for (int i = 0; i < rows; i++)
    for (int j = 0; j < cols; j++)
      timers[i][j] = 0.0f;
}

void read_stage_file(const char filename[], char grid[][MAP_W], int rows, int cols)
{ ifstream file(filename);
   if (!file.is_open())
   { cout << "Error: Cannot open " << filename << endl;
     return;
     }

    char line[512];
    for (int i = 0; i < rows; i++)
    { if (file.getline(line, 512))
      { int len = 0;                      
        while (line[len] != '\0')
        len++;
        for (int j = 0; j < cols; j++)
         { if (j < len)
             grid[i][j] = line[j];
           else
             grid[i][j] = ' ';
            }
        }
    }
    file.close();
}


#endif

