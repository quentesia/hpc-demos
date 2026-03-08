#include "LaplacianInnerProduct.h"

float LaplacianInnerProduct(const float (&u)[XDIM][YDIM][ZDIM], float (&Lu)[XDIM][YDIM][ZDIM])
{   

    double result = 0.;

#pragma omp parallel for reduction(+:result)
    for (int i = 1; i < XDIM-1; i++)
    for (int j = 1; j < YDIM-1; j++)
    for (int k = 1; k < ZDIM-1; k++)
    {
        float u_val = u[i][j][k];
        float Lu_val =
            -6 * u_val
            + u[i+1][j][k]
            + u[i-1][j][k]
            + u[i][j+1][k]
            + u[i][j-1][k]
            + u[i][j][k+1]
            + u[i][j][k-1];
            
        Lu[i][j][k] = Lu_val;
        result += (double) u_val * (double) Lu_val;
    }

    return (float) result;
}
