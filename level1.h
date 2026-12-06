#ifndef LEVEL1_H
#define LEVEL1_H
#include <iostream>
#include <fstream>
using namespace std;

char** allocate_map(int rows, int cols)
{ char** grid = new char*[rows];
  for (int i = 0; i < rows; i++)
  { grid[i] = new char[cols];
    for (int j = 0; j < cols; j++)
      grid[i][j] = ' ';
     }
    return grid;
}

float** allocate_fragile_timers(int rows, int cols)
{ float** timers = new float*[rows];
  for (int i = 0; i < rows; i++)
    { timers[i] = new float[cols];
      for (int j = 0; j < cols; j++)
       timers[i][j] = 0.0f;
      }
    return timers;
}

void read_stage_file(const char filename[], char** grid, int rows, int cols)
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

void free_map(char** grid, int rows)
{  for (int i = 0; i < rows; i++)
     delete[] grid[i];
   delete[] grid;
}

void free_fragile_timers(float** timers, int rows)
{ for (int i = 0; i < rows; i++)
    delete[] timers[i];
 delete[] timers;
}

#endif

