#ifndef CONFIG_TEST_H
#define CONFIG_TEST_H

#include <gtest/gtest.h>
#include <μconfig.h>


#ifdef NDEBUG
    #define EXPECT_REJECTION(statement, exception) \
        EXPECT_THROW(statement, exception)
#else
    #define EXPECT_REJECTION(statement, exception) \
        EXPECT_DEATH(statement, ".*")
#endif


namespace TestCfg
{
    constexpr Algebra::Internals::dim_size_t
        max_dim_tested {3};
}


#endif
