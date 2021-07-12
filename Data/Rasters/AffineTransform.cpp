#include "AffineTransform.h"
#include "RCIndex.h"

using namespace System;
using namespace TopoGraphicxGIS::Geometries;
namespace TopoGraphicxGIS
{
	namespace Data
	{

		AffineTransform::AffineTransform(array<double> ^inCoefficients)
		{
			_coefficients = inCoefficients;
		}

		Coordinate ^AffineTransform::CellCenter_ToProj(int row, int column)
		{
			double x = _coefficients[0] + _coefficients[1] * column + _coefficients[2] * row;
			double y = _coefficients[3] + _coefficients[4] * column + _coefficients[5] * row;
			return gcnew Coordinate(x, y);
		}

		Coordinate ^AffineTransform::CellTopLeft_ToProj(int row, int column)
		{
			double x = _coefficients[0] + _coefficients[1] * (column - 0.5) + _coefficients[2] * (row - 0.5);
			double y = _coefficients[3] + _coefficients[4] * (column - 0.5) + _coefficients[5] * (row - 0.5);
			return gcnew Coordinate(x, y);
		}

		Coordinate ^AffineTransform::CellTopRight_ToProj(int row, int column)
		{
			double x = _coefficients[0] + _coefficients[1] * (column + 0.5) + _coefficients[2] * (row - 0.5);
			double y = _coefficients[3] + _coefficients[4] * (column + 0.5) + _coefficients[5] * (row - 0.5);
			return gcnew Coordinate(x, y);
		}

		Coordinate ^AffineTransform::CellBottomLeft_ToProj(int row, int column)
		{
			double x = _coefficients[0] + _coefficients[1] * (column - 0.5) + _coefficients[2] * (row + 0.5);
			double y = _coefficients[3] + _coefficients[4] * (column - 0.5) + _coefficients[5] * (row + 0.5);
			return gcnew Coordinate(x, y);
		}

		Coordinate ^AffineTransform::CellBottomRight_ToProj(int row, int column)
		{
			double x = _coefficients[0] + _coefficients[1] * (column + 0.5) + _coefficients[2] * (row + 0.5);
			double y = _coefficients[3] + _coefficients[4] * (column + 0.5) + _coefficients[5] * (row + 0.5);
			return gcnew Coordinate(x, y);
		}

		RcIndex AffineTransform::ProjToCell(Coordinate ^location)
		{
			array<double> ^c = _coefficients;
			double rw, cl;
			if (c[2] == 0 && c[4] == 0)
			{
				// If we don't have skew terms, then the x and y terms are independant.
				// also both of the other tests will have divide by zero errors and fail.
				cl = (location->X - c[0]) / c[1];
				rw = (location->Y - c[3]) / c[5];
			}
			else if (c[2] != 0)
			{
				// this equation will have divide by zero if c[2] is zero, but works if c[4] is zero
				double div = (c[5] * c[1]) / c[2] - c[4];
				cl = (c[3] + (c[5] * location->X) / c[2] - (c[5] * c[0]) / c[2] - location->Y) / div;
				rw = (location->X - c[0] - c[1] * cl) / c[2];
			}
			else
			{
				double div = (c[4] * c[2] / c[1] - c[5]);
				rw = (c[3] + c[4] * location->X / c[1] - c[4] * c[0] / c[1] - location->Y) / div;
				cl = (location->X - c[2] * rw - c[0]) / c[1];
			}
			int iRow = safe_cast<int>(Math::Round(rw));
			int iCol = safe_cast<int>(Math::Round(cl));
			return RcIndex(iRow, iCol);
		}

		array<double> ^AffineTransform::Coefficients::get()
		{
			return _coefficients;
		}

		void AffineTransform::Coefficients::set(array<double> ^value)
		{
			_coefficients = value;
		}
	}
}
