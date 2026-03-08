#pragma once

#include "Parameters.h"

void DoubleSaxpy(float (&x)[XDIM][YDIM][ZDIM], float (&y)[XDIM][YDIM][ZDIM],
    float (&z)[XDIM][YDIM][ZDIM],
    const float alpha, const float beta);
