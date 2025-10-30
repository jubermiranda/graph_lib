#include <gtest/gtest.h>

#include "template.h"

// basic test example
TEST(SampleTest, AssertionTrue) {
    ASSERT_TRUE(true);
}

// Fixture test
class SampleTestFixture : public ::testing::Test {
protected:
    void SetUp() override {
        // Código para rodar antes de cada teste
    }

    void TearDown() override {
        // Código para rodar após cada teste
    }
};

TEST_F(SampleTestFixture, ExampleTest) {
    ASSERT_EQ(1, 1);
}
