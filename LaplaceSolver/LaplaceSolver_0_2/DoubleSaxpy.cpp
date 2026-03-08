#include "DoubleSaxpy.h"

void DoubleSaxpy(float (&x)[XDIM][YDIM][ZDIM], float (&y)[XDIM][YDIM][ZDIM],
    float (&z)[XDIM][YDIM][ZDIM],
    const float alpha, const float beta)
{

#pragma omp parallel for 
    for (int i = 1; i < XDIM-1; i++)
    for (int j = 1; j < YDIM-1; j++)
    for (int k = 1; k < ZDIM-1; k++)
    {
        float x_val = x[i][j][k]; 
        y[i][j][k] = x_val * alpha + y[i][j][k];
        x[i][j][k] = x_val * beta + z[i][j][k];
    }
}
