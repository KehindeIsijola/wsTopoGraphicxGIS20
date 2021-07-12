#include "DrawCompletedArgs.h"
#include "DrawWindow.h"

using namespace System;
using namespace System::Drawing;
namespace TopoGraphicxGIS
{
	namespace Drawing
	{

		DrawCompletedArgs::DrawCompletedArgs(Graphics ^inGraphics, TopoGraphicxGIS::Drawing::DrawWindow ^inDrawWindow, bool inCancelled, System::Exception ^inException) : DrawArgs(inGraphics, inDrawWindow)
		{
			_cancelled = inCancelled;
			_exception = inException;
		}

		DrawCompletedArgs::DrawCompletedArgs(DrawArgs ^args, bool inCancelled) : DrawArgs(args->Graphics, args->DrawWindow, args->Part, args->Stage)
		{
			_cancelled = inCancelled;
			_exception = nullptr;

		}

		DrawCompletedArgs::DrawCompletedArgs(DrawArgs ^args, System::Exception ^inException) : DrawArgs(args->Graphics, args->DrawWindow, args->Part, args->Stage)
		{
			_exception = inException;
		}

		bool DrawCompletedArgs::Cancelled::get()
		{
			return _cancelled;
		}

		void DrawCompletedArgs::Cancelled::set(bool value)
		{
			_cancelled = value;
		}

		System::Exception ^DrawCompletedArgs::Exception::get()
		{
			return _exception;
		}

		void DrawCompletedArgs::Exception::set(System::Exception ^value)
		{
			_exception = value;
		}
	}
}
