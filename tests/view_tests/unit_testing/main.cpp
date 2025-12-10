/*
 * Main Test Runner for All View GUI Tests
 */

#include <gtest/gtest.h>
#include <iostream>

int
main(int argc, char** argv)
{
  std::cout << "\n";
  std::cout << "================================================\n";
  std::cout << "View Component GUI Tests\n";
  std::cout << "================================================\n";
  std::cout << "\n";

  ::testing::InitGoogleTest(&argc, argv);
  int result = RUN_ALL_TESTS();

  std::cout << "\n";
  std::cout << "================================================\n";
  return result;
}
