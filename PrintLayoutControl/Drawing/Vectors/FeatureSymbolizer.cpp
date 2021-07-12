#include "FeatureSymbolizer.h"

using namespace System;
using namespace System::ComponentModel;
using namespace System::Drawing;
using namespace TopoGraphicxGIS::Serialization;
namespace TopoGraphicxGIS
{
	namespace Drawing
	{

		FeatureSymbolizer::FeatureSymbolizer()
		{
			_scaleMode = ScaleModes::Simple;
			_smoothing = true;
			_isVisible = true;
			_unit = GraphicsUnit::Pixel;
		}

		void FeatureSymbolizer::SetOutline(Color ^outlineColor, double width)
		{
			OnItemChanged(this);
		}

		void FeatureSymbolizer::OnCopyProperties(Object ^source)
		{
			LegendItem::OnCopyProperties(source);
			OnItemChanged();
		}

		void FeatureSymbolizer::Draw(Graphics ^g, Rectangle ^target)
		{
			g->DrawRectangle(Pens::Black, target);
		}

		bool FeatureSymbolizer::IsVisible::get()
		{
			return _isVisible;
		}

		void FeatureSymbolizer::IsVisible::set(bool value)
		{
			_isVisible = value;
		}

		ScaleModes FeatureSymbolizer::ScaleMode::get()
		{
			return _scaleMode;
		}

		void FeatureSymbolizer::ScaleMode::set(ScaleModes value)
		{
			_scaleMode = value;
		}

		bool FeatureSymbolizer::Smoothing::get()
		{
			return _smoothing;
		}

		void FeatureSymbolizer::Smoothing::set(bool value)
		{
			_smoothing = value;
		}

		GraphicsUnit ^FeatureSymbolizer::Units::get()
		{
			return _unit;
		}

		void FeatureSymbolizer::Units::set(GraphicsUnit ^value)
		{
			_unit = value;
		}
	}
}
