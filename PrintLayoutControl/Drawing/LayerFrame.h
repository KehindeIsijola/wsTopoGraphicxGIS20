#pragma once

#include "Group.h"
#include "IFrame.h"
#include "C:/TopoGraphicxGIS20/Geometries/Envelope.h"
#include "EnvelopeArgs.h"
#include "ILayer.h"
#include "LayerCollection.h"
#include "SymbolModes.h"
#include "LegendType.h"
#include "ILayerCollection.h"

//C# TO C++ CONVERTER NOTE: Forward class declarations:
namespace TopoGraphicxGIS { namespace Drawing { ref class EnvelopeArgs; } }
//namespace TopoGraphicxGIS { namespace Drawing { ref class ILayer; } }
namespace TopoGraphicxGIS { namespace Drawing { ref class ILayerCollection; } }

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
// The Original Code is TopoGraphicxGIS.dll
//
// The Initial Developer of this Original Code is Ted Dunsford. Created in August, 2007.
// 
// Contributor(s): (Open source contributors should list themselves and their modifications here). 
//
//********************************************************************************************************
using namespace System;
using namespace System::Collections::Generic;
using namespace System::ComponentModel;
using namespace System::Drawing;
using namespace System::Windows::Forms;
using namespace TopoGraphicxGIS::Geometries;
using namespace TopoGraphicxGIS::Serialization;

namespace TopoGraphicxGIS
{
	namespace Drawing
	{
		/// <summary>
		/// This is a class that organizes a list of renderable layers into a single "view" which might be
		/// shared by multiple displays.  For instance, if you have a map control and a print preview control,
		/// you could draw the same data frame property on both, just by passing the graphics object for each.
		/// Be sure to handle any scaling or translation that you require through the Transform property
		/// of the graphics object as it will ultimately be that scale which is used to back-calculate the
		/// appropriate pixel sizes for point-size, line-width and other non-georeferenced characteristics.
		/// </summary>
		public ref class LayerFrame abstract : Group, IFrame
		{



			#pragma region Events



			/// <summary>
			/// Occurs when the visible region being displayed on the map should update
			/// </summary>
		public:
			virtual event EventHandler ^UpdateMap;


			/// <summary>
			/// Occurs after zooming to a specific location on the map and causes a camera recent.
			/// </summary>
			virtual event EventHandler<EnvelopeArgs^> ^ExtentsChanged;




			#pragma endregion

			#pragma region Private Variables

		private:
			System::Drawing::Drawing2D::SmoothingMode ^_smoothingMode = System::Drawing::Drawing2D::SmoothingMode::AntiAlias;
			Geometries::Envelope ^_extents;
			initonly IContainer ^_parent;
			List<ILayer^> ^_drawingLayers;
			bool _preventExtentsChanged = false;

			#pragma endregion

			#pragma region Constructors

			/// <summary>
			/// The Constructor for the MapFrame object
			/// </summary>
		protected:
			LayerFrame();



			/// <summary>
			/// 
			/// </summary>
			/// <param name="container"></param>
			LayerFrame(IContainer ^container);

		private:
			void Configure();

			void CreateGroup_Click(Object ^sender, EventArgs ^e);


			/// <summary>
			/// Drawing layers are tracked separately, and do not appear in the legend.
			/// </summary>
		public:
			property List<ILayer^> ^DrawingLayers
			{
				virtual List<ILayer^> ^get() sealed;
				virtual void set(List<ILayer^> ^value) sealed;

			}

			/// <summary>
			/// Draws the layers icon to the legend
			/// </summary>
			/// <param name="g"></param>
			/// <param name="box"></param>
			virtual void LegendSymbol_Painted(Graphics ^g, System::Drawing::Rectangle box) override;

			/// <summary>
			/// Overrides the default behavior for groups, which should return null in the 
			/// event that they have no layers, with a more tollerant, getting started
			/// behavior where geographic coordinates are assumed.
			/// </summary>
			property Geometries::Envelope ^Envelope
			{
				virtual Geometries::Envelope ^get() override;
			}

		private:
			void Remove_Click(Object ^sender, EventArgs ^e);


			void ZoomToMapFrame_Click(Object ^sender, EventArgs ^e);


			#pragma endregion

			#pragma region Methods

			/// <summary>
			/// Gets the container control that this MapFrame belongs to.
			/// </summary>
		public:
			property IContainer ^Parent
			{
				IContainer ^get();
			}


			#pragma endregion

			#pragma region Properties



			/// <summary>
			/// Gets or sets the view extents in world coordinates, lat long for example.
			/// </summary>
			property Geometries::Envelope ^Extents
			{
				virtual Geometries::Envelope ^get();
				virtual void set(Geometries::Envelope ^value);
			}



			/// <summary>
			/// If this is false, then the drawing function will not render anything.
			/// Warning!  This will also prevent any execution of calculations that take place
			/// as part of the drawing methods and will also abort the drawing methods of any
			/// sub-members to this IRenderable.
			/// </summary>
			property bool IsVisible
			{
				virtual bool get() override;
				virtual void set(bool value) override;
			}

			/// <summary>
			/// This allows methods to specify precisely 
			/// </summary>
		protected:
			property bool PreventExtentsChanged
			{
				bool get();
				void set(bool value);
			}

			/// <summary>
			/// Gets the currently selected layer.  This will be an active layer that is used for operations.
			/// </summary>
		public:
			property ILayer ^SelectedLayer
			{
				virtual ILayer ^get() sealed;
			}


			/// <summary>
			/// Controls the smoothing mode.  Default or None will have faster performance
			/// at the cost of quality.
			/// </summary>
			property System::Drawing::Drawing2D::SmoothingMode ^SmoothingMode
			{
				virtual System::Drawing::Drawing2D::SmoothingMode ^get() sealed;
				virtual void set(System::Drawing::Drawing2D::SmoothingMode ^value) sealed;
			}



			/// <summary>
			/// The view extents describes the central, viewable portion of the frame, which is 1/3 the width and height of the whole frame
			/// </summary>
			property IEnvelope ^ViewExtents
			{
				virtual IEnvelope ^get();
			}




			#pragma endregion

			#pragma region Event Handlers


			/// <summary>
			/// This adjusts the extents when ZoomToLayer is called in one of the internal layers.
			/// </summary>
			/// <param name="sender"></param>
			/// <param name="e"></param>
		protected:
			virtual void Layer_ZoomToLayer(Object ^sender, EnvelopeArgs ^e);

			#pragma endregion



			#pragma region Protected Methods

			/// <summary>
			/// Fires the ExtentsChanged event
			/// </summary>
			/// <param name="sender"></param>
			/// <param name="e"></param>
			virtual void OnExtentsChanged(Object ^sender, EnvelopeArgs ^e);



			/// <summary>
			/// Fires the ExtentsChanged event
			/// </summary>
			virtual void OnUpdateMap();

			/// <summary>
			/// This is responsible for wiring the ZoomToLayer event from any layers
			/// in the map frame whenever the layer collection is chagned.
			/// </summary>
			/// <param name="collection"></param>
			virtual void Handle_Layer_Events(ILayerCollection ^collection) override;

			/// <summary>
			/// This is responsible for unwiring the ZoomToLayer event.
			/// </summary>
			/// <param name="collection"></param>
			virtual void Ignore_Layer_Events(ILayerCollection ^collection) override;

			#pragma endregion




		};
	}
}
