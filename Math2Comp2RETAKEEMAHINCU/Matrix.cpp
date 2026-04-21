#include "Matrix.h"
#include <iostream>

Matrix::Matrix()
{
	// Default constructor, initalizes object to a N(10)xM(10) matrix
	m = M;
	n = N;
	// 0 out all inital values of matrix
	for (int i = 0; i < M; i++) {
		for (int j = 0; j < N; j++) {
			A[i][j] = 0;
		}
	}
}

Matrix::Matrix(int _m, int _n) : m(_m), n(_n)
{
	// Overload construcor, initalizes object to a cusom _m x _n matrix
	for (int i = 0; i < _m; i++) {
		for (int j = 0; j < _n; j++) {
			A[i][j] = 0;
		}
	}
}

void Matrix::read()
{
	// Reads user input from the console into matrix
	std::cout << "Fill your matrix: " << std::endl;

	for (int i = 0; i < m; i++) {
		for (int j = 0; j < n; j++) {
			std::cin >> A[i][j];
		}
	}
	std::cout << std::endl;
}

void Matrix::print()
{
	// Prints your matrix contents to the console 
	std::cout << "--- Your matrix ---" << std::endl;
	for (int i = 0; i < m; i++) {
		for (int j = 0; j < n; j++) {
			std::cout << A[i][j] << " ";
		}
		std::cout << std::endl;
	}
	std::cout << std::endl;
}

Matrix Matrix::multiplyExample(Matrix other)
{
	// Hardcoded example of a 2x2 matrix multiplication.

	if ((m != other.n) || (other.m != n))
	{
		std::cout << "Can't multiply because of size differences" << std::endl;
		return Matrix();
	}

	Matrix result(m, other.n);

	// Temp variables for current matrix
	double a = A[0][0], b = A[0][1];
	double c = A[1][0], d = A[1][1];
	// Current matrix
	// | a b |
	// | c d |

	// Temp variables for other matrix
	double e = other.A[0][0], f = other.A[0][1];
	double g = other.A[1][0], h = other.A[1][1];
	// Other matrix
	// | e f |
	// | g h |

	// Multiplication:
	result.A[0][0] = a * e + b * g;
	result.A[0][1] = a * f + b * h;
	result.A[1][0] = c * e + d * g;
	result.A[1][1] = c * f + d * h;
	// | a b | * | e f | = | (a*e + b*g) (a*f + b*h) |
	// | c d |	 | g h |   | (c*e + d*g) (c*f + d*h) |

	return result;
}

Matrix Matrix::multiply(Matrix other)
{
	// Dynamic multiplication for all matrix sizes.

	if ((m != other.n) || (other.m != n)) {
		std::cout << "Cannot multiply, diffrent sizes" << std::endl;
		return Matrix();
	}

	Matrix dynamicResult(m, other.n);

	// Itterate through rows
	for (int i = 0; i < m; i++) {

		// Itterate through columns
		for (int j = 0; j < other.n; j++) {

			// Itterate through index of multiplication
			for (int k = 0; k < n; k++) {

				// Sequentially calulate each term of a matrix multiplication
				double resultValue = dynamicResult.A[i][j] + (A[i][k] * other.A[k][j]);
				dynamicResult.A[i][j] = resultValue;
			}
		}
	}

	return dynamicResult;
}

Matrix Matrix::transpose()
{
	// Swap m (row) and n (column) indexes for the matrix
	// Remember to create a new matrix, since the size can change ([2x3]T = [3x2])
	Matrix result(n, m);

	// Iterate through original matrix and copy transposed values
	for (int i = 0; i < m; i++) {
		for (int j = 0; j < n; j++) {
			result.A[j][i] = A[i][j];
		}
	}

	return result;
}



double Matrix::determinant()
{
	// Ensure square matrix
	if (m != n) {
		std::cout << "Cannot compute determinant: matrix is not square" << std::endl;
		return 0.0;
	}

	// 1x1 matrix
	if (m == 1) {
		return A[0][0];
	}

	// 2x2 matrix
	if (m == 2) {
		return (A[0][0] * A[1][1]) - (A[0][1] * A[1][0]);
	}

	// Recursive Laplace expansion along first row for larger matrices
	double det = 0.0;

	for (int col = 0; col < n; col++) {
		// Build minor matrix by excluding row 0 and column 'col'
		Matrix minor(m - 1, n - 1);
		for (int i = 1; i < m; i++) {
			int minorCol = 0;
			for (int j = 0; j < n; j++) {
				if (j == col) continue;
				minor.A[i - 1][minorCol] = A[i][j];
				minorCol++;
			}
		}

		// Cofactor sign
		double sign = (col % 2 == 0) ? 1.0 : -1.0;
		// Recursive determinant of minor
		double minorDet = minor.determinant();
		det += sign * A[0][col] * minorDet;
	}

	return det;
}

Matrix Matrix::inverse()
{

	if (m != n) {
		std::cout << "Cannot compute inverse: matrix is not square" << std::endl;
		return Matrix();
	}

	// 2. Compute determinant
	double det = determinant();

	// 3. Check for singularity
	if (det == 0.0) {
		std::cout << "Cannot compute inverse: matrix is singular (determinant is zero)" << std::endl;
		return Matrix();
	}

	// 4. Build cofactor matrix
	Matrix cofactor(m, n);

	for (int row = 0; row < m; row++) {
		for (int col = 0; col < n; col++) {
			// Build minor excluding `row` and `col`
			Matrix minor(m - 1, n - 1);
			int mi = 0;
			for (int i = 0; i < m; i++) {
				if (i == row) continue;
				int mj = 0;
				for (int j = 0; j < n; j++) {
					if (j == col) continue;
					minor.A[mi][mj] = A[i][j];
					mj++;
				}
				mi++;
			}

			// Cofactor sign
			double sign = ((row + col) % 2 == 0) ? 1.0 : -1.0;
			cofactor.A[row][col] = sign * minor.determinant();
		}
	}

	// 6. Adjugate is transpose of cofactor
	Matrix adjugate = cofactor.transpose();

	// 7. Scale adjugate by 1/det to get inverse
	Matrix result(m, n);
	for (int i = 0; i < m; i++) {
		for (int j = 0; j < n; j++) {
			result.A[i][j] = adjugate.A[i][j] / det;
		}
	}

	return result;
}

Vector3D Matrix::multiply(Vector3D v)
{
	// Tip!: A 3d vector can be written as a 3x1 or 1x3 matrix.
	return Vector3D();
}


