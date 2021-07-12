#pragma once

#include "ILegendItem.h"
#include "IRenderable.h"
#include "ISelectable.h"
#include "/TopoGraphicxGIS20/PrintLayoutControl/Main/EventArguments/LayerEventArgs.h"
#include "/TopoGraphicxGIS20/PrintLayoutControl/Drawing/IFrame.h"
#include "/TopoGraphicxGIS20/PrintLayoutControl/Data/IDataSet.h"
#include "/TopoGraphicxGIS20/PrintLayoutControl/Main/IProgHandler.h"
#include "EnvelopeArgs.h"
#include "IFrame.h"

//C# TO C++ CONVERTER NOTE: Forward class declarations:
namespace TopoGraphicxGIS { namespace Drawing { ref class EnvelopeArgs; } }
//namespace TopoGraphicxGIS { namespace Drawing { ref class IFrame; } }

//********************************************************************************************************
// Product Name: TopoGraphicxGIS.dll Alpha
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
//using namespace TopoGraphicxGIS::Main;
using namespace System::ComponentModel;
using namespace TopoGraphicxGIS::Geometries;
using namespace TopoGraphicxGIS::Data;
namespace TopoGraphicxGIS
{
	namespace Drawing
	{
		/// <summary>
		/// Just specifies the organization of interfaces that make up a layer.
		/// It is recommended to create derived classes that inherit from an
		/// abstract layer that implements the majority of this shared functionality 
		/// </summary>
		public interface class ILayer : ILegendItem, IRenderable, ISelectable
		{
			#pragma region Events

			/// <summary>
			/// Occurs before the properties are actually shown, also allowing the event to be handled.
			/// </summary>
			event HandledEventHandler ^ShowProperties;

			/// <summary>
			/// Occurs if the maps should zoom to this layer.
			/// </summary>
			event EventHandler<EnvelopeArgs^> ^ZoomToLayer;

			/// <summary>
			/// Occurs if this layer was selected
			/// </summary>
			event EventHandler<LayerEventArgs^> ^LayerSelected;

			/// <summary>
			/// Occurs when all aspects of the layer finish loading.
			/// </summary>
			event EventHandler ^FinishedLoading;

			#pragma endregion

			#pragma region Methods


			 /// <summary>
			/// Notifies the layer that the next time an area that intersects with this region
			/// is specified, it must first re-draw content to the image buffer.
			/// </summary>
			/// <param name="region">The envelope where content has become invalidated.</param>
			void Invalidate(IEnvelope ^region);

			/// <summary>
			/// Queries this layer and the entire parental tree up to the map frame to determine if
			/// this layer is within the selected layers.
			/// </summary>
			bool IsWithinLegendSelection();


			#pragma endregion

			#pragma region Properties
		public:
			/// <summary>
			/// Gets or sets the core dataset for this layer.
			/// </summary>
			property IDataSet ^DataSet{IDataSet ^get(); void set(IDataSet ^value);}

			/// <summary>
			/// Dynamic visibility represents layers that only appear when you zoom in close enough.
			/// This value represents the geographic width where that happens.
			/// </summary>
			property double DynamicVisibilityWidth{double get(); void set(double value);}

			/// <summary>
			/// Gets the currently invalidated region.
			/// </summary>
			property IEnvelope ^InvalidRegion{IEnvelope ^get();}

			/// <summary>
			/// Gets a boolean that is false if this layer has not fired the OnFinishedLoading method.
			/// </summary>
			property bool IsFinishedLoading{bool get();}



			/// <summary>
			/// Gets the MapFrame that contains this layer.
			/// </summary>
			property IFrame ^MapFrame{IFrame ^get(); void set(IFrame ^value);}

			/// <summary>
			/// Gets or sets the progress handler
			/// </summary>
			property IProgressHandler ^ProgressHandler{IProgressHandler ^get(); void set(IProgressHandler ^value);}

			/// <summary>
			/// Gets or sets a boolean indicating whether dynamic visibility should be enabled.
			/// </summary>
			property bool UseDynamicVisibility{bool get(); void set(bool value);}

			/// <summary>
			/// If this is false, then the drawing function will not render anything.
			/// Warning!  This will also prevent any execution of calculations that take place
			/// as part of the drawing methods and will also abort the drawing methods of any
			/// sub-members to this IRenderable.
			/// </summary>
			property bool IsVisible {bool get(); void set(bool value); }

			#pragma endregion


		};
	}
}
