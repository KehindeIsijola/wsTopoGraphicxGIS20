#include "ItemMouseEventArgs.h"
#include "LegendBox.h"

using namespace System;
using namespace System::Collections::Generic;
using namespace System::Drawing;
using namespace System::Text;
using namespace TopoGraphicxGIS;
using namespace TopoGraphicxGIS::Main;
using namespace TopoGraphicxGIS::Data;
using namespace TopoGraphicxGIS::Drawing;
using namespace TopoGraphicxGIS::Geometries;
using namespace System::Windows::Forms;
namespace TopoGraphicxGIS
{
	namespace Components
	{

		ItemMouseEventArgs::ItemMouseEventArgs(MouseButtons ^inButton, int inClicks, int inX, int inY, int inDelta, LegendBox ^inItemBox) : MouseEventArgs(inButton, inClicks, inX, inY, inDelta)
		{
			_box = inItemBox;
		}

		ItemMouseEventArgs::ItemMouseEventArgs(MouseEventArgs ^args, LegendBox ^inItemBox) : MouseEventArgs(args->Button, args->Clicks, args->X, args->Y, args->Delta)
		{

			_box = inItemBox;
		}

		LegendBox ^ItemMouseEventArgs::ItemBox::get()
		{
			return _box;
		}

		void ItemMouseEventArgs::ItemBox::set(LegendBox ^value)
		{
			_box = value;
		}
	}
}
