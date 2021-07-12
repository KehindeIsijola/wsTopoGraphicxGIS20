#include "BitmapGrid.h"

using namespace System;
using namespace System::Collections::Generic;
using namespace System::Drawing;
using namespace System::Text;
using namespace System::IO;
using namespace System::Data;
using namespace System::Drawing::Imaging;
using namespace TopoGraphicxGIS;
using namespace TopoGraphicxGIS::Main;
using namespace TopoGraphicxGIS::Data;
using namespace TopoGraphicxGIS::Drawing;
using namespace TopoGraphicxGIS::Geometries;
using namespace System::Runtime::InteropServices;
namespace TopoGraphicxGIS
{
	namespace Data
	{

		BitmapGrid::BitmapGridEnumerator::BitmapGridEnumerator(BitmapGrid ^parentGrid)
		{
			_values = parentGrid->Values;
			_stride = parentGrid->Stride;
			_height = parentGrid->Height;
			_width = parentGrid->Width;
		}

		Color BitmapGrid::BitmapGridEnumerator::Current::get()
		{
			return _current;
		}

		Object ^BitmapGrid::BitmapGridEnumerator::System_Collections_IEnumerator_Current::get()
		{
			return dynamic_cast<Object^>(_current);
		}

		BitmapGrid::BitmapGridEnumerator::~BitmapGridEnumerator()
		{
			// not sure we need to do anything here
		}

		bool BitmapGrid::BitmapGridEnumerator::MoveNext()
		{
			_column += 4;
			if (_column >= _width * 4)
			{
				_column = 0;
				_row += 1;
				if (_row >= _height)
				{
					return false;
				}
			}

			int b = safe_cast<int>(_values[_row * _stride + _column * 4]);
			int g = safe_cast<int>(_values[_row * _stride + _column * 4 + 1]);
			int r = safe_cast<int>(_values[_row * _stride + _column * 4 + 2]);
			int a = safe_cast<int>(_values[_row * _stride + _column * 4 + 3]);
			_current = Color::FromArgb(a, r, g, b);
			return true;
		}

		void BitmapGrid::BitmapGridEnumerator::Reset()
		{
			_row = 0;
			_column = 0;
		}

		BitmapGrid::BitmapGrid(Image ^source)
		{
			_bmp = ConvertToBitmap(source); // ensure we have a 32bpp format bitmap.

			BitmapToBytes();

		}

		BitmapGrid::BitmapGrid(int numRows, int numCols)
		{
			_bmp = gcnew Bitmap(numRows, numCols, PixelFormat::Format32bppArgb);
			BitmapToBytes();
		}

		BitmapGrid ^BitmapGrid::Copy()
		{
			// Since we are starting with the image, we need to ensure that the values are up to date
			Bitmap ^newBmp = dynamic_cast<Bitmap^>(BitmapImage->Clone());
			BitmapGrid ^result = gcnew BitmapGrid(newBmp);
			return result;
		}

		Object ^BitmapGrid::Clone()
		{
			return dynamic_cast<Object^>(Copy());
		}

		void BitmapGrid::Clear()
		{
			for (int i = 0; i < _values->Length; i++)
			{
				_values[i] = safe_cast<Byte>(0);
			}
		}

		BitmapGrid::~BitmapGrid()
		{
			delete _bmp;
		}

		void BitmapGrid::Fill(Color fillColor)
		{
			Byte a = fillColor.A;
			Byte r = fillColor.R;
			Byte g = fillColor.G;
			Byte b = fillColor.B;
			int stride = Stride;
			for (int row = 0; row < Height; row++)
			{
				for (int col = 0; col < Width; col++)
				{
					_values[row * stride + col * 4] = b;
					_values[row * stride + col * 4 + 1] = g;
					_values[row * stride + col * 4 + 2] = r;
					_values[row * stride + col * 4 + 3] = a;
				}
			}
		}

		Bitmap ^BitmapGrid::ConvertToBitmap(Image ^source)
		{
			Bitmap ^result;
			if (source->PixelFormat == PixelFormat::Format32bppArgb)
			{
				result = dynamic_cast<Bitmap^>(source);
				if (result != nullptr)
				{
					return result;
				}
			}
			result = gcnew Bitmap(source->Width, source->Height, PixelFormat::Format32bppArgb);
			Graphics ^g = Graphics::FromImage(result);
			g->DrawImageUnscaled(source, 0, 0);
			delete g;
			return result;
		}

		BitmapGrid ^BitmapGrid::Difference(BitmapGrid ^compare)
		{
			return DoDifference(compare, false);
		}

		BitmapGrid ^BitmapGrid::Difference(BitmapGrid ^compare, bool ignoreAlpha)
		{
			return DoDifference(compare, ignoreAlpha);
		}

		Color BitmapGrid::GetColor(int row, int col)
		{
			if (_values == nullptr || Stride == 0)
			{
				return Color::Empty;
			}
			int b = safe_cast<int>(_values[row * Stride + col * 4]);
			int g = safe_cast<int>(_values[row * Stride + col * 4 + 1]);
			int r = safe_cast<int>(_values[row * Stride + col * 4 + 2]);
			int a = safe_cast<int>(_values[row * Stride + col * 4 + 3]);
			return Color::FromArgb(a, r, g, b);
		}

		IEnumerator<Color> ^BitmapGrid::GetEnumerator()
		{
			return gcnew BitmapGridEnumerator(this);
		}

		System::Collections::IEnumerator ^BitmapGrid::System_Collections_IEnumerable_GetEnumerator()
		{
			return dynamic_cast<System::Collections::IEnumerator^>(gcnew BitmapGridEnumerator(this));
		}

		bool BitmapGrid::Matches(BitmapGrid ^otherGrid)
		{
			if (otherGrid->Width != Width)
			{
				return false;
			}
			if (otherGrid->Height != Height)
			{
				return false;
			}
			if (otherGrid->Stride != Stride)
			{
				return false;
			}
			array<Byte> ^otherValues = otherGrid->Values;
			for (int i = 0; i < otherValues->Length; i++)
			{
				if (_values[i] != otherValues[i])
				{
					return false;
				}
			}
			return true;
		}

		void BitmapGrid::Randomize()
		{
			Random ^rnd = gcnew Random(DateTime::Now.Millisecond);
			rnd->NextBytes(_values);
		}

		void BitmapGrid::SetColor(int row, int col, Color color)
		{
			if (_stride == 0 || _values == nullptr)
			{
				return;
			}
			_values[row * Stride + col * 4] = color.B;
			_values[row * Stride + col * 4 + 1] = color.G;
			_values[row * Stride + col * 4 + 2] = color.R;
			_values[row * Stride + col * 4 + 3] = color.A;
		}

		Bitmap ^BitmapGrid::BitmapImage::get()
		{
			BytesToBitmap();
			return _bmp;
		}

		void BitmapGrid::BitmapImage::set(Bitmap ^value)
		{
			_bmp = ConvertToBitmap(value);
			BitmapToBytes();
		}

		int BitmapGrid::Height::get()
		{
			if (_bmp == nullptr)
			{
				return 0;
			}
			return _bmp->Height;
		}

		int BitmapGrid::Stride::get()
		{
			return _stride;
		}

		array<Byte> ^BitmapGrid::Values::get()
		{
			return _values;
		}

		void BitmapGrid::Values::set(array<Byte> ^value)
		{
			_values = value;
		}

		int BitmapGrid::Width::get()
		{
			if (_bmp == nullptr)
			{
				return 0;
			}
			return _bmp->Width;
		}

		void BitmapGrid::BitmapToBytes()
		{
			// Lockbits gets fussy if we don't have a "saved" location for the bitmap
			MemoryStream ^ms = gcnew MemoryStream();
			_bmp->Save(ms, ImageFormat::Bmp);


			BitmapData ^bData = _bmp->LockBits(Rectangle(0, 0, _bmp->Width, _bmp->Height), ImageLockMode::ReadWrite, PixelFormat::Format32bppArgb);
			_stride = bData->Stride;
			_values = gcnew array<Byte>(bData->Height * bData->Stride);
			Marshal::Copy(bData->Scan0, _values, 0, bData->Height * bData->Stride);
			_bmp->UnlockBits(bData);
			ms->Close();
		}

		void BitmapGrid::BytesToBitmap()
		{
			Rectangle bnds = Rectangle(0, 0, Width, Height);
			BitmapData ^bData = _bmp->LockBits(bnds, ImageLockMode::ReadWrite, PixelFormat::Format32bppArgb);
			Marshal::Copy(_values, 0, bData->Scan0, _values->Length);
			_bmp->UnlockBits(bData);
		}

		BitmapGrid ^BitmapGrid::DoDifference(BitmapGrid ^compare, bool ignoreAlpha)
		{
			int h1 = Height;
			int w1 = Width;
			int h2 = compare->Height;
			int w2 = compare->Width;

			int minHeight = Math::Min(h1, h2);
			int maxHeight = Math::Max(h1, h2);
			int minWidth = Math::Min(w1, w2);
			int maxWidth = Math::Max(w1, w2);
			BitmapGrid ^result = gcnew BitmapGrid(maxWidth, maxHeight);
			array<Byte> ^compareValues = compare->Values;
			array<Byte> ^resultValues = result->Values;
			int stride1 = Stride;
			int stride2 = compare->Stride;
			int resStride = result->Stride;
			for (int row = 0; row < maxHeight; row++)
			{
				for (int col = 0; col < maxWidth; col++)
				{
					if (row < minHeight && col < minWidth) // Both have values
					{
						Byte a;
						if (ignoreAlpha == false)
						{
							a = safe_cast<Byte>(Math::Abs(compareValues[row * stride2 + col * 4 + 3] - _values[row * stride1 + col * 4 + 3]));
						}
						else
						{
							a = 255;
						}
						resultValues[row * resStride + col * 4] = safe_cast<Byte>(Math::Abs(compareValues[row * stride2 + col * 4] - _values[row * stride1 + col * 4]));
						resultValues[row * resStride + col * 4 + 1] = safe_cast<Byte>(Math::Abs(compareValues[row * stride2 + col * 4 + 1] - _values[row * stride1 + col * 4 + 1]));
						resultValues[row * resStride + col * 4 + 2] = safe_cast<Byte>(Math::Abs(compareValues[row * stride2 + col * 4 + 2] - _values[row * stride1 + col * 4 + 2]));
						resultValues[row * resStride + col * 4 + 3] = a;
					}
					else if ((row >= h1 || col >= w1) && (row >= h2 || col >= w2)) // neither image has values, but the difference here is zero.
					{
						resultValues[row * resStride + col * 4] = safe_cast<Byte>(0);
						resultValues[row * resStride + col * 4 + 1] = safe_cast<Byte>(0);
						resultValues[row * resStride + col * 4 + 2] = safe_cast<Byte>(0);
						resultValues[row * resStride + col * 4 + 3] = safe_cast<Byte>(0);
					}
					else if (row < h1 && col < w1) // This image has values here but the compare grid doesn't
					{
						resultValues[row * resStride + col * 4] = _values[row * stride1 + col * 4];
						resultValues[row * resStride + col * 4 + 1] = _values[row * stride1 + col * 4 + 1];
						resultValues[row * resStride + col * 4 + 2] = _values[row * stride1 + col * 4 + 2];
						resultValues[row * resStride + col * 4 + 3] = _values[row * stride1 + col * 4 + 3];
					}
					else if (row < h2 && col < w2) // The compare grid has values here but this grid doesn't
					{
						resultValues[row * resStride + col * 4] = compareValues[row * stride2 + col * 4];
						resultValues[row * resStride + col * 4 + 1] = compareValues[row * stride2 + col * 4 + 1];
						resultValues[row * resStride + col * 4 + 2] = compareValues[row * stride2 + col * 4 + 2];
						resultValues[row * resStride + col * 4 + 3] = compareValues[row * stride2 + col * 4 + 3];
					}
				}

			}
			return result;

		}
	}
}
