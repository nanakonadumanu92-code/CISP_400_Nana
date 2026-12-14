#include "Matrices.h"
#include <stdexcept>
#include <cmath>
#include <iostream>
#include <vector>
#include <iomanip>
using namespace std;
namespace Matrices
{
    Matrix::Matrix(int _rows, int _cols)
    {
        rows = _rows;
        cols = _cols;

        a.resize(rows);

        for (int i = 0; i < rows; i++)
        {
            a[i].resize(cols);
        }
    }

    Matrix operator+(const Matrix& a, const Matrix& b)
    {
        if (a.getRows() != b.getRows() ||
            a.getCols() != b.getCols())
        {
            throw runtime_error("Error: dimensions must agree");
        }

        Matrix c(a.getRows(), a.getCols());

        for (int i = 0; i < a.getRows(); i++)
        {
            for (int j = 0; j < a.getCols(); j++)
            {
                c(i, j) = a(i, j) + b(i, j);
            }
        }

        return c;
    }

    Matrix operator*(const Matrix& a, const Matrix& b)
    {
        if (a.getCols() != b.getRows())
        {
            throw runtime_error("Error: dimensions must agree");
        }

        Matrix c(a.getRows(), b.getCols());

        for (int k = 0; k < b.getCols(); k++)
        {
            for (int i = 0; i < a.getRows(); i++)
            {
                double sum = 0;

                for (int j = 0; j < a.getCols(); j++)
                {
                    sum += a(i, j) * b(j, k);
                }

                c(i, k) = sum;
            }
        }

        return c;
    }

    bool operator==(const Matrix& a, const Matrix& b)
    {
        if (a.getRows() != b.getRows() ||
            a.getCols() != b.getCols())
        {
            return false;
        }

        for (int i = 0; i < a.getRows(); i++)
        {
            for (int j = 0; j < a.getCols(); j++)
            {
                if (abs(a(i, j) - b(i, j)) >= 0.001)
                {
                    return false;
                }
            }
        }

        return true;
    }

    bool operator!=(const Matrix& a, const Matrix& b)
    {
        return !(a == b);
    }

    ostream& operator<<(ostream& os, const Matrix& a)
    {
        for (int i = 0; i < a.getRows(); i++)
        {
            for (int j = 0; j < a.getCols(); j++)
            {
                os << setw(10) << " " << a(i, j);
            }

            os << endl;
        }

        return os;
    }

    void print(Matrix prin)
    {
        cout << prin;
    }

 /*******************************************************************************/

    ///2D rotation matrix
    ///usage:  A = R * A rotates A theta radians counter-clockwise
    
            ///Call the parent constructor to create a 2x2 matrix
            ///Then assign each element as follows:
			RotationMatrix::RotationMatrix(double theta): Matrix(2, 2)
			{
				(*this)(0, 0) = cos(theta);
				(*this)(0, 1) = -sin(theta);
				(*this)(1, 0) = sin(theta);
				(*this)(1, 1) = cos(theta);
			}
            /*
            cos(theta)  -sin(theta)
            sin(theta)   cos(theta)
            */
            ///theta represents the angle of rotation in radians, counter-clockwise
         
    

    ///2D scaling matrix
    ///usage:  A = S * A expands or contracts A by the specified scaling factor
 
       
            ScalingMatrix::ScalingMatrix(double scale) : Matrix(2, 2)
            {
                (*this)(0, 0) = scale;
                (*this)(0, 1) = 0;
                (*this)(1, 0) = 0;
                (*this)(1, 1) = scale;

                ///Call the parent constructor to create a 2x2 matrix
                ///Then assign each element as follows:
                /*
                scale   0
                0       scale
                */
                ///scale represents the size multiplier
            }


        ///2D Translation matrix
        ///usage:  A = T + A will shift all coordinates of A by (xShift, yShift)


                TranslationMatrix::TranslationMatrix(double xShift, double yShift, int nCols) : Matrix(2, nCols)
                {
                    for (int j = 0; j < nCols; j++)
                    {
                        (*this)(0, j) = xShift;
                        (*this)(1, j) = yShift;
                    }
                }
                ///Call the parent constructor to create a 2xn matrix
                ///Then assign each element as follows:
                /*
                xShift  xShift  xShift  ...
                yShift  yShift  yShift  ...
                */
                ///paramaters are xShift, yShift, and nCols
                ///nCols represents the number of columns in the matrix
                ///where each column contains one (x,y) coordinate pair


            }