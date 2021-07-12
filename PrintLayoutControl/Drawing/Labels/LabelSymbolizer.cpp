using namespace System;

#include "LabelSymbolizer.h"
#include "../ColorEM.h"

using namespace System::Drawing;
using namespace TopoGraphicxGIS::Geometries;
using namespace System::ComponentModel;
using namespace TopoGraphicxGIS::Serialization;
namespace TopoGraphicxGIS
{
	namespace Drawing
	{

		LabelSymbolizer::LabelSymbolizer()
		{
			_angle = 0;
			_borderEnabled = false;
			_borderColor = Color::Black;
			_backColor = Color::AntiqueWhite;
			_backColorEnabled = false;
			_dropShadowColor = Color::FromArgb(20, 0, 0, 0);
			_dropShadowEnabled = false;
			_dropShadowGeographicOffset = gcnew Coordinate(0, 0);
			_dropShadowPixelOffset = gcnew PointF(2.0F, 2.0F);
			_fontSize = 10.0F;
			_fontFamily = "Arial Unicode MS";
			_fontStyle = FontStyle->Regular;
			_fontColor = Color::Black;
			_haloColor = Color::White;
			_haloEnabled = false;
			_scaleMode = ScaleModes::Symbolic;
			_labelMethod = LabelMethod::Centroid;
			_labelParts = LabelParts::LabelLargestPart;
			_preventCollisions = true;
			_priorityField = "FID";
		}

		Font ^LabelSymbolizer::GetFont()
		{
			return gcnew Font(_fontFamily, _fontSize, _fontStyle);
		}

		StringAlignment ^LabelSymbolizer::Alignment::get()
		{
			return _alignment;
		}

		void LabelSymbolizer::Alignment::set(StringAlignment ^value)
		{
			_alignment = value;
		}

		double LabelSymbolizer::Angle::get()
		{
			return _angle;
		}

		void LabelSymbolizer::Angle::set(double value)
		{
			_angle = value;
		}

		Color ^LabelSymbolizer::BackColor::get()
		{
			return _backColor;
		}

		void LabelSymbolizer::BackColor::set(Color ^value)
		{
			_backColor = value;
		}

		float LabelSymbolizer::BackColorOpacity::get()
		{
			return TopoGraphicxGIS::Drawing::ColorEM::GetOpacity(_backColor);
		}

		void LabelSymbolizer::BackColorOpacity::set(float value)
		{
			_backColor = TopoGraphicxGIS::Drawing::ColorEM::ToTransparent(_backColor, value);
		}

		bool LabelSymbolizer::BackColorEnabled::get()
		{
			return _backColorEnabled;
		}

		void LabelSymbolizer::BackColorEnabled::set(bool value)
		{
			_backColorEnabled = value;
		}

		Color ^LabelSymbolizer::BorderColor::get()
		{
			return _borderColor;
		}

		void LabelSymbolizer::BorderColor::set(Color ^value)
		{
			_borderColor = value;
		}

		float LabelSymbolizer::BorderColorOpacity::get()
		{
			return TopoGraphicxGIS::Drawing::ColorEM::GetOpacity(_borderColor);
		}

		void LabelSymbolizer::BorderColorOpacity::set(float value)
		{
			_borderColor = TopoGraphicxGIS::Drawing::ColorEM::ToTransparent(_borderColor, value);
		}

		bool LabelSymbolizer::BorderVisible::get()
		{
			return _borderEnabled;
		}

		void LabelSymbolizer::BorderVisible::set(bool value)
		{
			_borderEnabled = value;
		}

		bool LabelSymbolizer::DropShadowEnabled::get()
		{
			return _dropShadowEnabled;
		}

		void LabelSymbolizer::DropShadowEnabled::set(bool value)
		{
			_dropShadowEnabled = value;
		}

		Color ^LabelSymbolizer::DropShadowColor::get()
		{
			return _dropShadowColor;
		}

		void LabelSymbolizer::DropShadowColor::set(Color ^value)
		{
			_dropShadowColor = value;
		}

		Coordinate ^LabelSymbolizer::DropShadowGeographicOffset::get()
		{
			return _dropShadowGeographicOffset;
		}

		void LabelSymbolizer::DropShadowGeographicOffset::set(Coordinate ^value)
		{
			_dropShadowGeographicOffset = value;
		}

		PointF ^LabelSymbolizer::DropShadowPixelOffset::get()
		{
			return _dropShadowPixelOffset;
		}

		void LabelSymbolizer::DropShadowPixelOffset::set(PointF ^value)
		{
			_dropShadowPixelOffset = value;
		}

		String ^LabelSymbolizer::FontFamily::get()
		{
			return _fontFamily;
		}

		void LabelSymbolizer::FontFamily::set(String ^value)
		{
			_fontFamily = value;
		}

		float LabelSymbolizer::FontSize::get()
		{
			return _fontSize;
		}

		void LabelSymbolizer::FontSize::set(float value)
		{
			_fontSize = value;
		}

		FontStyle ^LabelSymbolizer::FontStyle::get()
		{
			return _fontStyle;
		}

		void LabelSymbolizer::FontStyle::set(FontStyle ^value)
		{
			_fontStyle = value;
		}

		ContentAlignment ^LabelSymbolizer::Orientation::get()
		{
			return _orientation;
		}

		void LabelSymbolizer::Orientation::set(ContentAlignment ^value)
		{
			_orientation = value;
		}

		Color ^LabelSymbolizer::FontColor::get()
		{
			return _fontColor;
		}

		void LabelSymbolizer::FontColor::set(Color ^value)
		{
			_fontColor = value;
		}

		float LabelSymbolizer::FontColorOpacity::get()
		{
			return TopoGraphicxGIS::Drawing::ColorEM::GetOpacity(_fontColor);
		}

		void LabelSymbolizer::FontColorOpacity::set(float value)
		{
			_fontColor = TopoGraphicxGIS::Drawing::ColorEM::ToTransparent(_fontColor, value);
		}

		bool LabelSymbolizer::HaloEnabled::get()
		{
			return _haloEnabled;
		}

		void LabelSymbolizer::HaloEnabled::set(bool value)
		{
			_haloEnabled = value;
		}

		Color ^LabelSymbolizer::HaloColor::get()
		{
			return _haloColor;
		}

		void LabelSymbolizer::HaloColor::set(Color ^value)
		{
			_haloColor = value;
		}

		TopoGraphicxGIS::Drawing::LabelMethod LabelSymbolizer::LabelMethod::get()
		{
			return _labelMethod;
		}

		void LabelSymbolizer::LabelMethod::set(TopoGraphicxGIS::Drawing::LabelMethod value)
		{
			_labelMethod = value;
		}

		TopoGraphicxGIS::Drawing::LabelParts LabelSymbolizer::LabelParts::get()
		{
			return _labelParts;
		}

		void LabelSymbolizer::LabelParts::set(TopoGraphicxGIS::Drawing::LabelParts value)
		{
			_labelParts = value;
		}

		float LabelSymbolizer::OffsetX::get()
		{
			return _offsetX;
		}

		void LabelSymbolizer::OffsetX::set(float value)
		{
			_offsetX = value;
		}

		float LabelSymbolizer::OffsetY::get()
		{
			return _offsetY;
		}

		void LabelSymbolizer::OffsetY::set(float value)
		{
			_offsetY = value;
		}

		bool LabelSymbolizer::PreventCollisions::get()
		{
			return _preventCollisions;
		}

		void LabelSymbolizer::PreventCollisions::set(bool value)
		{
			_preventCollisions = value;
		}

		String ^LabelSymbolizer::PriorityField::get()
		{
			return _priorityField;
		}

		void LabelSymbolizer::PriorityField::set(String ^value)
		{
			_priorityField = value;
		}

		bool LabelSymbolizer::PrioritizeLowValues::get()
		{
			return _prioritizeLowValues;
		}

		void LabelSymbolizer::PrioritizeLowValues::set(bool value)
		{
			_prioritizeLowValues = value;
		}

		ScaleModes LabelSymbolizer::ScaleMode::get()
		{
			return _scaleMode;
		}

		void LabelSymbolizer::ScaleMode::set(ScaleModes value)
		{
			_scaleMode = value;
		}
	}
}
