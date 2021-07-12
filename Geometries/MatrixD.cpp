#include "MatrixD.h"
#include "IMatrix.h"

using namespace System;
namespace TopoGraphicxGIS
{
	namespace Geometries
	{

		MatrixD::MatrixD(int m)
		{
			_values = gcnew array<double, 2>(m, m);
			_m = m;
			_n = m;

		}

		MatrixD::MatrixD(int m, int n)
		{
			_values = gcnew array<double, 2>(m, n);
			_m = m;
			_n = n;
		}

		MatrixD::MatrixD(array<double, 2> ^values)
		{
			_values = values;
			_m = values->GetLength(0);
			_n = values->GetLength(1);
		}

		IMatrixD ^MatrixD::Multiply(IMatrixD ^inMatrix)
		{
			if (inMatrix->NumRows != NumColumns)
			{
				throw gcnew ArgumentException("Matrix multiplication only works if the number of columns of the first matrix is the same as the number of rows of the second matrix");
			}

			int m = NumRows;
			int n = inMatrix->NumColumns;
			array<double, 2> ^vals = gcnew array<double, 2>(m, n);
			for (int row = 0; row < m; row++)
			{
				for (int col = 0; col < n; col++)
				{
					vals[row, col] = 0;
					for (int I = 0; I < NumColumns; I++)
					{
						vals[row, col] += _values[row, I] * inMatrix->Values[I, col];
					}
				}
			}
			return gcnew MatrixD(vals);

		}

		IMatrix ^MatrixD::IMatrix_Multiply(IMatrix ^inMatrix)
		{
			IMatrixD ^mat = dynamic_cast<IMatrixD^>(inMatrix);
			if (mat == nullptr)
			{
				throw gcnew ArgumentException("Invalid Matrix provided for inMatrix");
			}
			return Multiply(mat);
		}

		IMatrixD ^MatrixD::Multiply(double inScalar)
		{
			array<double, 2> ^vals = gcnew array<double, 2>(NumRows, NumColumns);
			for (int row = 0; row < NumRows; row++)
			{
				for (int col = 0; col < NumColumns; col++)
				{
					vals[row, col] = _values[row, col] * inScalar;
				}
			}
			return gcnew MatrixD(vals);
		}

		int MatrixD::NumRows::get()
		{
			return _m;
		}

		int MatrixD::M::get()
		{
			return _m;
		}

		int MatrixD::NumColumns::get()
		{
			return _n;
		}

		int MatrixD::N::get()
		{
			return _n;
		}

		array<double, 2> ^MatrixD::Values::get()
		{
			return _values;
		}

		void MatrixD::Values::set(array<double, 2> ^value)
		{
			_values = value;
			_m = _values->GetLength(0);
			_n = _values->GetLength(1);
		}
	}
}
