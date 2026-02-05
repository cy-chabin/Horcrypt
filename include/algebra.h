#ifndef ALGEBRA_H
#define ALGEBRA_H


#include <fields.h>
#include <polynomials.h>


/*  Re-exporting the public API
    in the Algebra namespace.  */
namespace Algebra
{
    using Internals::lagrange;
    // (to be determined)
}


#endif
