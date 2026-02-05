#include <μconfig.h>
#include <τconfig.h>
#include <power.h>


using namespace Algebra::Internals::Types;
using namespace Algebra::Internals::Pow;


TEST(PowTest, Power_Function)
{
    EXPECT_EQ(pow(static_cast<group_size_t>(6),
                  static_cast<dim_size_t>(5)),
              static_cast<group_size_t>(6*6*6*6*6));

    EXPECT_EQ(pow(static_cast<group_size_t>(6),
                  static_cast<dim_size_t>(0)),
              static_cast<group_size_t>(1));
              
    EXPECT_EQ(pow(static_cast<group_size_t>(0),
                  static_cast<dim_size_t>(5)),
              static_cast<group_size_t>(0));

    EXPECT_EQ(pow(static_cast<group_size_t>(0),
                  static_cast<dim_size_t>(0)),
              static_cast<group_size_t>(1));
}
