#pragma once

#include "DrawArgs.h"

//C# TO C++ CONVERTER NOTE: Forward class declarations:
namespace TopoGraphicxGIS { namespace Drawing { ref class DrawWindow; } }
namespace TopoGraphicxGIS { namespace Drawing { ref class DrawArgs; } }

//********************************************************************************************************
// Product Name: TopoGraphicxGIS.Interfaces Alpha
// Description:  The core libraries for the TopoGraphicxGIS 6.0 project.
//
//********************************************************************************************************
// The contents of this file are subject to the Mozilla Public License Version 1.1 (the "License"); 
// you may not use this file except in compliance with the License. You may obtain a copy of the License at 
// http://www.mozilla.org/MPL/ 
//
// Software distributed under the License is distributed on an "AS IS" basis, WITHOUT WARRANTY OF 
// ANY KIND, either expressed or implied. See the License for the specificlanguage governing rights and 
// limitations under the License. 
//
// The Original Code is TopoGraphicxGIS.dll for the TopoGraphicxGIS 6.0 project
//
// The Initial Developer of this Original Code is Ted Dunsford. Created in August, 2007.
// 
// Contributor(s): (Open source contributors should list themselves and their modifications here). 
//
//********************************************************************************************************
using namespace System;
using namespace System::Drawing;
namespace TopoGraphicxGIS
{
	namespace Drawing
	{
		/// <summary>
		/// A set of PaintEventArgs that can be used before a drawing function in order to cancel an event.
		/// </summary>
		public ref class DrawCompletedArgs : DrawArgs
		{


		private:
			bool _cancelled = false; // If this is true, the event was cancelled (not aborted by an exception)
			System::Exception ^_exception; // The exception that aborted the drawing process

			/// <summary>
			/// Creates a new instance of the DrawCompleted Event Arguments
			/// </summary>
			/// <param name="inGraphics">A Graphics surface</param>
			/// <param name="inDrawWindow">An implementation of TopoGraphicxGIS.Geometries.IEnvelope defining the geographic drawing region</param>
			/// <param name="inCancelled">True if the draw method was cancelled before any rendering took place.  A Cancel is different from when an acception is thrown.</param>
			/// <param name="inException">If an exception occured during rendering, this will not be null.</param>
		public:
			DrawCompletedArgs(Graphics ^inGraphics, TopoGraphicxGIS::Drawing::DrawWindow ^inDrawWindow, bool inCancelled, System::Exception ^inException);

			/// <summary>
			/// Creates a default DrawCompleted event for the situation where the drawing was successful, not cancelled and no exception occured
			/// </summary>
			/// <param name="args">The DrawArgs being used during the drawing, specifying the Graphics device and geographic envelope</param>
			/// <param name="inCancelled">A boolean parameter specifying whether or not the drawing was cancelled</param>
			DrawCompletedArgs(DrawArgs ^args, bool inCancelled);

			/// <summary>
			/// Creates a new DrawCompleted in the case where an exception was thrown
			/// </summary>
			/// <param name="args">The drawing arguments for drawing, specifying the Graphics device and the geographic envelope </param>
			/// <param name="inException">The Exception being thrown</param>
			DrawCompletedArgs(DrawArgs ^args, System::Exception ^inException);


			/// <summary>
			/// Boolean, true if the draw method was cancelled before rendering took place.
			/// This will not be true if visible was false or an exception was thrown.
			/// </summary>
			property bool Cancelled
			{
				virtual bool get();
			protected:
				virtual void set(bool value);
			}

			/// <summary>
			/// An Exception object for situations where the drawing threw an exception.
			/// </summary>
			property System::Exception ^Exception
			{
				virtual System::Exception ^get();
			protected:
				virtual void set(System::Exception ^value);
			}



		};
	}
}
