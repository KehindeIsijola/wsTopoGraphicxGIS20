using namespace System;

#include "DrawLegendItemArgs.h"
#include "/TopoGraphicxGIS20/PrintLayoutControl/Drawing/ILegendItem.h"

using namespace System::Drawing;
using namespace TopoGraphicxGIS::Drawing;

namespace TopoGraphicxGIS
{
	namespace Components
	{

		DrawLegendItemArgs::DrawLegendItemArgs(System::Drawing::Graphics ^g, ILegendItem ^item, Rectangle ^clipRectangle, PointF ^topLeft)
		{
			_topLeft = topLeft;
			_graphics = g;
			_item = item;
			_clipRectangle = clipRectangle;
		}

		ILegendItem ^DrawLegendItemArgs::Item::get()
		{
			return _item;
		}

		void DrawLegendItemArgs::Item::set(ILegendItem ^value)
		{
			_item = value;
		}

		Rectangle ^DrawLegendItemArgs::ClipRectangle::get()
		{
			return _clipRectangle;
		}

		void DrawLegendItemArgs::ClipRectangle::set(Rectangle ^value)
		{
			_clipRectangle = value;
		}

		PointF ^DrawLegendItemArgs::TopLeft::get()
		{
			return _topLeft;
		}

		void DrawLegendItemArgs::TopLeft::set(PointF ^value)
		{
			_topLeft = value;
		}

		Graphics ^DrawLegendItemArgs::Graphics::get()
		{
			return _graphics;
		}

		void DrawLegendItemArgs::Graphics::set(System::Drawing::Graphics ^value)
		{
			_graphics = value;
		}
	}
}
