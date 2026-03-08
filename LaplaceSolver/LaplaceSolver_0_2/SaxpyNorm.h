#pragma once

#include "Parameters.h"

float SaxpyNorm(const float (&x)[XDIM][YDIM][ZDIM], float (&y)[XDIM][YDIM][ZDIM],
    const float scale);
