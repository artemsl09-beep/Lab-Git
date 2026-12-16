#if defined(_MSC_VER)

#include "pch.h"
#include "CppUnitTest.h"

#define UNIT_TEST
#include "main.cpp"

using namespace Microsoft::VisualStudio::CppUnitTestFramework;

namespace UnitTest1 {
TEST_CLASS(UnitTest1) {
public:
  TEST_METHOD(TestNegativeX) { Assert::AreEqual(48.0, calcY(-1, 5), 0.001); }
  TEST_METHOD(TestNegativeX2) { Assert::AreEqual(0.0, calcY(-2, 4), 0.001); }
  TEST_METHOD(TestZeroX) { Assert::AreEqual(14.0, calcY(0, 5), 0.001); }
  TEST_METHOD(TestPositiveX) { Assert::AreEqual(2.0, calcY(2, 5), 0.001); }
  TEST_METHOD(TestFractionX) { Assert::AreEqual(2.5, calcY(0.5, 4), 0.001); }
  TEST_METHOD(TestValidN) { Assert::IsTrue(CheckValidParams(3)); }
  TEST_METHOD(TestInvalidN) { Assert::IsFalse(CheckValidParams(2)); }
  TEST_METHOD(TestValidInput) { Assert::IsTrue(CheckValidInput(-2, 2, 0.5)); }
  TEST_METHOD(TestInvalidInterval) { Assert::IsFalse(CheckValidInput(1, 1, 0.5)); }
  TEST_METHOD(TestZeroStep) { Assert::IsFalse(CheckValidInput(-2, 2, 0)); }
};
}

#else

#include <cmath>
#include <iostream>
#include <string>

#define UNIT_TEST
#include "main.cpp"

int passed = 0;
int failed = 0;

void check(bool ok, const string &name) {
  if (ok) {
    cout << "[PASSED] " << name << '\n';
    passed++;
  } else {
    cout << "[FAILED] " << name << '\n';
    failed++;
  }
}

int main() {
  check(fabs(calcY(-1, 5) - 48) < 0.001, "Negative X");
  check(fabs(calcY(-2, 4) - 0) < 0.001, "Negative X (n = 4)");
  check(fabs(calcY(0, 5) - 14) < 0.001, "Zero X");
  check(fabs(calcY(2, 5) - 2) < 0.001, "Positive X");
  check(fabs(calcY(0.5, 4) - 2.5) < 0.001, "Fraction X");
  check(CheckValidParams(3), "Valid n");
  check(!CheckValidParams(2), "Invalid n");
  check(CheckValidInput(-2, 2, 0.5), "Valid input");
  check(!CheckValidInput(1, 1, 0.5), "Invalid interval");
  check(!CheckValidInput(-2, 2, 0), "Zero step");

  cout << "\nPassed: " << passed << ", Failed: " << failed << '\n';
  return failed == 0 ? 0 : 1;
}

#endif
