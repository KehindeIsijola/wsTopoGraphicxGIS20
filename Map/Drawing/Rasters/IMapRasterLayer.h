#pragma once

#include "../IMapLayer.h"

//C# TO C++ CONVERTER NOTE: Forward class declarations:
namespace TopoGraphicxGIS { namespace Map { ref class ClipArgs; } }

//********************************************************************************************************
// Product Name: TopoGraphicxGIS.dll Alpha
// Description:  The basic module for TopoGraphicxGIS version 6.0
//********************************************************************************************************
// The contents of this file are subject to the Mozilla Public License Version 1.1 (the "License"); 
// you may not use this file except in compliance with the License. You may obtain a copy of the License at 
// http://www.mozilla.org/MPL/ 
//
// Software distributed under the License is distributed on an "AS IS" basis, WITHOUT WARRANTY OF 
// ANY KIND, either expressed or implied. See the License for the specificlanguage governing rights and 
// limitations under the License. 
//
// The Original Code is from TopoGraphicxGIS.dll version 6.0
//
// The Initial Developer of this Original Code is Ted Dunsford. Created 8/25/2008 2:46:23 PM
// 
// Contributor(s): (Open source contributors should list themselves and their modifications here). 
//
//********************************************************************************************************

using namespace System;
using namespace System::Collections::Generic;
using namespace System::ComponentModel;
using namespace System::Drawing;
using namespace TopoGraphicxGIS::Drawing;
using namespace TopoGraphicxGIS::Geometries;

namespace TopoGraphicxGIS
{
	namespace Map
	{


		/// <summary>
		/// GeoImageLayer
		/// </summary>
		public interface class IMapRasterLayer : IRasterLayer, IMapLayer
		{
			#pragma region Events

			/// <summary>
			/// Fires an event that indicates to the parent map-frame that it should first
			/// redraw the specified clip
			/// </summary>
			event EventHandler<ClipArgs^> ^BufferChanged;

			#pragma endregion




			#pragma region Methods

			/// <summary>
			/// Call StartDrawing before using this.
			/// </summary>
			/// <param name="rectangles">The rectangular region in pixels to clear.</param>
			/// <param name= "color">The color to use when clearing.  Specifying transparent
			/// will replace content with transparent pixels.</param>
			void Clear(List<Rectangle^> ^rectangles, Color ^color);



			/// <summary>
			/// Indicates that the drawing process has been finalized and swaps the back buffer
			/// to the front buffer.
			/// </summary>
			void FinishDrawing();




			/// <summary>
			/// Copies any current content to the back buffer so that drawing should occur on the
			/// back buffer (instead of the fore-buffer).  Calling draw methods without
			/// calling this may cause exceptions.
			/// </summary>
			/// <param name="preserve">Boolean, true if the front buffer content should be copied to the back buffer 
			/// where drawing will be taking place.</param>
			void StartDrawing(bool preserve);


			#pragma endregion

			#pragma region Properties

			/// <summary>
			/// Gets or sets the back buffer that will be drawn to as part of the initialization process.
			/// </summary>
			property Image ^BackBuffer{Image ^get(); void set(Image ^value);}

			/// <summary>
			/// Gets the current buffer.
			/// </summary>
			property Image ^Buffer{Image ^get(); void set(Image ^value);}

			/// <summary>
			/// Gets or sets the geographic region represented by the buffer
			/// Calling Initialize will set this automatically.
			/// </summary>
			property IEnvelope ^BufferEnvelope{IEnvelope ^get(); void set(IEnvelope ^value);}

			/// <summary>
			/// Gets or sets the rectangle in pixels to use as the back buffer.
			/// Calling Initialize will set this automatically.
			/// </summary>
			property Rectangle ^BufferRectangle{Rectangle ^get(); void set(Rectangle ^value);}

			/// <summary>
			/// Gets or sets whether the image layer is initialized
			/// </summary>
			[Browsable(false), DesignerSerializationVisibility(DesignerSerializationVisibility::Hidden)]
			property bool IsInitialized{bool get(); void set(bool value);}



			#pragma endregion


		};
	}
}
