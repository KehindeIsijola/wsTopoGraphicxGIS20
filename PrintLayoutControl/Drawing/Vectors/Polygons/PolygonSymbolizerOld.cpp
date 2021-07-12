using namespace System;

#include "PolygonSymbolizerOld.h"
#include "../Lines/ILineSymbolizer.h"
#include "../Lines/LineSymbolizer.h"
#include "../../ScaleModes.h"
#include "../Lines/Strokes/IStroke.h"

using namespace TopoGraphicxGIS::Geometries;
using namespace System::Drawing::Drawing2D;
namespace TopoGraphicxGIS
{
	namespace Drawing
	{

		PolygonSymbolizerOld::PolygonSymbolizerOld()
		{
			_borderSymbolizer = gcnew LineSymbolizer();
			Configure();
		}

		PolygonSymbolizerOld::PolygonSymbolizerOld(bool selected)
		{
			_borderSymbolizer = gcnew LineSymbolizer(selected);
			Configure();
		}

		PolygonSymbolizerOld::PolygonSymbolizerOld(IEnvelope ^env, bool selected)
		{
			_borderSymbolizer = gcnew LineSymbolizer(env, selected);
			Configure();
		}

		void PolygonSymbolizerOld::Configure()
		{
			FeatureSymbolizerOld::ScaleMode = ScaleModes::Simple;
			_borderIsVisible = true;
			FeatureSymbolizerOld::FillColor = Main::Global::RandomLightColor(1);
		}

		void PolygonSymbolizerOld::Draw(System::Drawing::Graphics ^g, System::Drawing::Rectangle ^target)
		{
			GraphicsPath ^gp = gcnew GraphicsPath();
			gp->AddRectangle(target);
			g->FillPath(FillBrush, gp);

			if (_borderIsVisible)
			{
				g->SmoothingMode = _borderSymbolizer->Smoothing ? SmoothingMode::AntiAlias : SmoothingMode::None;
				constexpr double width = 1;
				if (_borderSymbolizer->ScaleMode == ScaleModes::Geographic)
				{
					// TO DO: Geographic Scaling
				}
				for each (IStroke ^stroke in _borderSymbolizer->Strokes)
				{
					stroke->DrawPath(g, gp, width);
				}

			}

			delete gp;


		}

		ILineSymbolizer ^PolygonSymbolizerOld::BorderSymbolizer::get()
		{
			return _borderSymbolizer;
		}

		void PolygonSymbolizerOld::BorderSymbolizer::set(ILineSymbolizer ^value)
		{
			_borderSymbolizer = value;
		}

		bool PolygonSymbolizerOld::BorderIsVisible::get()
		{
			return _borderIsVisible;
		}

		void PolygonSymbolizerOld::BorderIsVisible::set(bool value)
		{
			_borderIsVisible = value;
		}
	}
}
