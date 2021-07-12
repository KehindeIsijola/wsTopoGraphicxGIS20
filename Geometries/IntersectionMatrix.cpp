#include "IntersectionMatrix.h"
#include "Dimension.h"

using namespace System;
using namespace System::Text;
namespace TopoGraphicxGIS
{
	namespace Geometries
	{

		IntersectionMatrix::IntersectionMatrix()
		{
			matrix = gcnew array<Dimensions, 2>(3, 3);
			SetAll(Dimensions::False);
		}

		IntersectionMatrix::IntersectionMatrix(String ^elements) : IntersectionMatrix()
		{
			Set(elements);
		}

		IntersectionMatrix::IntersectionMatrix(IntersectionMatrix ^other) : IntersectionMatrix()
		{
			matrix[safe_cast<int>(Locations::Interior),safe_cast<int>(Locations::Interior)] = other->matrix[safe_cast<int>(Locations::Interior),safe_cast<int>(Locations::Interior)];
			matrix[safe_cast<int>(Locations::Interior),safe_cast<int>(Locations::Boundary)] = other->matrix[safe_cast<int>(Locations::Interior),safe_cast<int>(Locations::Boundary)];
			matrix[safe_cast<int>(Locations::Interior),safe_cast<int>(Locations::Exterior)] = other->matrix[safe_cast<int>(Locations::Interior),safe_cast<int>(Locations::Exterior)];
			matrix[safe_cast<int>(Locations::Boundary),safe_cast<int>(Locations::Interior)] = other->matrix[safe_cast<int>(Locations::Boundary),safe_cast<int>(Locations::Interior)];
			matrix[safe_cast<int>(Locations::Boundary),safe_cast<int>(Locations::Boundary)] = other->matrix[safe_cast<int>(Locations::Boundary),safe_cast<int>(Locations::Boundary)];
			matrix[safe_cast<int>(Locations::Boundary),safe_cast<int>(Locations::Exterior)] = other->matrix[safe_cast<int>(Locations::Boundary),safe_cast<int>(Locations::Exterior)];
			matrix[safe_cast<int>(Locations::Exterior),safe_cast<int>(Locations::Interior)] = other->matrix[safe_cast<int>(Locations::Exterior),safe_cast<int>(Locations::Interior)];
			matrix[safe_cast<int>(Locations::Exterior),safe_cast<int>(Locations::Boundary)] = other->matrix[safe_cast<int>(Locations::Exterior),safe_cast<int>(Locations::Boundary)];
			matrix[safe_cast<int>(Locations::Exterior),safe_cast<int>(Locations::Exterior)] = other->matrix[safe_cast<int>(Locations::Exterior),safe_cast<int>(Locations::Exterior)];
		}

		void IntersectionMatrix::Add(IIntersectionMatrix ^im)
		{
			for (int i = 0; i < 3; i++)
			{
				for (int j = 0; j < 3; j++)
				{
					SetAtLeast(safe_cast<Locations>(i), safe_cast<Locations>(j), im->Get(safe_cast<Locations>(i), safe_cast<Locations>(j)));
				}
			}
		}

		bool IntersectionMatrix::Matches(Dimensions actualDimensionValue, Char requiredDimensionSymbol)
		{
			if (requiredDimensionSymbol == '*')
			{
				return true;
			}
			if (requiredDimensionSymbol == 'T' && (actualDimensionValue >= Dimensions::Point || actualDimensionValue == Dimensions::True))
			{
				return true;
			}
			if (requiredDimensionSymbol == 'F' && actualDimensionValue == Dimensions::False)
			{
				return true;
			}
			if (requiredDimensionSymbol == '0' && actualDimensionValue == Dimensions::Point)
			{
				return true;
			}
			if (requiredDimensionSymbol == '1' && actualDimensionValue == Dimensions::Curve)
			{
				return true;
			}
			if (requiredDimensionSymbol == '2' && actualDimensionValue == Dimensions::Surface)
			{
				return true;
			}
			return false;
		}

		bool IntersectionMatrix::Matches(String ^actualDimensionSymbols, String ^requiredDimensionSymbols)
		{
			IntersectionMatrix ^m = gcnew IntersectionMatrix(actualDimensionSymbols);
			return m->Matches(requiredDimensionSymbols);
		}

		void IntersectionMatrix::Set(Locations row, Locations column, Dimensions dimensionValue)
		{
			matrix[safe_cast<int>(row), safe_cast<int>(column)] = dimensionValue;
		}

		void IntersectionMatrix::Set(String ^dimensionSymbols)
		{
			for (int i = 0; i < dimensionSymbols->Length; i++)
			{
				int row = i / 3;
				int col = i % 3;
				matrix[row,col] = Dimension::ToDimensionValue(dimensionSymbols[i]);
			}
		}

		void IntersectionMatrix::SetAtLeast(Locations row, Locations column, Dimensions minimumDimensionValue)
		{
			if (matrix[safe_cast<int>(row), safe_cast<int>(column)] < minimumDimensionValue)
			{
				matrix[safe_cast<int>(row), safe_cast<int>(column)] = minimumDimensionValue;
			}
		}

		void IntersectionMatrix::SetAtLeastIfValid(Locations row, Locations column, Dimensions minimumDimensionValue)
		{
			if (row >= Locations::Interior && column >= Locations::Interior)
			{
				SetAtLeast(row, column, minimumDimensionValue);
			}
		}

		void IntersectionMatrix::SetAtLeast(String ^minimumDimensionSymbols)
		{
			for (int i = 0; i < minimumDimensionSymbols->Length; i++)
			{
				int row = i / 3;
				int col = i % 3;
				SetAtLeast(safe_cast<Locations>(row), safe_cast<Locations>(col), Dimension::ToDimensionValue(minimumDimensionSymbols[i]));
			}
		}

		void IntersectionMatrix::SetAll(Dimensions dimensionValue)
		{
			for (int ai = 0; ai < 3; ai++)
			{
				for (int bi = 0; bi < 3; bi++)
				{
					matrix[ai,bi] = dimensionValue;
				}
			}
		}

		Dimensions IntersectionMatrix::Get(Locations row, Locations column)
		{
			return matrix[safe_cast<int>(row), safe_cast<int>(column)];
		}

		Dimensions IntersectionMatrix::default::get(Locations row, Locations column)
		{
			return Get(row, column);
		}

		void IntersectionMatrix::default::set(Locations row, Locations column, Dimensions value)
		{
			Set(row, column, value);
		}

		bool IntersectionMatrix::IsDisjoint()
		{
			return matrix[safe_cast<int>(Locations::Interior),safe_cast<int>(Locations::Interior)] == Dimensions::False && matrix[safe_cast<int>(Locations::Interior),safe_cast<int>(Locations::Boundary)] == Dimensions::False && matrix[safe_cast<int>(Locations::Boundary),safe_cast<int>(Locations::Interior)] == Dimensions::False && matrix[safe_cast<int>(Locations::Boundary),safe_cast<int>(Locations::Boundary)] == Dimensions::False;
		}

		bool IntersectionMatrix::IsIntersects()
		{
			return !IsDisjoint();
		}

		bool IntersectionMatrix::IsTouches(Dimensions dimensionOfGeometryA, Dimensions dimensionOfGeometryB)
		{
			if (dimensionOfGeometryA > dimensionOfGeometryB)
			{
				//no need to get transpose because pattern matrix is symmetrical
				return IsTouches(dimensionOfGeometryB, dimensionOfGeometryA);
			}

			if ((dimensionOfGeometryA == Dimensions::Surface && dimensionOfGeometryB == Dimensions::Surface) || (dimensionOfGeometryA == Dimensions::Curve && dimensionOfGeometryB == Dimensions::Curve) || (dimensionOfGeometryA == Dimensions::Curve && dimensionOfGeometryB == Dimensions::Surface) || (dimensionOfGeometryA == Dimensions::Point && dimensionOfGeometryB == Dimensions::Surface) || (dimensionOfGeometryA == Dimensions::Point && dimensionOfGeometryB == Dimensions::Curve))
			{
				return matrix[safe_cast<int>(Locations::Interior),safe_cast<int>(Locations::Interior)] == Dimensions::False && (Matches(matrix[safe_cast<int>(Locations::Interior), safe_cast<int>(Locations::Boundary)], 'T') || Matches(matrix[safe_cast<int>(Locations::Boundary), safe_cast<int>(Locations::Interior)], 'T') || Matches(matrix[safe_cast<int>(Locations::Boundary), safe_cast<int>(Locations::Boundary)], 'T'));
			}

			return false;
		}

		bool IntersectionMatrix::IsCrosses(Dimensions dimensionOfGeometryA, Dimensions dimensionOfGeometryB)
		{
			if ((dimensionOfGeometryA == Dimensions::Point && dimensionOfGeometryB == Dimensions::Curve) || (dimensionOfGeometryA == Dimensions::Point && dimensionOfGeometryB == Dimensions::Surface) || (dimensionOfGeometryA == Dimensions::Curve && dimensionOfGeometryB == Dimensions::Surface))
			{
				return Matches(matrix[safe_cast<int>(Locations::Interior), safe_cast<int>(Locations::Interior)], 'T') && Matches(matrix[safe_cast<int>(Locations::Interior), safe_cast<int>(Locations::Exterior)], 'T');
			}

			if ((dimensionOfGeometryA == Dimensions::Curve && dimensionOfGeometryB == Dimensions::Point) || (dimensionOfGeometryA == Dimensions::Surface && dimensionOfGeometryB == Dimensions::Point) || (dimensionOfGeometryA == Dimensions::Surface && dimensionOfGeometryB == Dimensions::Curve))
			{
				return Matches(matrix[safe_cast<int>(Locations::Interior), safe_cast<int>(Locations::Interior)], 'T') && Matches(matrix[safe_cast<int>(Locations::Exterior), safe_cast<int>(Locations::Interior)], 'T');
			}

			if (dimensionOfGeometryA == Dimensions::Curve && dimensionOfGeometryB == Dimensions::Curve)
			{
				return matrix[safe_cast<int>(Locations::Interior),safe_cast<int>(Locations::Interior)] == (TopoGraphicxGIS::Geometries::Dimensions)0;
			}

			return false;
		}

		bool IntersectionMatrix::IsWithin()
		{
			return Matches(matrix[safe_cast<int>(Locations::Interior),safe_cast<int>(Locations::Interior)], 'T') && matrix[safe_cast<int>(Locations::Interior), safe_cast<int>(Locations::Exterior)] == Dimensions::False && matrix[safe_cast<int>(Locations::Boundary), safe_cast<int>(Locations::Exterior)] == Dimensions::False;
		}

		bool IntersectionMatrix::IsContains()
		{
			return Matches(matrix[safe_cast<int>(Locations::Interior), safe_cast<int>(Locations::Interior)], 'T') && matrix[safe_cast<int>(Locations::Exterior), safe_cast<int>(Locations::Interior)] == Dimensions::False && matrix[safe_cast<int>(Locations::Exterior), safe_cast<int>(Locations::Boundary)] == Dimensions::False;
		}

		bool IntersectionMatrix::IsCovers()
		{
			bool hasPointInCommon = Matches(matrix[safe_cast<int>(Locations::Interior), safe_cast<int>(Locations::Interior)], 'T') || Matches(matrix[safe_cast<int>(Locations::Interior), safe_cast<int>(Locations::Boundary)], 'T') || Matches(matrix[safe_cast<int>(Locations::Boundary), safe_cast<int>(Locations::Interior)], 'T') || Matches(matrix[safe_cast<int>(Locations::Boundary), safe_cast<int>(Locations::Boundary)], 'T');

			return hasPointInCommon && matrix[safe_cast<int>(Locations::Exterior), safe_cast<int>(Locations::Interior)] == Dimensions::False && matrix[safe_cast<int>(Locations::Exterior), safe_cast<int>(Locations::Boundary)] == Dimensions::False;
		}

		bool IntersectionMatrix::IsEquals(Dimensions dimensionOfGeometryA, Dimensions dimensionOfGeometryB)
		{
			if (dimensionOfGeometryA != dimensionOfGeometryB)
			{
				return false;
			}

			return Matches(matrix[safe_cast<int>(Locations::Interior),safe_cast<int>(Locations::Interior)], 'T') && matrix[safe_cast<int>(Locations::Exterior), safe_cast<int>(Locations::Interior)] == Dimensions::False && matrix[safe_cast<int>(Locations::Interior), safe_cast<int>(Locations::Exterior)] == Dimensions::False && matrix[safe_cast<int>(Locations::Exterior), safe_cast<int>(Locations::Boundary)] == Dimensions::False && matrix[safe_cast<int>(Locations::Boundary), safe_cast<int>(Locations::Exterior)] == Dimensions::False;
		}

		bool IntersectionMatrix::IsOverlaps(Dimensions dimensionOfGeometryA, Dimensions dimensionOfGeometryB)
		{
			if ((dimensionOfGeometryA == Dimensions::Point && dimensionOfGeometryB == Dimensions::Point) || (dimensionOfGeometryA == Dimensions::Surface && dimensionOfGeometryB == Dimensions::Surface))
			{
				return Matches(matrix[safe_cast<int>(Locations::Interior), safe_cast<int>(Locations::Interior)], 'T') && Matches(matrix[safe_cast<int>(Locations::Interior), safe_cast<int>(Locations::Exterior)], 'T') && Matches(matrix[safe_cast<int>(Locations::Exterior), safe_cast<int>(Locations::Interior)], 'T');
			}

			if (dimensionOfGeometryA == Dimensions::Curve && dimensionOfGeometryB == Dimensions::Curve)
			{
				return matrix[safe_cast<int>(Locations::Interior), safe_cast<int>(Locations::Interior)] == Dimensions::Curve && Matches(matrix[safe_cast<int>(Locations::Interior), safe_cast<int>(Locations::Exterior)], 'T') && Matches(matrix[safe_cast<int>(Locations::Exterior), safe_cast<int>(Locations::Interior)], 'T');
			}

			return false;
		}

		bool IntersectionMatrix::Matches(String ^requiredDimensionSymbols)
		{
			if (requiredDimensionSymbols->Length != 9)
			{
				throw gcnew ArgumentException("Should be length 9: " + requiredDimensionSymbols);
			}

			for (int ai = 0; ai < 3; ai++)
			{
				for (int bi = 0; bi < 3; bi++)
				{
					if (!Matches(matrix[ai,bi], requiredDimensionSymbols[3 * ai + bi]))
					{
						return false;
					}
				}
			}
			return true;
		}

		IIntersectionMatrix ^IntersectionMatrix::Transpose()
		{
			Dimensions temp = matrix[1, 0];
			matrix[1, 0] = matrix[0, 1];
			matrix[0, 1] = temp;

			temp = matrix[2, 0];
			matrix[2, 0] = matrix[0, 2];
			matrix[0, 2] = temp;

			temp = matrix[2, 1];
			matrix[2, 1] = matrix[1, 2];
			matrix[1, 2] = temp;

			return this;
		}

		String ^IntersectionMatrix::ToString()
		{
			StringBuilder ^buf = gcnew StringBuilder("123456789");
			for (int ai = 0; ai < 3; ai++)
			{
				for (int bi = 0; bi < 3; bi++)
				{
					buf[3 * ai + bi] = Dimension::ToDimensionSymbol(matrix[ai,bi]);
				}
			}
			return buf->ToString();
		}
	}
}
