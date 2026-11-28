#include <gtest/gtest.h>
#include <nlohmann/json.hpp>
#include "application.hpp"

TEST(ApplicationTest, Addition) 
{
    const char* argv[] = {"app", "{\"firstValue\": 5, \"secondValue\": 2, \"operation\": \"+\"}"};

    calculator::Application app;

    EXPECT_NO_THROW
    ({
        int result = app.run(2, const_cast<char**>(argv));
        EXPECT_EQ(result, 0);
    });
}

TEST(ApplicationTest, Factorial)
{
    const char* argv[] = {"app", "{\"firstValue\": 5, \"operation\": \"!\"}"};

    calculator::Application app;

    EXPECT_NO_THROW
    ({
        int result = app.run(2, const_cast<char**>(argv));
        EXPECT_EQ(result, 0);
    });
}

TEST(ApplicationTest, DivisionByZero)
{
    const char* argv[] = {"app", "{\"firstValue\": 5, \"secondValue\": 0, \"operation\": \"/\"}"};

    calculator::Application app;

    EXPECT_THROW(app.run(2, const_cast<char**>(argv)), std::domain_error);
}

TEST(ApplicationTest, NegativeFactorial)
{
    const char* argv[] = {"app", "{\"firstValue\": -5, \"operation\": \"!\"}"};

    calculator::Application app;
    EXPECT_THROW(app.run(2, const_cast<char**>(argv)), std::invalid_argument);
}

TEST(ApplicationTest, NoArguments)
{
    calculator::Application app;

    EXPECT_THROW(app.run(1, nullptr), std::invalid_argument);
}

TEST(ApplicationTest, InvalidJson)
{
    const char* argv[] = {"app", "not a json string"};

    calculator::Application app;

    EXPECT_THROW(app.run(2, const_cast<char**>(argv)), nlohmann::json::parse_error);
}

TEST(ApplicationTest, HelpCheck)
{
    const char* argv[] = {"app", "--help"};

    calculator::Application app;

    EXPECT_NO_THROW
    ({
        int result = app.run(2, const_cast<char**>(argv));
        EXPECT_EQ(result, 0);
    });
}