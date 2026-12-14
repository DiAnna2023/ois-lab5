// Модульні тести для ЛР №5, варіант 16 (Native Unit Test Project)
// Класи calcY_Tests ... tabulate_Tests перенесено з ЛР №3 без змін
// (регресійне тестування), нові класи позначено [ЛР4].
#include "pch.h"
#include "CppUnitTest.h"
#define UNIT_TEST                // функцію main програми не компілюємо
#include "../src/lab5.cpp"       // шлях до файлу програми (Copy Path)
#include <cstdio>                // [ЛР4] remove()

using namespace Microsoft::VisualStudio::CppUnitTestFramework;

namespace UnitTests
{
    const double TOL = 1e-9;     // допуск для порівняння дійсних чисел

    // ---- calcY: обидві гілки діаграми діяльності та межа x = 0 ----
    TEST_CLASS(calcY_Tests)
    {
    public:
        TEST_METHOD(calcY_xMinus3n5_0returned)
        {
            Assert::AreEqual(0.0, calcY(-3, 5), TOL);
        }
        TEST_METHOD(calcY_x0n4_firstBranch0returned)
        {
            Assert::AreEqual(0.0, calcY(0, 4), TOL);
        }
        TEST_METHOD(calcY_x2p5n1_2p5returned)
        {
            Assert::AreEqual(2.5, calcY(2.5, 1), TOL);
        }
        TEST_METHOD(calcY_x1n2_19div6returned)
        {
            Assert::AreEqual(19.0 / 6, calcY(1, 2), TOL);
        }
        TEST_METHOD(calcY_x0p5n3_4p5returned)
        {
            Assert::AreEqual(4.5, calcY(0.5, 3), TOL);
        }
        TEST_METHOD(calcY_xTinyPositiveN3_secondBranchReturned)
        {
            // x -> +0: друга гілка дає 2.65, перша — 0 (розрив у нулі)
            Assert::AreEqual(2.65, calcY(1e-12, 3), 1e-6);
        }
    };

    // ---- parseNumber: перевірка введеного рядка ----
    TEST_CLASS(parseNumber_Tests)
    {
    public:
        TEST_METHOD(parseNumber_minus0p3_minus0p3returned)
        {
            Assert::AreEqual(-0.3, parseNumber("-0.3"), TOL);
        }
        TEST_METHOD(parseNumber_abc_exceptionThrown)
        {
            Assert::ExpectException<invalid_argument>(
                [] { parseNumber("abc"); });
        }
        TEST_METHOD(parseNumber_2p5abc_exceptionThrown)
        {
            Assert::ExpectException<invalid_argument>(
                [] { parseNumber("2.5abc"); });
        }
        TEST_METHOD(parseNumber_empty_exceptionThrown)
        {
            Assert::ExpectException<invalid_argument>(
                [] { parseNumber(""); });
        }
    };

    // ---- parseN: n має бути цілим від 1 до 100000 ----
    TEST_CLASS(parseN_Tests)
    {
    public:
        TEST_METHOD(parseN_5_5returned)
        {
            Assert::AreEqual(5, parseN("5"));
        }
        TEST_METHOD(parseN_0_exceptionThrown)
        {
            Assert::ExpectException<invalid_argument>(
                [] { parseN("0"); });
        }
        TEST_METHOD(parseN_2p5_exceptionThrown)
        {
            Assert::ExpectException<invalid_argument>(
                [] { parseN("2.5"); });
        }
        TEST_METHOD(parseN_100001_exceptionThrown)
        {
            Assert::ExpectException<invalid_argument>(
                [] { parseN("100001"); });
        }
    };

    // ---- checkValidParams: обмеження на a, b, h і обсяг обчислень ----
    TEST_CLASS(checkValidParams_Tests)
    {
    public:
        TEST_METHOD(checkValidParams_n3aMinus2b2h0p5_exceptionNotThrown)
        {
            try {
                checkValidParams(3, -2, 2, 0.5);
            } catch (...) {
                Assert::Fail(L"Виняток не очікувався");
            }
        }
        TEST_METHOD(checkValidParams_aEqualsB_exceptionThrown)
        {
            Assert::ExpectException<invalid_argument>(
                [] { checkValidParams(3, 1, 1, 0.5); });
        }
        TEST_METHOD(checkValidParams_h0_exceptionThrown)
        {
            Assert::ExpectException<invalid_argument>(
                [] { checkValidParams(3, 0, 1, 0); });
        }
        TEST_METHOD(checkValidParams_hNegative_exceptionThrown)
        {
            Assert::ExpectException<invalid_argument>(
                [] { checkValidParams(3, 0, 1, -1); });
        }
        TEST_METHOD(checkValidParams_4001points_exceptionThrown)
        {
            Assert::ExpectException<invalid_argument>(
                [] { checkValidParams(2, 1, 5, 0.001); });
        }
        TEST_METHOD(checkValidParams_n20000_3points_exceptionThrown)
        {
            // 20000² · 3 = 1.2·10⁹ операцій: у ЛР №2 програма «зависала»
            Assert::ExpectException<invalid_argument>(
                [] { checkValidParams(20000, 0, 1, 0.5); });
        }
    };

    // ---- tabulate: точки проміжку та злиття гілок ----
    TEST_CLASS(tabulate_Tests)
    {
    public:
        TEST_METHOD(tabulate_a0b0p3h0p1_4pointsLastIs0p3)
        {
            // 0.3 / 0.1 = 2.9999999999999996, але точка 0.3 має бути
            vector<Point> p = tabulate(1, 0, 0.3, 0.1);
            Assert::AreEqual(4, (int)p.size());
            Assert::AreEqual(0.3, p.back().x, TOL);
        }
        TEST_METHOD(tabulate_aMinus1b1h0p3_7pointsLastIs0p8)
        {
            vector<Point> p = tabulate(2, -1, 1, 0.3);
            Assert::AreEqual(7, (int)p.size());
            Assert::AreEqual(0.8, p.back().x, TOL);
        }
        TEST_METHOD(tabulate_aMinus0p3b0p3h0p1_zeroInFirstBranch)
        {
            // -0.3 + 3·0.1 = 5.55e-17 > 0: без корекції — гілка x > 0
            vector<Point> p = tabulate(3, -0.3, 0.3, 0.1);
            Assert::AreEqual(0.0, p[3].x);
            Assert::AreEqual(0.0, p[3].y);
        }
        TEST_METHOD(tabulate_h0_exceptionThrown)
        {
            Assert::ExpectException<invalid_argument>(
                [] { tabulate(3, 0, 1, 0); });
        }
    };

    // ============== [ЛР4] тести нової функціональності ==============

    // ---- [ЛР4] F9: підсумки по таблиці ----
    TEST_CLASS(summarize_Tests)
    {
    public:
        TEST_METHOD(summarize_set1_min0max10p05branches5and4)
        {
            Summary s = summarize(tabulate(3, -2, 2, 0.5));
            Assert::AreEqual(0.0, s.minY, TOL);
            Assert::AreEqual(10.05, s.maxY, TOL);
            Assert::AreEqual(5, s.first);
            Assert::AreEqual(4, s.second);
        }
        TEST_METHOD(summarize_empty_exceptionThrown)
        {
            Assert::ExpectException<invalid_argument>(
                [] { summarize(vector<Point>()); });
        }
    };

    // ---- [ЛР4] F7: розбір рядка вхідного файлу ----
    TEST_CLASS(parseParamsLine_Tests)
    {
    public:
        TEST_METHOD(parseParamsLine_valid_fieldsReturned)
        {
            Params p = parseParamsLine("3 -2 2 0.5");
            Assert::AreEqual(3, p.n);
            Assert::AreEqual(-2.0, p.a, TOL);
            Assert::AreEqual(2.0, p.b, TOL);
            Assert::AreEqual(0.5, p.h, TOL);
        }
        TEST_METHOD(parseParamsLine_3values_exceptionThrown)
        {
            Assert::ExpectException<invalid_argument>(
                [] { parseParamsLine("2 1 5"); });
        }
        TEST_METHOD(parseParamsLine_5values_exceptionThrown)
        {
            Assert::ExpectException<invalid_argument>(
                [] { parseParamsLine("2 1 5 1 7"); });
        }
        TEST_METHOD(parseParamsLine_aGreaterB_exceptionThrown)
        {
            Assert::ExpectException<invalid_argument>(
                [] { parseParamsLine("2 5 1 1"); });
        }
    };

    // ---- [ЛР4] F7, N8: зчитування файлу з параметрами ----
    TEST_CLASS(readParamsFile_Tests)
    {
    public:
        TEST_METHOD(readParamsFile_commentsAndBadLine_2setsAnd1error)
        {
            istringstream in(
                "# коментар\n\n3 -2 2 0.5\nabc\n5 0.5 3 0.5\n");
            vector<string> errors;
            vector<Params> list = readParamsFile(in, errors);
            Assert::AreEqual(2, (int)list.size());
            Assert::AreEqual(1, (int)errors.size());
            Assert::IsTrue(errors[0].find("рядок 4") == 0);
        }
    };

    // ---- [ЛР4] F8, N7: збереження у файли ----
    TEST_CLASS(save_Tests)
    {
    public:
        TEST_METHOD(csvNumber_minus2p5_decimalComma)
        {
            Assert::IsTrue(csvNumber(-2.5) == "-2,500000");
        }
        TEST_METHOD(saveCsv_set1_bomHeaderAnd9rows)
        {
            vector<Run> runs{
                { { 3, -2, 2, 0.5 }, tabulate(3, -2, 2, 0.5) } };
            saveCsv("test_tmp.csv", runs);
            ifstream f("test_tmp.csv", ios::binary);  // зберігаємо \r
            string line;
            getline(f, line);
            Assert::IsTrue(line ==
                "\xEF\xBB\xBF" "набір;n;a;b;h;k;x;гілка;y\r");
            int rows = 0;
            while (getline(f, line)) rows++;
            f.close();
            remove("test_tmp.csv");
            Assert::AreEqual(9, rows);
        }
        TEST_METHOD(saveTxt_set1_sameFormatAsLR3)
        {
            vector<Point> pts = tabulate(3, -2, 2, 0.5);
            ostringstream expected;
            expected << fixed << setprecision(4);
            printTable(expected, 3, -2, 2, 0.5, pts);   // формат ЛР №3
            expected << "\n";
            remove("test_tmp.txt");
            saveTxt("test_tmp.txt", { { { 3, -2, 2, 0.5 }, pts } });
            ifstream f("test_tmp.txt");
            stringstream actual;
            actual << f.rdbuf();
            f.close();
            remove("test_tmp.txt");
            Assert::IsTrue(expected.str() == actual.str());
        }
    };
}
