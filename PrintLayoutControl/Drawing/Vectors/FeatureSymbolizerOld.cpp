#include "FeatureSymbolizerOld.h"
#include "../LegendType.h"
#include "../SymbolModes.h"

using namespace System;
using namespace System::ComponentModel;
using namespace System::Drawing;
using namespace System::Drawing::Drawing2D;
using namespace TopoGraphicxGIS::Main;
namespace TopoGraphicxGIS
{
	namespace Drawing
	{

		FeatureSymbolizerOld::FeatureSymbolizerOld()
		{




			// Use the property to also set FillColor
			_fillColor = Global::RandomColor();
			_fillBrush = gcnew SolidBrush(_fillColor);
			_opacity = 1.0f;
			_isVisible = true; // This is boolean and should be true by default
			_smoothing = SmoothingMode::AntiAlias;
			LegendType = LegendTypes::Symbol;
			LegendItem::LegendSymbolMode = SymbolModes::Symbol;
		}

		void FeatureSymbolizerOld::Draw(Graphics ^g, Rectangle ^target)
		{
			g->FillRectangle(FillBrush, target);
			g->DrawRectangle(Pens::Black, target);
		}

		Size ^FeatureSymbolizerOld::GetLegendSymbolSize()
		{
			return gcnew Size(16, 16);
		}

		Color ^FeatureSymbolizerOld::FillColor::get()
		{
			return _fillColor;
		}

		void FeatureSymbolizerOld::FillColor::set(Color ^value)
		{
			_fillColor = value;
			_fillBrush = gcnew SolidBrush(value);

		}

		Brush ^FeatureSymbolizerOld::FillBrush::get()
		{
			return _fillBrush;
		}

		void FeatureSymbolizerOld::FillBrush::set(Brush ^value)
		{
			_fillBrush = value;
			if (dynamic_cast<SolidBrush^>(value) != nullptr)
			{
				_fillColor = (safe_cast<SolidBrush^>(value))->Color;
			}
		}

		bool FeatureSymbolizerOld::IsTextured::get()
		{
			return _isTextured;
		}

		void FeatureSymbolizerOld::IsTextured::set(bool value)
		{
			_isTextured = value;
		}

		bool FeatureSymbolizerOld::IsVisible::get()
		{
			return _isVisible;
		}

		void FeatureSymbolizerOld::IsVisible::set(bool value)
		{
			_isVisible = value;
		}

		String ^FeatureSymbolizerOld::Name::get()
		{
			return _name;
		}

		void FeatureSymbolizerOld::Name::set(String ^value)
		{
			_name = value;
		}

		float FeatureSymbolizerOld::Opacity::get()
		{
			return _opacity;
		}

		void FeatureSymbolizerOld::Opacity::set(float value)
		{
			float val = value;
			if (val > 1)
			{
				val = 1;
			}
			if (val < 0)
			{
				val = 0;
			}
			Byte A = Convert::ToByte(255 * val);
			FillColor = Color::FromArgb(A, FillColor->R, FillColor->G, FillColor->B);
			_opacity = value;
		}

		ScaleModes FeatureSymbolizerOld::ScaleMode::get()
		{
			return _scaleMode;
		}

		void FeatureSymbolizerOld::ScaleMode::set(ScaleModes value)
		{
			_scaleMode = value;
		}

		SmoothingMode ^FeatureSymbolizerOld::Smoothing::get()
		{
			return _smoothing;
		}

		void FeatureSymbolizerOld::Smoothing::set(SmoothingMode ^value)
		{
			_smoothing = value;
		}

		String ^FeatureSymbolizerOld::TextureFile::get()
		{
			return _textureFile;
		}

		void FeatureSymbolizerOld::TextureFile::set(String ^value)
		{
			_textureFile = value;
			if (_textureFile != nullptr && System::IO::File::Exists(_textureFile))
			{
				TextureImage = safe_cast<Bitmap^>(Image::FromFile(_textureFile));

			}
		}

		Bitmap ^FeatureSymbolizerOld::TextureImage::get()
		{
			return _textureImage;
		}

		void FeatureSymbolizerOld::TextureImage::set(Bitmap ^value)
		{
			_textureImage = value;
			_isTextured = _textureImage != nullptr;
		}

		void FeatureSymbolizerOld::LegendSymbol_Painted(Graphics ^g, Rectangle ^box)
		{
			SolidBrush ^b = gcnew SolidBrush(FillColor);
			g->FillRectangle(b, box);
			g->DrawRectangle(Pens::Black, box);
			delete b;
		}
	}
}
