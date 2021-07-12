#pragma once

using namespace System;

#include "../Components/Map.h"

//C# TO C++ CONVERTER NOTE: Forward class declarations:
namespace TopoGraphicxGIS { namespace Map { ref class MapDrawArgs; } }
namespace TopoGraphicxGIS { namespace Map { ref class GeoMouseArgs; } }
namespace TopoGraphicxGIS { namespace Map { ref class IMap; } }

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
// The Initial Developer of this Original Code is Ted Dunsford. Created 8/5/2008 1:53:08 PM
// 
// Contributor(s): (Open source contributors should list themselves and their modifications here). 
//
//********************************************************************************************************

using namespace System::Drawing;
using namespace System::Windows::Forms;

namespace TopoGraphicxGIS
{
	namespace Map
	{


		/// <summary>
		/// ITool
		/// </summary>
		public interface class IMapFunction
		{


			#pragma region Methods
		public:
			/// <summary>
			/// Forces activation
			/// </summary>
			void Activate();


			/// <summary>
			/// Forces deactivation.
			/// </summary>
			void Deactivate();


			/// <summary>
			/// This is the method that is called by the drawPanel.  The graphics coordinates are
			/// in pixels relative to the image being edited.
			/// </summary>
			void Draw(MapDrawArgs ^e);

			/// <summary>
			/// Forces this tool to execute whatever behavior should occur during a double click even on the panel
			/// </summary>
			/// <param name="e"></param>
			void DoMouseDoubleClick(GeoMouseArgs ^e);

			/// <summary>
			/// Instructs this tool to perform any actions that should occur on the MouseDown event
			/// </summary>
			/// <param name="e">A MouseEventArgs relative to the drawing panel</param>
			void DoMouseDown(GeoMouseArgs ^e);

			/// <summary>
			/// Instructs this tool to perform any actions that should occur on the MouseUp event
			/// </summary>
			/// <param name="e">A MouseEventArgs relative to the drawing panel</param>
			void DoMouseUp(GeoMouseArgs ^e);

			/// <summary>
			/// Instructs this tool to perform any actions that should occur on the MouseMove event
			/// </summary>
			/// <param name="e">A MouseEventArgs relative to the drawing panel</param>
			void DoMouseMove(GeoMouseArgs ^e);

			/// <summary>
			/// Instructs this tool to perform any actions that should occur on the MouseWheel event
			/// </summary>
			/// <param name="e">A MouseEventArgs relative to the drawing panel</param>
			void DoMouseWheel(GeoMouseArgs ^e);

			 /// <summary>
			/// Here, the entire plugin is unloading, so if there are any residual states
			/// that are not taken care of, this should remove them.
			/// </summary>
			void Unload();

			#pragma endregion

			#pragma region Properties


			/// <summary>
			/// This controls the cursor that this tool uses, unless the action has been cancelled by attempting
			/// to use the tool outside the bounds of the image.
			/// </summary>
			property Bitmap ^CursorBitmap{Bitmap ^get(); void set(Bitmap ^value);}

			/// <summary>
			/// Organizes the map that this tool will work with.
			/// </summary>
			/// <param name="inMap"></param>
			void Init(IMap ^inMap);

			/// <summary>
			/// If this is false, then the typical contents from the map's back buffer are drawn first,
			/// followed by the contents of this tool.
			/// </summary>
			property bool PreventBackBuffer{bool get();}

			/// <summary>
			/// Gets or sets a boolean that is true if this tool should be active.  If it is false,
			/// then this tool will not be sent mouse movement information.
			/// </summary>
			property bool Enabled{bool get();}


			#pragma endregion

			#pragma region Properties

			/// <summary>
			/// Describes a button image
			/// </summary>
			property Image ^ButtonImage{Image ^get();}

			/// <summary>
			/// Gets or sets the basic map that this tool interacts with.  This can alternately be set using 
			/// the Init method.
			/// </summary>
			property IMap ^Map{IMap ^get(); void set(IMap ^value);}

			/// <summary>
			/// Gets or sets the name that attempts to identify this plugin uniquely.  If the 
			/// name is already in the tools list, this will modify the name set here by
			/// appending a number.
			/// </summary>
			property String ^Name{String ^get(); void set(String ^value);}

			#pragma endregion



		};
	}
}
