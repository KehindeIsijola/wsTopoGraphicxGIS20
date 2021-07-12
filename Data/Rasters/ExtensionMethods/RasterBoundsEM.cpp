#include "RasterBoundsEM.h"
#include "../IRasterBounds.h"
#include "../RCIndex.h"
#include "../RasterBounds.h"

using namespace System;
using namespace System::Collections::Generic;
using namespace System::Drawing;
using namespace System::Text;
using namespace TopoGraphicxGIS;
using namespace TopoGraphicxGIS::Main;
using namespace TopoGraphicxGIS::Data;
using namespace TopoGraphicxGIS::Drawing;
using namespace TopoGraphicxGIS::Geometries;
using namespace System::IO;
namespace TopoGraphicxGIS
{
	namespace Data
	{

		double RasterBoundsEM::Area(IRasterBounds ^self)
		{
			if (self == nullptr)
			{
				return -1;
			}
			return self->Width * self->Height;
		}

		double RasterBoundsEM::Bottom(IRasterBounds ^self)
		{
			return self->Y - self->Height;
		}

		void RasterBoundsEM::ExpandBy(IRasterBounds ^self, double distance)
		{
			self->X -= distance;
			self->Y += distance;
			self->Width += distance * 2;
			self->Height += distance * 2;
			// the maximum is now the minimum etc.
		}

		double RasterBoundsEM::Left(IRasterBounds ^self)
		{
			return self->X;
		}

		double RasterBoundsEM::Right(IRasterBounds ^self)
		{
			return self->X + self->Width;
		}

		double RasterBoundsEM::Top(IRasterBounds ^self)
		{
			return self->Y;
		}

		void RasterBoundsEM::OpenWorldFile(IRasterBounds ^bounds, String ^filename)
		{
			bounds->WorldFile = filename;
			array<double> ^affine = gcnew array<double>(6);

			StreamReader ^sr = gcnew StreamReader(filename);

			affine[1] = double::Parse(sr->ReadLine()); // Dx
			affine[2] = double::Parse(sr->ReadLine()); // Skew X
			affine[4] = double::Parse(sr->ReadLine()); // Skew Y
			affine[5] = double::Parse(sr->ReadLine()); // Dy
			affine[0] = double::Parse(sr->ReadLine()); // Top Left X
			affine[3] = double::Parse(sr->ReadLine()); // Top Left Y
			bounds->AffineCoefficients = affine;
			sr->Close();
		}

		void RasterBoundsEM::SaveWorldFile(IRasterBounds ^bounds)
		{
			StreamWriter ^sw = gcnew StreamWriter(bounds->WorldFile);
			array<double> ^affine = bounds->AffineCoefficients;
			sw->WriteLine(affine[1].ToString()); // Dx
			sw->WriteLine(affine[2].ToString()); // rotation X
			sw->WriteLine(affine[4].ToString()); // rotation Y
			sw->WriteLine(affine[5].ToString()); // Dy
			sw->WriteLine(affine[0].ToString()); // Top Left X
			sw->WriteLine(affine[3].ToString()); // Top Left Y
			sw->Close();
		}

		Coordinate ^RasterBoundsEM::CellCenter_ToProj(IRasterBounds ^bounds, int row, int column)
		{
			array<double> ^affine = bounds->AffineCoefficients;
			double x = affine[0] + affine[1] * column + affine[2] * row;
			double y = affine[3] + affine[4] * column + affine[5] * row;
			return gcnew Coordinate(x, y);
		}

		Coordinate ^RasterBoundsEM::CellTopLeft_ToProj(IRasterBounds ^bounds, int row, int column)
		{
			array<double> ^affine = bounds->AffineCoefficients;
			double x = affine[0] + affine[1] * (safe_cast<double>(column) - 0.5) + affine[2] * (safe_cast<double>(row) - 0.5);
			double y = affine[3] + affine[4] * (safe_cast<double>(column) - 0.5) + affine[5] * (safe_cast<double>(row) - 0.5);
			return gcnew Coordinate(x, y);
		}

		Coordinate ^RasterBoundsEM::CellTopRight_ToProj(IRasterBounds ^bounds, int row, int column)
		{
			array<double> ^affine = bounds->AffineCoefficients;
			double x = affine[0] + affine[1] * (safe_cast<double>(column) + 0.5) + affine[2] * (safe_cast<double>(row) - 0.5);
			double y = affine[3] + affine[4] * (safe_cast<double>(column) + 0.5) + affine[5] * (safe_cast<double>(row) - 0.5);
			return gcnew Coordinate(x, y);
		}

		Coordinate ^RasterBoundsEM::CellBottomLeft_ToProj(IRasterBounds ^bounds, int row, int column)
		{
			array<double> ^affine = bounds->AffineCoefficients;
			double x = affine[0] + affine[1] * (safe_cast<double>(column) - 0.5) + affine[2] * (safe_cast<double>(row) + 0.5);
			double y = affine[3] + affine[4] * (safe_cast<double>(column) - 0.5) + affine[5] * (safe_cast<double>(row) + 0.5);
			return gcnew Coordinate(x, y);
		}

		Coordinate ^RasterBoundsEM::CellBottomRight_ToProj(IRasterBounds ^bounds, int row, int column)
		{
			array<double> ^affine = bounds->AffineCoefficients;
			double x = affine[0] + affine[1] * (safe_cast<double>(column) + 0.5) + affine[2] * (safe_cast<double>(row) + 0.5);
			double y = affine[3] + affine[4] * (safe_cast<double>(column) + 0.5) + affine[5] * (safe_cast<double>(row) + 0.5);
			return gcnew Coordinate(x, y);
		}

		RcIndex RasterBoundsEM::ProjToCell(IRasterBounds ^bounds, Coordinate ^location)
		{
			array<double> ^c = bounds->AffineCoefficients;
			int iRow, iCol;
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
			iRow = safe_cast<int>(Math::Round(rw));
			iCol = safe_cast<int>(Math::Round(cl));
			return RcIndex(iRow, iCol);
		}

		IRasterBounds ^RasterBoundsEM::ResampleTransform(IRasterBounds ^bounds, int numRows, int numColumns)
		{
			array<double> ^affine = bounds->AffineCoefficients;
			array<double> ^result = gcnew array<double>(6);
			double oldNumRows = bounds->NumRows;
			double oldNumColumns = bounds->NumColumns;
			result[0] = affine[0]; // Top Left X
			result[3] = affine[3]; // Top Left Y
			result[1] = affine[1] * oldNumColumns / numColumns; // dx
			result[5] = affine[5] * oldNumRows / numRows; // dy
			result[2] = affine[2] * oldNumRows / numRows; // skew x
			result[4] = affine[4] * oldNumColumns / numColumns; // skew y
			return gcnew RasterBounds(numRows, numColumns, result);
		}

		void RasterBoundsEM::SaveAs(IRasterBounds ^bounds, String ^filename)
		{
			bounds->WorldFile = filename;
			bounds->Save();
		}

		System::Drawing::Drawing2D::Matrix ^RasterBoundsEM::Get_AffineMatrix(IRasterBounds ^bounds)
		{
			array<double> ^affine = bounds->AffineCoefficients;
			return gcnew System::Drawing::Drawing2D::Matrix(Convert::ToSingle(affine[0]), Convert::ToSingle(affine[2]), Convert::ToSingle(affine[4]), Convert::ToSingle(affine[3]), Convert::ToSingle(affine[1]), Convert::ToSingle(affine[5])); // CellHeight

		}

		void RasterBoundsEM::Set_AffineMatrix(IRasterBounds ^bounds, System::Drawing::Drawing2D::Matrix ^matrix)
		{
			array<double> ^affine = gcnew array<double>(6);
			affine[0] = Double::Parse(matrix->Elements[0].ToString()); // XShift
			affine[2] = Double::Parse(matrix->Elements[1].ToString()); // RotationX
			affine[4] = Double::Parse(matrix->Elements[2].ToString()); // RotationY
			affine[3] = Double::Parse(matrix->Elements[3].ToString()); // YShift
			affine[1] = Double::Parse(matrix->Elements[4].ToString()); // CellWidth
			affine[5] = Double::Parse(matrix->Elements[5].ToString()); // CellHeight
		}

		Coordinate ^RasterBoundsEM::BottomLeft(IRasterBounds ^bounds)
		{
			array<double> ^affine = bounds->AffineCoefficients;
			int numRows = bounds->NumRows;
			// X' = [0] + [1] * Column + [2] * Row
			// Y' = [3] + [4] * Column + [5] * Row 
			double x = affine[0] + numRows * affine[2];
			double y = affine[3] + numRows * affine[5];
			return gcnew Coordinate(x, y);
		}

		Coordinate ^RasterBoundsEM::BottomRight(IRasterBounds ^bounds)
		{
			array<double> ^affine = bounds->AffineCoefficients;
			double numRows = bounds->NumRows;
			double numColumns = bounds->NumColumns;
			// X' = [0] + [1] * Column + [2] * Row
			// Y' = [3] + [4] * Column + [5] * Row 
			double x = affine[0] + numColumns * affine[1] + numRows * affine[2];
			double y = affine[3] + numColumns * affine[4] + numRows * affine[5];
			return gcnew Coordinate(x, y);

		}

		Coordinate ^RasterBoundsEM::TopLeft(IRasterBounds ^bounds)
		{
			array<double> ^affine = bounds->AffineCoefficients;
			// X' = [0] + [1] * Column + [2] * Row
			// Y' = [3] + [4] * Column + [5] * Row 
			double x = affine[0];
			double y = affine[3];
			return gcnew Coordinate(x, y);
		}

		Coordinate ^RasterBoundsEM::TopRight(IRasterBounds ^bounds)
		{
			array<double> ^affine = bounds->AffineCoefficients;
			double numColumns = bounds->NumColumns;
			// X' = [0] + [1] * Column + [2] * Row
			// Y' = [3] + [4] * Column + [5] * Row 
			double x = affine[0] + numColumns * affine[1];
			double y = affine[3] + numColumns * affine[4];
			return gcnew Coordinate(x, y);

		}
	}
}
