using namespace System;

#include "DrawVerifyArgs.h"
#include "DrawWindow.h"

using namespace System::Drawing;
namespace TopoGraphicxGIS
{
	namespace Drawing
	{

		DrawVerifyArgs::DrawVerifyArgs(Graphics ^inGraphics, TopoGraphicxGIS::Drawing::DrawWindow ^inDrawWindow, int inPart, int inStage, bool inCancel) : DrawArgs(inGraphics, inDrawWindow, inPart, inStage)
		{
			_cancel = inCancel;
		}

		DrawVerifyArgs::DrawVerifyArgs(DrawArgs ^args) : DrawArgs(args->Graphics, args->DrawWindow, args->Part, args->Stage)
		{
			_cancel = false;
		}

		bool DrawVerifyArgs::Cancel::get()
		{
			return _cancel;
		}

		void DrawVerifyArgs::Cancel::set(bool value)
		{
			_cancel = value;
		}
	}
}
