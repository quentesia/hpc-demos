#pragma once

#include "Parameters.h"


float LaplacianInnerProduct(const float (&u)[XDIM][YDIM][ZDIM], float (&Lu)[XDIM][YDIM][ZDIM]);
