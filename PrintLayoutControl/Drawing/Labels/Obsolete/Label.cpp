#include "Label.h"
#include "TextSymbolChangedEventArgs.h"
#include "../ILabelSymbolizer.h"
#include "ITextSymbolGroup.h"

using namespace System;
using namespace System::Collections::Generic;
using namespace System::Drawing;
using namespace System::Text;
using namespace TopoGraphicxGIS;
using namespace TopoGraphicxGIS::Main;
using namespace TopoGraphicxGIS::Data;
using namespace TopoGraphicxGIS::Drawing;
using namespace TopoGraphicxGIS::Geometries;
namespace TopoGraphicxGIS
{
	namespace Drawing
	{

		MapLabel::MapLabel()
		{

		}

		MapLabel::MapLabel(String ^inText, Coordinate ^inAnchorPoint, ILabelSymbolizer ^inSymbolizer)
		{
			_text = inText;
			_anchorPoint = inAnchorPoint;
			_symbolizer = inSymbolizer;
		}

		Coordinate ^MapLabel::AnchorPoint::get()
		{
			return _anchorPoint;
		}

		void MapLabel::AnchorPoint::set(Coordinate ^value)
		{
			_anchorPoint = value;
		}

		int MapLabel::Index::get()
		{
			return _index;
		}

		void MapLabel::Index::set(int value)
		{
			_index = value;
		}

		ITextSymbolGroup ^MapLabel::Parent::get()
		{
			return _parent;
		}

		void MapLabel::Parent::set(ITextSymbolGroup ^value)
		{
			_parent = value;
		}

		String ^MapLabel::Text::get()
		{
			return _text;
		}

		void MapLabel::Text::set(String ^value)
		{
			_text = value;
		}

		ILabelSymbolizer ^MapLabel::Symbolizer::get()
		{
			return _symbolizer;
		}

		void MapLabel::Symbolizer::set(ILabelSymbolizer ^value)
		{
			ILabelSymbolizer ^oldSymbol = _symbolizer;
			_symbolizer = value;
			OnSymbolChanged(oldSymbol, value);
		}

		ILabelSymbolizer ^MapLabel::SelectionSymbolizer::get()
		{
			return _selectionSymbolizer;
		}

		void MapLabel::SelectionSymbolizer::set(ILabelSymbolizer ^value)
		{

			_selectionSymbolizer = value;
		}

		void MapLabel::OnSymbolChanged(ILabelSymbolizer ^oldSymbolizer, ILabelSymbolizer ^newSymbolizer)
		{
			SymbolChanged(this, gcnew TextSymbolChangedEventArgs(this, oldSymbolizer, newSymbolizer));
		}
	}
}
