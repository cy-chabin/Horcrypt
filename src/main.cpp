#include <iostream>
#include <algebra.h>

using namespace Algebra::Internals::Fields;
using namespace Algebra::Internals::Polynomials;

int main()
{
    // TODO: move these tests in a test file
    Pol<𝔽₄, 3> y {{1}};
    std::cout << "y: " << y << '\n';
    std::cout << Pol<𝔽₄, 3>{{α<𝔽₄>}} + 𝑥<𝔽₄,3> + 𝑥<𝔽₄,3>*𝑥<𝔽₄,3> << '\n';
    std::cout << 𝑥<𝔽₄,2>(α<𝔽₄>) << '\n';
    std::cout << Pol<𝔽₄, 3>{{1, α<𝔽₄>+1, α<𝔽₄>}}(α<𝔽₄>+1) << '\n';

    return 0;
}
