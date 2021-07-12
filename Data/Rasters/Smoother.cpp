#include "Smoother.h"

using namespace System;
using namespace System::Collections::Generic;
using namespace System::Drawing;
using namespace System::Text;
using namespace TopoGraphicxGIS;
using namespace TopoGraphicxGIS::Main;
using namespace TopoGraphicxGIS::Data;
using namespace TopoGraphicxGIS::Drawing;
using namespace TopoGraphicxGIS::Geometries;
using namespace System::Drawing::Imaging;
namespace TopoGraphicxGIS
{
	namespace Data
	{

		Byte Smoother::ARGB::ToByte(int val)
		{
			if (val > 255)
			{
				val = 255;
			}
			if (val < 0)
			{
				val = 0;
			}
			return Convert::ToByte(val);
		}

		Smoother::Smoother(BitmapData ^inBmpData, array<Byte> ^inRgbData, IProgressHandler ^progHandler)
		{
			_bmpData = inBmpData;
			_rgbData = inRgbData;
			_result = gcnew array<Byte>(inRgbData->Length);
			pm = gcnew ProgressMeter(progHandler, "Smoothing Image", inBmpData->Height);
		}

		array<Byte> ^Smoother::Smooth()
		{
			for (int row = 0; row < _bmpData->Height; row++)
			{
				for (int col = 0; col < _bmpData->Width; col++)
				{
					DoSmooth(row, col);
				}
				pm->CurrentValue = row;
			}
			return _result;
		}

		void Smoother::DoSmooth(int row, int col)
		{
			ARGB sum = ARGB();
			for (int y = -1; y < 2; y++)
			{
				for (int x = -1; x < 2; x++)
				{
					ARGB inValue = GetColor(row + y, col + x);
					sum.A += inValue.A;
					sum.B += inValue.B;
					sum.G += inValue.G;
					sum.R += inValue.R;
				}
			}
			sum.A = sum.A / 9;
			sum.B = sum.B / 9;
			sum.G = sum.G / 9;
			sum.R = sum.R / 9;
			PutColor(row, col, sum);
		}

		Smoother::ARGB Smoother::GetColor(int row, int col)
		{
			ARGB result = ARGB();
			if (row < 0)
			{
				row = 0;
			}
			if (col < 0)
			{
				col = 0;
			}
			if (row >= _bmpData->Height)
			{
				row = _bmpData->Height - 1;
			}
			if (col >= _bmpData->Width)
			{
				col = _bmpData->Width - 1;
			}
			int offset = row * _bmpData->Stride + col * 4;
			result.B = safe_cast<int>(_rgbData[offset]);
			result.G = safe_cast<int>(_rgbData[offset + 1]);
			result.R = safe_cast<int>(_rgbData[offset + 2]);
			result.A = safe_cast<int>(_rgbData[offset + 3]);
			return result;
		}

		void Smoother::PutColor(int row, int col, ARGB color)
		{
			int offset = row * _bmpData->Stride + col * 4;
			_result[offset] = color.ToByte(color.B);
			_result[offset + 1] = color.ToByte(color.G);
			_result[offset + 2] = color.ToByte(color.R);
			_result[offset + 3] = color.ToByte(color.A);
		}
	}
}
