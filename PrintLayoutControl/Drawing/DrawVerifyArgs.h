#pragma once

using namespace System;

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
using namespace System::Drawing;
namespace TopoGraphicxGIS
{
	namespace Drawing
	{
		/// <summary>
		/// A set of PaintEventArgs that can be used before a drawing function in order to cancel an event.
		/// </summary>
		public ref class DrawVerifyArgs : DrawArgs
		{

		private:
			bool _cancel = false;



			/// <summary>
			/// Creates a new instance of the CancelPaint Event Arguments
			/// </summary>
			/// <param name="inGraphics">The device that contains the drawing information for the event to determine whether or not to cancel</param>
			/// <param name="inDrawWindow">The geographic bounds of the draw event</param>
			/// <param name="inCancel">A boolean specifying the default setting for the draw args.</param>
			/// <param name="inPart">The part being drawn.  This is usually 0, unless NumParts is greater than 1.</param>
			/// <param name="inStage">The 0-based integer index indicating the stage of the drawing.</param>
		public:
			DrawVerifyArgs(Graphics ^inGraphics, TopoGraphicxGIS::Drawing::DrawWindow ^inDrawWindow, int inPart, int inStage, bool inCancel);

			/// <summary>
			/// Constructs a new instance with cancel set to false using an Existing DrawArgs
			/// </summary>
			/// <param name="args"></param>
			DrawVerifyArgs(DrawArgs ^args);

			/// <summary>
			/// Returns a boolean specifying whether the action that caused the default drawing
			/// for this event should be prevented.
			/// </summary>
			property bool Cancel
			{
				virtual bool get();
				virtual void set(bool value);
			}







		};
	}
}
