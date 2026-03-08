#include "SaxpyNorm.h"

#include <algorithm>

float SaxpyNorm(const float (&x)[XDIM][YDIM][ZDIM], float (&y)[XDIM][YDIM][ZDIM],
    const float scale)
{
    float result = 0.;

#pragma omp parallel for reduction(max:result)
    for (int i = 1; i < XDIM-1; i++)
    for (int j = 1; j < YDIM-1; j++)
    for (int k = 1; k < ZDIM-1; k++)
    {
        float saxpy_val = x[i][j][k] * scale + y[i][j][k];
        y[i][j][k] = saxpy_val;
        result = std::max(result, std::abs(saxpy_val));
    }

    return result;
}

