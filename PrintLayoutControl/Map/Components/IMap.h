#pragma once

#include "../Drawing/IMapFrame.h"
#include "../Drawing/MapFrame.h"
#include "../MapTools/IMapFunction.h"
#include "C:/TopoGraphicxGIS20/Components/IBasicMap.h"
#include "../Drawing/IMapLayerCollection.h"

//C# TO C++ CONVERTER NOTE: Forward class declarations:
//namespace TopoGraphicxGIS { namespace Map { ref class IMapFunction; } }
//namespace TopoGraphicxGIS { namespace Map { ref class IMapFrame; } }
//namespace TopoGraphicxGIS { namespace Map { ref class IMapLayerCollection; } }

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
// The Initial Developer of this Original Code is Ted Dunsford. Created 7/25/2008 9:37:01 AM
// 
// Contributor(s): (Open source contributors should list themselves and their modifications here). 
//
//********************************************************************************************************

using namespace System;
using namespace System::Collections::Generic;
using namespace System::ComponentModel;
using namespace TopoGraphicxGIS::Components;
using namespace System::Windows::Forms;
using namespace System::Drawing;
namespace TopoGraphicxGIS
{
	namespace Map
	{
		/// <summary>
		/// This map draws geographic cordinates directly to pixel coordinates
		/// </summary>
		public interface class IMap : IBasicMap
		{

			#pragma region Events

			/// <summary>
			/// Occurs after the map is refreshed
			/// </summary>
			event EventHandler ^FinishedRefresh;

			/// <summary>
			/// Occurs after the map is resized
			/// </summary>
			event EventHandler ^Resized;

			///// <summary>
			///// Occurs when an individual zone has finished drawing
			///// </summary>
			//event EventHandler<ZoneEventArgs> FinishedDrawingZone;

			#pragma endregion



			#pragma region Methods

			/// <summary>
			/// This can be called any time, and is currently being used to capture
			/// the end of a resize event when the actual data should be updated.
			/// </summary>
			void ResetBuffer();

			/// <summary>
			/// 
			/// </summary>
			void SaveLayer();

			/// <summary>
			/// Zooms in one notch, so that the scale becomes larger and the features become larger.
			/// </summary>
			void ZoomIn();


			/// <summary>
			/// Zooms out one notch so that the scale becomes smaller and the features become smaller.
			/// </summary>
			void ZoomOut();



			#pragma endregion

			#pragma region Properties

			/// <summary>
			/// 
			/// </summary>
			property bool CollectAfterDraw{bool get(); void set(bool value);}

			/// <summary>
			/// Gets or sets the Cursor.  This will be changed as the cursor mode changes.
			/// </summary>
			property Cursor ^Cursor{System::Windows::Forms::Cursor ^get(); 
			void set(System::Windows::Forms::Cursor ^value);}


			/// <summary>
			/// Gets or sets the dictionary of tools built into this project
			/// </summary>
			[Browsable(false), DesignerSerializationVisibility(DesignerSerializationVisibility::Hidden)]
			property Dictionary<String^, IMapFunction^> ^MapTools{Dictionary<String^, IMapFunction^> ^get(); void set(Dictionary<String^, IMapFunction^> ^value);}




			/// <summary>
			/// If this is true, then point layers in the map will only draw points that are 
			/// more than 50% revealed.  This should increase drawing speed for layers that have
			/// a large number of points.
			/// </summary>
			property bool CollisionDetection{bool get(); void set(bool value);}




			/// <summary>
			/// Returns a MapFrame
			/// </summary>
			property IMapFrame ^MapFrame{IMapFrame ^get(); void set(IMapFrame ^value);}


			/// <summary>
			/// The layers for this map
			/// </summary>
			property IMapLayerCollection ^Layers{IMapLayerCollection ^get();}



			/// <summary>
			/// Gets or sets the progress handler for this component.
			/// </summary>
			property IProgressHandler ^ProgressHandler{IProgressHandler ^get(); void set(IProgressHandler ^value);}


			#pragma endregion







		};
	}
}
