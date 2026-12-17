#include "pch.h"
#include "CppUnitTest.h"
#include "../OIPZ_Laba3/Functions.h"
#include <fstream>
#include <cstdio>

using namespace std;
using namespace Microsoft::VisualStudio::CppUnitTestFramework;

namespace FunctionsTests
{
    TEST_CLASS(FunctionsTests)
    {
    public:

        // TESTS FOR calculateY()

        TEST_METHOD(calculateY_NegativeX_ReturnsCorrectValue)
        {
            double result = calculateY(-2, 2);

            Assert::AreEqual(100.0, result, 0.0001);
        }

        TEST_METHOD(calculateY_PositiveX_ReturnsCorrectValue)
        {
            double result = calculateY(3, 2);

            Assert::AreEqual(3.0, result, 0.0001);
        }

        TEST_METHOD(calculateY_ZeroX_ReturnsCorrectValue)
        {
            double result = calculateY(0, 2);

            Assert::AreEqual(-1.5, result, 0.0001);
        }

        TEST_METHOD(calculateY_OneN_ReturnsCorrectValue)
        {
            double result = calculateY(5, 1);

            Assert::AreEqual(4.1, result, 0.0001);
        }

        TEST_METHOD(calculateY_InvalidN_ThrowsException)
        {
            bool exceptionThrown = false;

            try {
                calculateY(2, 0);
            }
            catch (const invalid_argument&) {
                exceptionThrown = true;
            }

            Assert::IsTrue(exceptionThrown);
        }


        // TESTS FOR validateInput()

        TEST_METHOD(validateInput_CorrectArguments_NoException)
        {
            validateInput(1, 5, 0.5, 3);

            Assert::IsTrue(true);
        }

        TEST_METHOD(validateInput_InvalidInterval_ThrowsException)
        {
            bool exceptionThrown = false;

            try {
                validateInput(5, 1, 0.5, 3);
            }
            catch (const invalid_argument&) {
                exceptionThrown = true;
            }

            Assert::IsTrue(exceptionThrown);
        }

        TEST_METHOD(validateInput_ZeroStep_ThrowsException)
        {
            bool exceptionThrown = false;

            try {
                validateInput(1, 5, 0, 3);
            }
            catch (const invalid_argument&) {
                exceptionThrown = true;
            }

            Assert::IsTrue(exceptionThrown);
        }

        TEST_METHOD(validateInput_NegativeStep_ThrowsException)
        {
            bool exceptionThrown = false;

            try {
                validateInput(1, 5, -1, 3);
            }
            catch (const invalid_argument&) {
                exceptionThrown = true;
            }

            Assert::IsTrue(exceptionThrown);
        }

        TEST_METHOD(validateInput_InvalidN_ThrowsException)
        {
            bool exceptionThrown = false;

            try {
                validateInput(1, 5, 0.5, 0);
            }
            catch (const invalid_argument&) {
                exceptionThrown = true;
            }

            Assert::IsTrue(exceptionThrown);
        }

        TEST_METHOD(validateInput_InfiniteValue_ThrowsException)
        {
            bool exceptionThrown = false;

            try {
                validateInput(
                    std::numeric_limits<double>::infinity(),
                    5, 0.5, 3
                );
            }
            catch (const invalid_argument&) {
                exceptionThrown = true;
            }

            Assert::IsTrue(exceptionThrown);
        }


        // НОВІ ТЕСТИ ДЛЯ УСПАДКОВАНОЇ СИСТЕМИ

        TEST_METHOD(TestCalculateIntervalStats_Valid)
        {
            // Интервал [1; 3] с шагом 1, n = 2:
            // x = 1 -> y = 0.0
            // x = 2 -> y = 1.0 + 0.5 = 1.5
            // x = 3 -> y = 2.0 + 1.0 = 3.0
            // Ожидаем: min = 0.0, max = 3.0, avg = 1.5, count = 3
            IntervalStats stats = calculateIntervalStats(1.0, 3.0, 1.0, 2);

            Assert::AreEqual(3, stats.count);
            Assert::AreEqual(0.0, stats.minVal, 1e-6);
            Assert::AreEqual(3.0, stats.maxVal, 1e-6);
            Assert::AreEqual(1.5, stats.avgVal, 1e-6);
        }

        TEST_METHOD(TestReadParametersFromFile_Valid)
        {
            const std::string testFile = "test_input_valid.txt";
            std::ofstream out(testFile);
            out << "-2.5 4.0 0.5 3";
            out.close();

            double a = 0.0, b = 0.0, h = 0.0;
            int n = 0;
            readParametersFromFile(testFile, a, b, h, n);

            Assert::AreEqual(-2.5, a, 1e-6);
            Assert::AreEqual(4.0, b, 1e-6);
            Assert::AreEqual(0.5, h, 1e-6);
            Assert::AreEqual(3, n);

            std::remove(testFile.c_str());
        }

        TEST_METHOD(TestReadParametersFromFile_MissingFile)
        {
            double a = 0.0, b = 0.0, h = 0.0;
            int n = 0;

            auto func = [&]() { readParametersFromFile("non_existent_file_123.txt", a, b, h, n); };
            Assert::ExpectException<std::runtime_error>(func);
        }

        TEST_METHOD(TestReadParametersFromFile_InvalidContent)
        {
            const std::string testFile = "test_input_invalid.txt";
            std::ofstream out(testFile);
            out << "abc 4.0 0.5 3";
            out.close();

            double a = 0.0, b = 0.0, h = 0.0;
            int n = 0;

            auto func = [&]() { readParametersFromFile(testFile, a, b, h, n); };
            Assert::ExpectException<std::invalid_argument>(func);

            std::remove(testFile.c_str());
        }
    };
}