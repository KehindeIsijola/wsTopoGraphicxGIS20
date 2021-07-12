#include "LayoutBitmap.h"
#include "../LayoutEnums.h"

using namespace System;
using namespace System::Drawing;
using namespace System::Drawing::Design;
using namespace System::ComponentModel;
namespace TopoGraphicxGIS
{
	namespace Layout
	{
		namespace Elements
		{

			bool LayoutBitmap::PreserveAspectRatio::get()
			{
				return _preserveAspectRatio;
			}

			void LayoutBitmap::PreserveAspectRatio::set(bool value)
			{
				_preserveAspectRatio = value;
				UpdateThumbnail();
				OnInvalidate();
			}

			String ^LayoutBitmap::Filename::get()
			{
				return _filename;
			}

			void LayoutBitmap::Filename::set(String ^value)
			{
				try
				{
					gcnew Bitmap(value);
					_filename = value;
					if (_bitmap != nullptr)
					{
						delete _bitmap;
					}
					_bitmap = gcnew Bitmap(_filename);
				}
				catch (...)
				{
					_filename = "";
				}
				UpdateThumbnail();
				OnInvalidate();
			}

			bool LayoutBitmap::Draft::get()
			{
				return _draft;
			}

			void LayoutBitmap::Draft::set(bool value)
			{
				_draft = value;
				if (_draft)
				{
					if (_bitmap != nullptr)
					{
						delete _bitmap;
					}
					_bitmap = nullptr;
				}
				else
				{
					if (System::IO::File::Exists(_filename))
					{
						_bitmap = gcnew Bitmap(_filename);
					}
				}
				OnInvalidate();
			}

			LayoutBitmap::LayoutBitmap()
			{
				ResizeStyle = ResizeStyle::HandledInternally;
				_preserveAspectRatio = true;
				Name = "Bitmap";
				_draft = true;
				_filename = "";
				ResizeStyle = ResizeStyle::StretchToFit;
			}

			void LayoutBitmap::Draw(Graphics ^g, bool printing)
			{
				//When printing we use this code
				if (printing)
				{
					Bitmap ^original = gcnew Bitmap(_filename);
					if (_preserveAspectRatio)
					{
						if ((Size->Width / original->Width) < (Size->Height / original->Height))
						{
							g->DrawImage(original, gcnew RectangleF(LocationF->X, LocationF->Y, Size->Width, Size->Width * original->Height / original->Width));
						}
						else
						{
							g->DrawImage(original, gcnew RectangleF(LocationF->X, LocationF->Y, Size->Height * original->Width / original->Height, Size->Height));
						}
					}
					else
					{
						g->DrawImage(original, gcnew RectangleF(LocationF->X, LocationF->Y, Size->Width, Size->Height));
					}
					delete original;
					return;
				}

				if (Resizing == false && Draft)
				{
					if (System::IO::File::Exists(_filename))
					{
						if ((_bitmap == nullptr) || (_bitmap != nullptr && _bitmap->Width != Convert::ToInt32(Size->Width)))
						{
							Bitmap ^original = gcnew Bitmap(_filename);
							if (_bitmap != nullptr)
							{
								delete _bitmap;
							}
							_bitmap = gcnew Bitmap(Convert::ToInt32(Size->Width), Convert::ToInt32(Size->Width * original->Height / original->Width), System::Drawing::Imaging::PixelFormat::Format32bppArgb);
							Graphics ^graph = Graphics::FromImage(_bitmap);
							graph->DrawImage(original, 0, 0, _bitmap->Width, _bitmap->Height);
							delete original;
							delete graph;
						}
					}
				}

				if (_bitmap == nullptr)
				{
					return;
				}
				if (_preserveAspectRatio)
				{
					if ((Size->Width / _bitmap->Width) < (Size->Height / _bitmap->Height))
					{
						g->DrawImage(_bitmap, gcnew RectangleF(LocationF->X, LocationF->Y, Size->Width, Size->Width * _bitmap->Height / _bitmap->Width));
					}
					else
					{
						g->DrawImage(_bitmap, gcnew RectangleF(LocationF->X, LocationF->Y, Size->Height * _bitmap->Width / _bitmap->Height, Size->Height));
					}
				}
				else
				{
					g->DrawImage(_bitmap, gcnew RectangleF(LocationF->X, LocationF->Y, Size->Width, Size->Height));
				}
			}
		}
	}
}
