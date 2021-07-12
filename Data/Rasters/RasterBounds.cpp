#include "RasterBounds.h"

using namespace System;
using namespace System::ComponentModel;
using namespace System::IO;
using namespace TopoGraphicxGIS::Geometries;
namespace TopoGraphicxGIS
{
	namespace Data
	{

		RasterBounds::RasterBounds()
		{
			_affine = gcnew array<double>(6);
		}

		RasterBounds::RasterBounds(int numRows, int numColumns, String ^worldFileName)
		{
			_numRows = numRows;
			_numColumns = numColumns;
			_affine = gcnew array<double>(6);
			Open(worldFileName);
		}

		RasterBounds::RasterBounds(int numRows, int numColumns, array<double> ^affineCoefficients)
		{
			_affine = affineCoefficients;
			_numRows = numRows;
			_numColumns = numColumns;
		}

		RasterBounds::RasterBounds(int numRows, int numColumns, IEnvelope ^bounds)
		{
			_affine = gcnew array<double>(6);
			_numRows = numRows;
			_numColumns = numColumns;
			Envelope = bounds;
		}

		Object ^RasterBounds::Clone()
		{
			return MemberwiseClone();
		}

		RasterBounds ^RasterBounds::Copy()
		{
			RasterBounds ^result = dynamic_cast<RasterBounds^>(MemberwiseClone());
			result->AffineCoefficients = gcnew array<double>(6);
			for (int i = 0; i < 6; i++)
			{
				result->AffineCoefficients[i] = _affine[i];
			}
			return result;
		}

		IRasterBounds ^RasterBounds::IRasterBounds_Copy()
		{
			return dynamic_cast<IRasterBounds^>(Copy());
		}

		void RasterBounds::Open(String ^filename)
		{
			this->OpenWorldFile(filename);
		}

		void RasterBounds::Save()
		{
			this->SaveWorldFile();
		}

		array<double> ^RasterBounds::AffineCoefficients::get()
		{
			return _affine;
		}

		void RasterBounds::AffineCoefficients::set(array<double> ^value)
		{
			_affine = value;
			OnBoundsChanged();
		}

		double RasterBounds::CellWidth::get()
		{
			array<double> ^affine = AffineCoefficients;
			// whatever sign the coefficients are, they only increase the cell width
			return Math::Abs(affine[1]) + Math::Abs(affine[2]);
		}

		void RasterBounds::CellWidth::set(double value)
		{
			array<double> ^affine = AffineCoefficients;
			double columnFactor = affine[1] / CellWidth;
			double rowFactor = affine[2] / CellWidth;
			affine[1] = Math::Sign(affine[1]) * value * columnFactor;
			affine[2] = Math::Sign(affine[2]) * value * rowFactor;
			AffineCoefficients = affine; // use the setter for overriding classes
		}

		double RasterBounds::CellHeight::get()
		{
			array<double> ^affine = AffineCoefficients;
			// whatever sign the coefficients are, they only increase the cell hight
			return Math::Abs(affine[4]) + Math::Abs(affine[5]);
		}

		void RasterBounds::CellHeight::set(double value)
		{
			array<double> ^affine = AffineCoefficients;
			double columnFactor = affine[4] / CellWidth;
			double rowFactor = affine[5] / CellWidth;
			affine[4] = Math::Sign(affine[4]) * value * columnFactor;
			affine[5] = Math::Sign(affine[5]) * value * rowFactor;
			AffineCoefficients = affine; // use the setter for overriding classes
		}

		IEnvelope ^RasterBounds::Envelope::get()
		{
			array<double> ^affine = AffineCoefficients;
			if (affine[1] == 0 || affine[5] == 0)
			{
				return nullptr;
			}
			return gcnew Envelope(this->Left(), this->Right(), this->Top(), this->Bottom());
		}

		void RasterBounds::Envelope::set(IEnvelope ^value)
		{
			// Preserve the skew, but translate and scale to fit the envelope.
			if (value != nullptr)
			{
				X = value->X;
				Y = value->Y;
				Width = value->Width;
				Height = value->Height;
			}
		}

		double RasterBounds::Height::get()
		{
			return Math::Abs(_affine[4]) * NumColumns + Math::Abs(_affine[5]) * NumRows;
		}

		void RasterBounds::Height::set(double value)
		{
			if (Height == 0 && _numRows > 0)
			{
				_affine[5] = -(value / _numRows);
				_affine[4] = 0;
				return;
			}
			double columnFactor = NumColumns * Math::Abs(_affine[4]) / Height;
			double rowFactor = NumRows * Math::Abs(_affine[5]) / Height;
			double newColumnHeight = value * columnFactor;
			double newRowHeight = value * rowFactor;
			_affine[4] = Math::Sign(_affine[4]) * newColumnHeight / NumColumns;
			_affine[5] = Math::Sign(_affine[5]) * newRowHeight / NumRows;
		}

		int RasterBounds::NumRows::get()
		{
			return _numRows;
		}

		int RasterBounds::NumColumns::get()
		{
			return _numColumns;
		}

		double RasterBounds::Width::get()
		{
			return NumColumns * Math::Abs(_affine[1]) + NumRows * Math::Abs(_affine[2]);
		}

		void RasterBounds::Width::set(double value)
		{
			if (Width == 0 && _numColumns > 0)
			{
				_affine[1] = value / _numColumns;
				_affine[2] = 0;
				return;
			}
			double columnFactor = NumColumns * Math::Abs(_affine[1]) / Width;
			double rowFactor = NumRows * Math::Abs(_affine[2]) / Width;
			double newColumnWidth = value * columnFactor;
			double newRowWidth = value * rowFactor;
			_affine[1] = Math::Sign(_affine[1]) * newColumnWidth / NumColumns;
			_affine[2] = Math::Sign(_affine[2]) * newRowWidth / NumRows;
		}

		String ^RasterBounds::WorldFile::get()
		{
			return _worldFile;
		}

		void RasterBounds::WorldFile::set(String ^value)
		{
			_worldFile = value;
		}

		double RasterBounds::X::get()
		{
			double xMin = double::MaxValue;
			array<double> ^affine = AffineCoefficients; // in case this is an overridden property
			double nr = NumRows;
			double nc = NumColumns;

			// Because these coefficients can be negative, we can't make assumptions about what corner is furthest left.
			if (affine[0] < xMin)
			{
				xMin = affine[0]; // TopLeft;
			}
			if (affine[0] + nc * affine[1] < xMin)
			{
				xMin = affine[0] + nc * affine[1]; // TopRight;
			}
			if (affine[0] + nr * affine[2] < xMin)
			{
				xMin = affine[0] + nr * affine[2]; // BottomLeft;
			}
			if (affine[0] + nc * affine[1] + nr * affine[2] < xMin)
			{
				xMin = affine[0] + nc * affine[1] + nr * affine[2]; // BottomRight
			}

			// the coordinate thus far is the center of the cell.  The actual left is half a cell further left.
			return xMin - Math::Abs(affine[1]) / 2 - Math::Abs(affine[2]) / 2;

		}

		void RasterBounds::X::set(double value)
		{
			double dx = value - X;
			_affine[0] = _affine[0] + dx; // resetting affine[0] will shift everything else
		}

		double RasterBounds::Y::get()
		{
			double yMax = double::MinValue;
			array<double> ^affine = AffineCoefficients; // in case this is an overridden property
			double nr = NumRows;
			double nc = NumColumns;

			// Because these coefficients can be negative, we can't make assumptions about what corner is furthest left.
			if (affine[3] > yMax)
			{
				yMax = affine[3]; // TopLeft;
			}
			if (affine[3] + nc * affine[4] > yMax)
			{
				yMax = affine[3] + nc * affine[4]; // TopRight;
			}
			if (affine[3] + nr * affine[5] > yMax)
			{
				yMax = affine[3] + nr * affine[5]; // BottomLeft;
			}
			if (affine[3] + nc * affine[4] + nr * affine[5] > yMax)
			{
				yMax = affine[3] + nc * affine[4] + nr * affine[5]; // BottomRight
			}

			// the value thus far is at the center of the cell.  Return a value half a cell further
			return yMax + Math::Abs(affine[4]) / 2 + Math::Abs(affine[5]) / 2;
		}

		void RasterBounds::Y::set(double value)
		{
			double dy = value - Y;
			_affine[3] += dy; // resets the dY
		}

		void RasterBounds::OnBoundsChanged()
		{
			BoundsChanged(this, gcnew EventArgs());
		}
	}
}
