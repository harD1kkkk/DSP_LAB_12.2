#include "pch.h"
#include "CppUnitTest.h"
#include "../Lab_12.2/Lab_12.2.cpp"

using namespace Microsoft::VisualStudio::CppUnitTestFramework;

namespace UnitTest1
{
	TEST_CLASS(UnitTest1)
	{
    public:

        TEST_METHOD(TestDistancesFromVertex1)
        {
            n = 7;

            for (int i = 0; i < n; i++) {
                for (int j = 0; j < n; j++) {
                    W[i][j] = 0;
                }
            }

            int edges[17][3] =
            {
                {1,3,1}, {1,5,7}, {1,4,8}, {1,2,1},
                {3,2,2}, {3,4,2}, {3,5,4},
                {2,4,1}, {2,7,10},
                {5,4,3}, {5,6,3}, {5,7,6},
                {4,6,1}, {4,7,5},
                {6,7,1}
            };

            for (int i = 0; i < 17; i++)
            {
                int v = edges[i][0] - 1;
                int u = edges[i][1] - 1;
                int w = edges[i][2];
                W[v][u] = w;
            }

            dijkstra(0);

            Assert::AreEqual(0, distArr[0]);
            Assert::AreEqual(1, distArr[1]);
            Assert::AreEqual(1, distArr[2]);
            Assert::AreEqual(2, distArr[3]);
            Assert::AreEqual(5, distArr[4]);
            Assert::AreEqual(3, distArr[5]);
            Assert::AreEqual(4, distArr[6]);
        }
    };
}
