#include "ConjugateGradients.h"
#include "Timer.h"
#include "Utilities.h"
#include <cstring>

Timer LaplacianInnerProductTimer;
Timer LaplacianTimer;
Timer SaxpyTimer;
Timer DoubleSaxpyTimer;
Timer SaxpyNormTimer;
Timer NormTimer;
Timer CopyTimer;
Timer InnerProductTimer;
Timer ConjugateGradientsTimer;

int main(int argc, char *argv[])
{
    using array_t = float (&) [XDIM][YDIM][ZDIM];

    float *xRaw = new float [XDIM*YDIM*ZDIM];
    float *fRaw = new float [XDIM*YDIM*ZDIM];
    float *pRaw = new float [XDIM*YDIM*ZDIM];
    float *rRaw = new float [XDIM*YDIM*ZDIM];
    float *zRaw = new float [XDIM*YDIM*ZDIM];
    
    array_t x = reinterpret_cast<array_t>(*xRaw);
    array_t f = reinterpret_cast<array_t>(*fRaw);
    array_t p = reinterpret_cast<array_t>(*pRaw);
    array_t r = reinterpret_cast<array_t>(*rRaw);
    array_t z = reinterpret_cast<array_t>(*zRaw);
    
    // Initialization
    {
        Timer timer;
        timer.Start();
        InitializeProblem(x, f);
        timer.Stop("Initialization : ");
    }

    // Call Conjugate Gradients algorithm
    ConjugateGradientsTimer.Start();
    bool writeIterations = (argc > 1 && strcmp(argv[1], "write") == 0);
    ConjugateGradients(x, f, p, r, z, writeIterations);
    ConjugateGradientsTimer.Stop("Entire Conjugate Gradient Process :");
    
    return 0;
}
