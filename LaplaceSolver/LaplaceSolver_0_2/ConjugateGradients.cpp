#include "Laplacian.h"
#include "LaplacianInnerProduct.h"
#include "SaxpyNorm.h"
#include "DoubleSaxpy.h"
#include "Parameters.h"
#include "PointwiseOps.h"
#include "Reductions.h"
#include "Utilities.h"
#include "Timer.h"

#include <iostream>

extern Timer LaplacianTimer;
extern Timer LaplacianInnerProductTimer;
extern Timer SaxpyTimer;
extern Timer DoubleSaxpyTimer;
extern Timer SaxpyNormTimer;
extern Timer NormTimer;
extern Timer CopyTimer;
extern Timer InnerProductTimer;
extern Timer InnerProductTimer2;

void ConjugateGradients(
    float (&x)[XDIM][YDIM][ZDIM],
    const float (&f)[XDIM][YDIM][ZDIM],
    float (&p)[XDIM][YDIM][ZDIM],
    float (&r)[XDIM][YDIM][ZDIM],
    float (&z)[XDIM][YDIM][ZDIM],
    const bool writeIterations)
{
    // Algorithm : Line 2
    LaplacianTimer.Start();
    ComputeLaplacian(x, z);
    LaplacianTimer.Stop("Pre Iteration Laplace: ");
    LaplacianTimer.Reset();

    SaxpyTimer.Start();
    Saxpy(z, f, r, -1);
    SaxpyTimer.Stop("Pre Iteration Saxpy: ");
    SaxpyTimer.Reset();

    NormTimer.Start();
    float nu = Norm(r);
    NormTimer.Stop("Pre Iteration Norm: ");
    NormTimer.Reset();

    // Algorithm : Line 3
    if (nu < nuMax) return;
        
    // Algorithm : Line 4
    CopyTimer.Start();
    Copy(r, p);
    CopyTimer.Stop("Pre Iteraion Copy: ");
    CopyTimer.Reset();

    InnerProductTimer.Start();
    float rho=InnerProduct(p, r);
    InnerProductTimer.Stop("Pre Iteraion InnerProduct: ");
    InnerProductTimer.Reset();
        
    // Beginning of loop from Line 5
    for(int k=0;;k++)
    {
        std::cout << "Residual norm (nu) after " << k << " iterations = " << nu << std::endl;

        // Algorithm : Line 6
        LaplacianInnerProductTimer.Restart();
        float sigma = LaplacianInnerProduct(p, z);
        LaplacianInnerProductTimer.Pause();

        // Algorithm : Line 7
        float alpha=rho/sigma;

        // Algorithm : Line 8
        SaxpyNormTimer.Restart();
        nu = SaxpyNorm(z, r, -alpha);
        SaxpyNormTimer.Pause();

        // Algorithm : Lines 9-12
        if (nu < nuMax || k == kMax) {
            SaxpyTimer.Restart();
            Saxpy(p, x, x, alpha);
            SaxpyTimer.Pause();

            std::cout << "Conjugate Gradients terminated after " << k << " iterations; residual norm (nu) = " << nu << std::endl;
            if (writeIterations) WriteAsImage("x", x, k, 0, 127);
            LaplacianInnerProductTimer.Print("Laplacian Inner Product (Joint Kernel for Line 6): ");
            SaxpyTimer.Print("Saxpy: ");
            SaxpyNormTimer.Print("Saxpy Norm (Joint Kernel for Line 8): ");
            DoubleSaxpyTimer.Print("Double Saxpy (Joint Kernel for Line 16): ");
            InnerProductTimer.Print("InnerProduct: ");
            return;
        }
            
        // Algorithm : Line 13
        InnerProductTimer.Restart();
        float rho_new = InnerProduct(r, r);
        InnerProductTimer.Pause();

        // Algorithm : Line 14
        float beta = rho_new/rho;

        // Algorithm : Line 15
        rho=rho_new;

        // Algorithm : Line 16
        DoubleSaxpyTimer.Restart();
        DoubleSaxpy(p, x, r, alpha, beta);
        DoubleSaxpyTimer.Pause();

        if (writeIterations) WriteAsImage("x", x, k, 0, 127);
    }

}
