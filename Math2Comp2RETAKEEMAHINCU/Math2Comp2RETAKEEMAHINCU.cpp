#include <iostream>
#include "Matrix.h"

using namespace std;

int main() {

	std::cout << "Hello matrix" << std::endl;

	// Matrix 1
	Matrix mat1(3, 3);
	mat1.read();
	mat1.print();

	// Matrix 2
	Matrix mat2(3, 3);
	mat2.read();
	mat2.print();

	// Vector 1
	Vector3D vec1();

	// Multiply matrix
	Matrix multipliedMat1 = mat1.multiply(mat2);
	multipliedMat1.print();

	// Transpoed matrix
	Matrix transposedMat1;


	// Determinant
	double determinantMat1;


	// Inverse matrix
	Matrix inverseMat1;


	// Multiply vector
	Matrix multipliedVec1;


	return 0;
}