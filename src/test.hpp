#ifndef TEST_HPP
#define TEST_HPP

#include "core/stdio.hpp"

#define TEST(name, func) \
    void test_##name () { \
        stdio::cout() << "------ test_" #name " ------\n"; \
        s32 result = 0; \
        do func while(0); \
        stdio::cout() << "-----------------------------\n"; \
        if (result == 0) { \
            stdio::cdone() << "test_" #name "\n"; \
        } else { \
            stdio::cerr() << "test_" #name "\n"; \
        } \
        stdio::cout() << "-----------------------------\n"; \
    }

#define TEST_REF_ARG &result

// Macro pour vérifier une condition
#define EXPECT_TRUE(condition) \
    if (!(condition)) { \
        stdio::cerr() << "Test failed: " << #condition << " is not true at " << __FILE__ << ":" << __LINE__ << "\n"; \
        result = -1; \
    } else { \
        stdio::cdone() << "Test passed: " << #condition << " is true" << "\n"; \
    }

// Macro pour vérifier si une expression est fausse
#define EXPECT_FALSE(condition) \
    if ((condition)) { \
        stdio::cerr() << "Test failed: " << #condition << " is true at " << __FILE__ << ":" << __LINE__ << "\n"; \
        result = -1; \
    } else { \
        stdio::cdone() << "Test passed: " << #condition << " is false" << "\n"; \
    }

// Macro pour vérifier l'égalité
#define EXPECT_EQ(a, b) \
    if ((a) != (b)) { \
        stdio::cerr() << "Test failed: " << #a << " (" << (a) << ") != " << #b << " (" << (b) << ") at " << __FILE__ << ":" << __LINE__ << "\n"; \
        result = -1; \
    } else { \
        stdio::cdone() << "Test passed: " << #a << " == " << #b << "\n"; \
    }

// Macro pour vérifier l'inégalité
#define EXPECT_NE(a, b) \
    if ((a) == (b)) { \
        stdio::cerr() << "Test failed: " << #a << " (" << (a) << ") == " << #b << " (" << (b) << ") at " << __FILE__ << ":" << __LINE__ << "\n"; \
        result = -1; \
    } else { \
        stdio::cdone() << "Test passed: " << #a << " != " << #b << "\n"; \
    }

#endif


void test_all();