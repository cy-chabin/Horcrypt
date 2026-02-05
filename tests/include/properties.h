#ifndef PROPERTIES_H
#define PROPERTIES_H


#include <μconfig.h>
#include <τconfig.h>


namespace AlgebraTesting
{
    using namespace Algebra::Internals::Types;

    template <typename G, group_size_t N,
            typename Op, typename Inv_Op>
    void is_abelian_group(const std::array<G, N>& group_elts, G neut)
    {
        Op op{};
        Inv_Op inv{};
        for (const auto& elt : group_elts)
        {
            EXPECT_EQ(op(elt, neut), elt);              // neutrality
            EXPECT_EQ(op(elt, inv(neut, elt)), neut);   // inverse
            for (const auto& elt2 : group_elts)
            {
                EXPECT_EQ(op(elt,elt2), op(elt2,elt));  // commutativity
                for (const auto& elt3 : group_elts)
                    EXPECT_EQ(op(op(elt,elt2),elt3),
                              op(elt,op(elt2,elt3)));   // associativity
            }
        }
    }

    template <typename k, group_size_t N>
    void distributivity(const std::array<k, N>& field_elts)
    {
        for (const auto& elt : field_elts)
            for (const auto& elt2 : field_elts)
                for (const auto& elt3 : field_elts)
                    EXPECT_EQ(elt * (elt2+elt3),
                            elt*elt2 + elt*elt3);
    }


    //  Defining names for operator+= and the like

    #define PROPERTIES_DEFINE_OPERATOR_WRAPPER(name, op)          \
        struct name                                               \
        {                                                         \
            template <typename T>                                 \
            constexpr T& operator()(T& lhs, const T& rhs)         \
                { return lhs op rhs; }                            \
        }

    PROPERTIES_DEFINE_OPERATOR_WRAPPER(plus_equal, +=);
    PROPERTIES_DEFINE_OPERATOR_WRAPPER(minus_equal, -=);
    PROPERTIES_DEFINE_OPERATOR_WRAPPER(multiplies_equal, *=);
    PROPERTIES_DEFINE_OPERATOR_WRAPPER(divides_equal, /=);

    #undef PROPERTIES_DEFINE_OPERATOR_WRAPPER


    template <typename k, group_size_t L, group_size_t R,
            typename Op, typename Op_Eq>
    void op_equal_concordance(const std::array<k, L>& left_elts,
                            const std::array<k, R>& right_elts)
    {
        Op op{};
        Op_Eq op_eq{};
        for (auto elt : left_elts)
        {   
            for (const auto& elt2 : right_elts)
            {
                k result{op(elt, elt2)};
                op_eq(elt, elt2);
                EXPECT_EQ(result, elt);
            }
        }
    }

    template <typename G, group_size_t L, group_size_t R,
            typename Op, typename Inv_Op>
    void inv_op_concordance(const std::array<G, L>& left_elts,
                            const std::array<G, R>& right_elts,
                            G neut)
    {
        Op op{};
        Inv_Op inv{};
        for (const auto& elt : left_elts)
            for (const auto& elt2 : right_elts)
                EXPECT_EQ(inv(elt, elt2),
                        op(elt, inv(neut, elt2)));
    }

    template <typename G, group_size_t N,
            typename Op, typename Un>
    void unary_op_concordance(std::array<G, N> group_elts, G neut)
    {
        Op op{};
        Un un{};
        for (const auto& elt : group_elts)
            EXPECT_EQ(un(elt), op(neut, elt));
    }
}


#endif
