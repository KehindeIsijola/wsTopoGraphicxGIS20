#include "DrawWindowArgs.h"
#include "DrawWindow.h"

using namespace System;
using namespace System::Drawing;
namespace TopoGraphicxGIS
{
	namespace Drawing
	{

		DrawWindowArgs::DrawWindowArgs(Graphics ^inGraphics, TopoGraphicxGIS::Drawing::DrawWindow ^inDrawWindow)
		{
			_graphics = inGraphics;
			_drawWindow = inDrawWindow;
		}

		Graphics ^DrawWindowArgs::Graphics::get()
		{
			return _graphics;
		}

		void DrawWindowArgs::Graphics::set(Graphics ^value)
		{
			_graphics = value;
		}

		TopoGraphicxGIS::Drawing::DrawWindow ^DrawWindowArgs::DrawWindow::get()
		{
			return _drawWindow;
		}

		void DrawWindowArgs::DrawWindow::set(TopoGraphicxGIS::Drawing::DrawWindow ^value)
		{
			_drawWindow = value;
		}
	}
}
