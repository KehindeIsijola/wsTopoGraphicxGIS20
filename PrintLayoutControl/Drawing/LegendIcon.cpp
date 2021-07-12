using namespace System;

#include "LegendIcon.h"
#include "SymbolModes.h"
#include "LegendType.h"

using namespace System::ComponentModel;
using namespace System::Drawing;
namespace TopoGraphicxGIS
{
	namespace Drawing
	{

		LegendIcon::LegendIcon()
		{
			Configure();
		}

		void LegendIcon::Configure()
		{
			LegendItem::LegendSymbolMode = SymbolModes::Symbol;
			LegendType = LegendTypes::Symbol;

		}

		Size ^LegendIcon::GetLegendSymbolSize()
		{
			return _icon != nullptr ? _icon->Size : gcnew Size(16, 16);
		}

		void LegendIcon::LegendSymbol_Painted(Graphics ^g, Rectangle ^box)
		{
			if (_icon != nullptr)
			{
				g->DrawIcon(_icon, box);
			}
		}

		Icon ^LegendIcon::Icon::get()
		{
			return _icon;
		}

		void LegendIcon::Icon::set(Icon ^value)
		{
			_icon = value;
		}
	}
}
