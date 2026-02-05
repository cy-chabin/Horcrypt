#include <algebra.h>
#include <τconfig.h>
#include <properties.h>

using namespace Algebra::Internals::Polynomials;
using namespace Algebra::Internals::Fields;  // TODO: use a public API for Fields and Pow
using namespace Algebra::Internals::Pow;     // instead of Algebra::Internals
using namespace AlgebraTesting;


namespace
{
    template <typename k, group_size_t N, dim_size_t d>
    void checking_pol_cardinal()
    {
        EXPECT_EQ((Pol_elts<k, N, d>.size()), pow(N,d));
        for (group_size_t i {}; i < Pol_elts<k, N, d>.size(); ++i)
            for (group_size_t j {}; j < i; ++j)
                EXPECT_NE((Pol_elts<k, N, d>[i]),
                          (Pol_elts<k, N, d>[j]));
    }

    template <typename k, group_size_t N, dim_size_t... Is>
    void checking_all_pol_cardinals(
        std::integer_sequence<dim_size_t, Is...>)
    {
        (checking_pol_cardinal<k, N, Is>(), ...);
    }

    template <typename k, group_size_t N, dim_size_t d>
    void pol_is_abelian_group()
    {
        is_abelian_group <Pol<k, d>, pow(N, d),
            std::plus<Pol<k, d>>, std::minus<Pol<k, d>>>
            (Pol_elts<k, N, d>, Pol<k, d>{});
    }

    template <typename k, group_size_t N, dim_size_t... Is>
    void pol_are_abelian_groups(
        std::integer_sequence<dim_size_t, Is...>)
    {
        (pol_is_abelian_group<k, N, Is>(), ...);
    }
}


TEST(PolTest, Has_N_Pow_D_Elements)
{
    checking_all_pol_cardinals<𝔽₄, 4>(
        std::make_integer_sequence<dim_size_t,
        TestCfg::max_dim_tested+1>{}
    );
}


// TODO: rewrite the two following tests

TEST(PolTest, Constructor)
{
    Pol<𝔽₄, 3> p {{𝔽₄{1}, α<𝔽₄>, α<𝔽₄>+1}};
    EXPECT_EQ(p.deg(), 2);
}

TEST(PolTest, Addition)
{
    Pol<𝔽₄, 2> p1 {{𝔽₄{1}, α<𝔽₄>}};
    Pol<𝔽₄, 2> p2 {{𝔽₄{0}, 𝔽₄{1}}};
    Pol<𝔽₄, 2> expected {{𝔽₄{1}, α<𝔽₄>+1}};
    EXPECT_EQ(p1 + p2, expected);
}


TEST(PolTest, Are_Groups)
{
    pol_are_abelian_groups<𝔽₄, 4>(
        std::make_integer_sequence<dim_size_t,
        TestCfg::max_dim_tested+1>{}
    );
}


// TODO: write tests for multiplication,
// polynomial eval, lagrange, ...

TEST(PolTest, Eval_And_Lagrange)
{
    EXPECT_EQ((lagrange<𝔽₄, 2>(std::array<𝔽₄, 2>{{1, α<𝔽₄>}},
                               std::array<𝔽₄, 2>{{1, α<𝔽₄>}})),
              (𝑥<𝔽₄, 2>));
    EXPECT_EQ((lagrange<𝔽₄, 2>(std::array<𝔽₄, 2>{{1, α<𝔽₄>}},
                               std::array<𝔽₄, 2>{{α<𝔽₄>, 1}}))(1),
              α<𝔽₄>);
}



// template <typename k, group_size_t N, dim_size_t d>
// void lagrange_and_eval_reciprocity()
// {
//     for (const auto& pol : Pol_elts<k, N, d>)
//         for (const auto& )
//         EXPECT_EQ()
// }
