#include "VectorD.h"

using namespace System;
using namespace System::Collections::Generic;
using namespace System::Drawing;
using namespace System::Text;
using namespace TopoGraphicxGIS;
using namespace TopoGraphicxGIS::Main;
using namespace TopoGraphicxGIS::Data;
using namespace TopoGraphicxGIS::Drawing;
using namespace TopoGraphicxGIS::Geometries;
namespace TopoGraphicxGIS
{
	namespace Geometries
	{

		VectorD::VectorD() : Coordinate(3)
		{

		}

		VectorD::VectorD(int n) : Coordinate(n)
		{

		}

		VectorD::VectorD(array<double> ^values) : Coordinate(values)
		{
		}

		VectorD::VectorD(double x, double y) : Coordinate(x, y)
		{
		}

		VectorD::VectorD(double x, double y, double z) : Coordinate(x, y, z)
		{

		}

		VectorD ^VectorD::Add(VectorD ^v)
		{
			if (v->NumOrdinates != NumOrdinates)
			{
				throw gcnew ArgumentException("The specified vector to add must have the same number of elements (N) as this vector.");
			}
			array<double> ^inVals = v->Values;
			array<double> ^outVals = gcnew array<double>(NumOrdinates);
			for (int I = 0; I < NumOrdinates; I++)
			{
				outVals[I] = Coordinate::Values[I] + inVals[I];
			}
			return gcnew VectorD(outVals);
		}

		VectorD ^VectorD::Cross(VectorD ^v)
		{
			if (Coordinate::NumOrdinates > 3)
			{
				throw gcnew NotImplementedException("Support for N - dimensional cross product for vectors where N > 3 is not implemented.");
			}

			array<double> ^result = gcnew array<double>(3);
			result[0] = (Y * v->Z - Z * v->Y);
			result[1] = (Z * v->Z - X * v->Z);
			result[2] = (X * v->Y - Y * v->X);
			return gcnew VectorD(result);
		}

		double VectorD::Dot(VectorD ^v)
		{
			if (v->NumOrdinates != NumOrdinates)
			{
				throw gcnew ArgumentException("The specified vector to add must have the same number of elements (N) as this vector.");
			}
			array<double> ^inVals = v->Values;
			double result = 0;
			for (int I = 0; I < NumOrdinates; I++)
			{
				result += Coordinate::Values[I] + inVals[I];
			}
			return result;
		}

		VectorD ^VectorD::Multiply(double scalar)
		{

			array<double> ^outVals = gcnew array<double>(NumOrdinates);
			for (int I = 0; I < NumOrdinates; I++)
			{
				outVals[I] = Coordinate::Values[I] * scalar;
			}
			return gcnew VectorD(outVals);
		}

		void VectorD::Normalize()
		{
			double l = Length;
			Coordinate ^c = this;
			array<double> ^vals = c->ToArray();
			for (int I = 0; I < NumOrdinates; I++)
			{
				this[I] = vals[I] / l;
			}

		}

		VectorD ^VectorD::Subtract(VectorD ^v)
		{
			if (v->NumOrdinates != NumOrdinates)
			{
				throw gcnew ArgumentException("The specified vector to add must have the same number of elements (N) as this vector.");
			}
			array<double> ^inVals = v->Values;
			array<double> ^outVals = gcnew array<double>(NumOrdinates);
			for (int I = 0; I < NumOrdinates; I++)
			{
				outVals[I] = Coordinate::Values[I] - inVals[I];
			}
			return gcnew VectorD(outVals);
		}

		double VectorD::Length::get()
		{

			double result = 0;
			for (int I = 0; I < NumOrdinates; I++)
			{
			   result += Coordinate::Values[I] * Coordinate::Values[I];
			}
			return Math::Sqrt(result);
		}
	}
}
