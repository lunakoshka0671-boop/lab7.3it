#include "pch.h"
#include "CppUnitTest.h"
#include "../Lab7.3it/Source.cpp"

using namespace Microsoft::VisualStudio::CppUnitTestFramework;

namespace UnitTests
{
	TEST_CLASS(IterationMatrixTests)
	{
	public:

		TEST_METHOD(TestProductIteration)
		{
			int k = 2, n = 2;
			int** a = new int* [k];
			for (int i = 0; i < k; i++) a[i] = new int[n];

			a[0][0] = 3; a[0][1] = 4; // 12
			a[1][0] = 2; a[1][1] = 2; // 4
			// Очікувано: 12 * 4 = 48

			bool found = false;
			int result = ProductOfRowsWithoutNegatives(a, k, n, found);

			Assert::AreEqual(48, result);

			for (int i = 0; i < k; i++) delete[] a[i];
			delete[] a;
		}

		TEST_METHOD(TestMaxDiagonalIteration)
		{
			int k = 3, n = 3;
			int** a = new int* [k];
			for (int i = 0; i < k; i++) a[i] = new int[n];

			// Діагональ (0,1)+(1,2) = 5+5 = 10
			a[0][1] = 5; a[1][2] = 5;
			a[0][0] = 0; a[0][2] = 0; a[1][0] = 0; a[1][1] = 0; a[2][0] = 0; a[2][1] = 0; a[2][2] = 0;

			int maxSum = 0;
			FindMaxDiagonalSum(a, k, n, maxSum);

			Assert::AreEqual(10, maxSum);

			for (int i = 0; i < k; i++) delete[] a[i];
			delete[] a;
		}
	};
}
